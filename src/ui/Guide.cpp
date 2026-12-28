#include "Guide.h"

namespace root
{

static constexpr int kCardWidth = 340;
bool Guide::on = false;
std::function<void()> Guide::onTurnedOff;

Guide::Guide (juce::Component& v) : view (v)
{
    setAlwaysOnTop (true);
    setWantsKeyboardFocus (false);
    setTitle ("Guide");
    for (auto* button : { &next, &back, &skip, &off })
    {
        button->setWantsKeyboardFocus (false);
        button->setMouseClickGrabsKeyboardFocus (false);
        addChildComponent (button);
    }
    next.onClick = [this] { go (1); };
    back.onClick = [this] { go (-1); };
    skip.onClick = [this] { endWalk(); };
    off.setTooltip ("Turns the guide off. The question mark at the top turns it on again");
    off.onClick = [] { setOn (false); if (onTurnedOff) onTurnedOff(); };
    startTimerHz (15);
}

Guide::~Guide() = default;

void Guide::setOn (bool now)    { on = now; }

//==============================================================================
/** For what's the same wherever it stands, and has no tip of its own. */
static juce::String sayOf (const juce::String& name)
{
    static const std::map<juce::String, juce::String> all {
        { "Volume", "How loud it is. Double-click to put it back to 0" },
        { "VCA volume", "Turns all of its tracks up or down together. Double-click to put it back to 0" },
        { "Pan", "Between the left and the right speaker. Double-click for the middle" },
        { "Movement", "How much of the voice's own waver stays in a note you moved" },
        { "Throat", "Makes the singer sound larger or smaller without changing the notes" },
        { "Add a machine", "Opens a list of every instrument and effect, to put on this track" },
        { "Add a note clip", "Makes room for notes on this track, at the playhead" },
        { "Pick an instrument", "Notes need something to play them. This opens the instruments" } };
    const auto found = all.find (name);
    return found != all.end() ? found->second : juce::String();
}

Guide::Words Guide::explain (const juce::Component& at, const juce::Component& within)
{
    for (const auto* c = &at; c != nullptr && c != &within; c = c->getParentComponent())
    {
        auto tip = c->getHelpText();
        if (auto* client = dynamic_cast<juce::TooltipClient*> (const_cast<juce::Component*> (c)); client != nullptr && c->isEnabled() && client->getTooltip().isNotEmpty())
            tip = client->getTooltip();
        else if (client != nullptr && client->getTooltip().isNotEmpty())
            tip = client->getTooltip() + (client->getTooltip().endsWithChar ('.') ? "" : ".") + " It can't be used right now";
        if (tip.isEmpty())
            if (const auto* label = dynamic_cast<const juce::Label*> (c))
                tip = sayOf (label->getText());
        if (tip.isEmpty())
            tip = sayOf (c->getTitle().isNotEmpty() ? c->getTitle() : c->getName().isNotEmpty() ? c->getName() : dynamic_cast<const juce::Button*> (c) != nullptr ? static_cast<const juce::Button*> (c)->getButtonText() : juce::String());
        if (tip.isEmpty())
            continue;
        Words found { c->getTitle(), tip, c };
        if (const auto* button = dynamic_cast<const juce::Button*> (c); found.name.isEmpty() && button != nullptr)
            found.name = button->getButtonText();
        if (const auto* label = dynamic_cast<const juce::Label*> (c); found.name.isEmpty() && label != nullptr && sayOf (label->getText()) == tip)
            found.name = label->getText();
        if (found.name.length() < 2)
            found.name = c->getName();
        if (found.name.length() < 2 || found.name == tip)
        {
            // A tip begins with what the thing is: "Loop (L). Drag along the top of the ruler to set it".
            const int stop = tip.indexOf (". ");
            found.name = stop > 0 && stop < 60 ? tip.substring (0, stop) : tip.length() < 60 ? tip : juce::String();
            found.text = stop > 0 && stop < 60 ? tip.substring (stop + 2) : tip.length() < 60 ? juce::String() : tip;
        }
        return found;
    }
    return {};
}

//==============================================================================
void Guide::walk (std::vector<Step> all, std::function<void()> then)
{
    steps = std::move (all);
    finished = std::move (then);
    step = 0;
    go (0);
}

void Guide::endWalk()
{
    if (steps.empty())
        return;
    steps.clear();
    lit = card = {};
    for (auto* button : { &next, &back, &skip })
        button->setVisible (false);
    repaint();
    if (auto then = std::exchange (finished, {}))
        then();
}

void Guide::go (int by)
{
    if (steps.empty())
        return;
    if (by > 0 && step + 1 >= steps.size())
        return endWalk();
    step = (size_t) juce::jlimit (0, (int) steps.size() - 1, (int) step + by);
    next.setButtonText (step + 1 < steps.size() ? "Next" : "Done");
    back.setVisible (step > 0);
    next.setVisible (true);
    skip.setVisible (step + 1 < steps.size());
    lit = card = {};
    timerCallback();
    repaint();
}

bool Guide::handleKey (const juce::KeyPress& key)
{
    if (! isWalking())
        return false;
    if (key == juce::KeyPress::returnKey || key == juce::KeyPress::rightKey || key == juce::KeyPress::spaceKey)
        go (1);
    else if (key == juce::KeyPress::leftKey || key == juce::KeyPress::backspaceKey)
        go (-1);
    else if (key == juce::KeyPress::escapeKey)
        endWalk();
    return true;
}

void Guide::resized()
{
    lit = card = {};
    timerCallback();
}

void Guide::timerCallback()
{
    const bool walking = isWalking();
    if (isVisible() != (on || walking))
        setVisible (on || walking);
    if (! isShowing() || getWidth() < 200)
        return;
    off.setVisible (on && ! walking);
    if (walking)
    {
        const auto& now = steps[step];
        return show (now.place != nullptr ? now.place().getIntersection (getLocalBounds()) : juce::Rectangle<int>(), now.title, now.text);
    }

    // What's under the mouse. This has no part in it itself, except for its button.
    const auto mouse = juce::Desktop::getInstance().getMainMouseSource();
    auto* under = mouse.getComponentUnderMouse();
    if (under == nullptr || juce::Component::getCurrentlyModalComponent() != nullptr || ! view.isParentOf (under) || isParentOf (under) || under == this || mouse.isDragging())
        return show ({}, {}, {});
    const auto found = explain (*under, view);
    if (found.about == nullptr)
        return show ({}, {}, {});
    show (view.getLocalArea (found.about, found.about->getLocalBounds()).getIntersection (getLocalBounds()), found.name, found.text);
}

void Guide::show (juce::Rectangle<int> place, const juce::String& title, const juce::String& says)
{
    if (place == lit && title == name && says == text && (card.isEmpty() == (title + says).isEmpty()))
        return;
    const auto before = lit.expanded (16).getUnion (card.expanded (6));
    lit = place;
    name = title;
    text = says;
    if ((name + text).isEmpty())
        card = {};
    else
    {
        juce::AttributedString s;
        if (name.isNotEmpty())
            s.append (name + (text.isNotEmpty() ? "\n" : ""), font (isWalking() ? 21.0f : 16.5f, Weight::semibold), Colours::text);
        s.append (text, font (15.0f), juce::Colours::white.withAlpha (0.86f));
        s.setLineSpacing (3.0f);
        words.createLayout (s, (float) kCardWidth - 36.0f);
        card = placeCard ((int) std::ceil (words.getHeight()) + 30 + (isWalking() ? 50 : 0));
    }
    if (isWalking())
    {
        auto row = card.reduced (16, 14).removeFromBottom (32);
        next.setBounds (row.removeFromRight (84));
        row.removeFromRight (8);
        back.setBounds (row.removeFromRight (74));
        skip.setBounds (row.removeFromLeft (66));
        repaint();
    }
    else
    {
        repaint (before);
        repaint (lit.expanded (16));
        repaint (card.expanded (6));
    }
    off.setBounds (getLocalBounds().removeFromBottom (54).withSizeKeepingCentre (374, 32));
}

/** Beside what's lit, wherever there's room for all of it, and off it as far as possible. */
juce::Rectangle<int> Guide::placeCard (int height) const
{
    const auto room = getLocalBounds().reduced (16);
    juce::Rectangle<int> its (kCardWidth, height);
    if (lit.isEmpty())
        return its.withCentre (room.getCentre());
    const int gap = 14;
    const std::array<juce::Rectangle<int>, 5> places {
        its.withPosition (lit.getCentreX() - kCardWidth / 2, lit.getBottom() + gap),
        its.withPosition (lit.getCentreX() - kCardWidth / 2, lit.getY() - gap - height),
        its.withPosition (lit.getRight() + gap, lit.getCentreY() - height / 2),
        its.withPosition (lit.getX() - gap - kCardWidth, lit.getCentreY() - height / 2),
        its.withCentre (lit.getCentre()) };
    for (const auto& place : places)
        if (const auto inside = place.constrainedWithin (room); ! inside.intersects (lit.expanded (6)))
            return inside;
    return places.back().withBottomY (lit.getBottom() - 20).constrainedWithin (room);
}

bool Guide::hitTest (int x, int y)
{
    // The very top stays free, so the window can still be moved and closed.
    return (isWalking() && y > 50) || (off.isVisible() && off.getBounds().contains (x, y));
}

void Guide::paint (juce::Graphics& g)
{
    const auto light = accent();
    const auto ring = lit.toFloat().expanded (3.0f);
    const float radius = juce::jmin (14.0f, ring.getHeight() * 0.32f);
    if (isWalking())
    {
        juce::Path dark;
        dark.addRectangle (getLocalBounds().toFloat());
        if (! lit.isEmpty())
            dark.addRoundedRectangle (ring, radius);
        dark.setUsingNonZeroWinding (false);
        g.setColour (juce::Colours::black.withAlpha (0.62f));
        g.fillPath (dark);
    }
    if (! lit.isEmpty())
    {
        juce::Path edge;
        edge.addRoundedRectangle (ring, radius);
        if (! isWalking())
        {
            g.setColour (light.withAlpha (0.16f));
            g.fillPath (edge);
        }
        glass::drawGlow (g, edge, light, 2.4f);
    }
    if (card.isEmpty())
        return;
    const auto area = card.toFloat();
    g.setColour (juce::Colours::black.withAlpha (0.35f));
    g.fillRoundedRectangle (area.expanded (3.0f).translated (0.0f, 2.0f), 19.0f);
    g.setColour (lookOf (currentApp()).darkest.interpolatedWith (juce::Colours::black, 0.25f));
    g.fillRoundedRectangle (area, 17.0f);
    glass::draw (g, area, 17.0f, glass::Piece::card, light, 0.10f);
    words.draw (g, area.reduced (18.0f, 15.0f));
    if (isWalking() && steps.size() > 1)
    {
        g.setColour (Colours::muted);
        g.setFont (font (13.0f));
        g.drawText (juce::String (step + 1) + " of " + juce::String (steps.size()), card.reduced (16, 14).removeFromBottom (32).withTrimmedLeft (74).withWidth (60), juce::Justification::centredLeft, false);
    }
}

} // namespace root
