#include "Cursor.h"
#include "Controls.h"

namespace root
{

static constexpr int kRing = 4, kWords = 24;

ControlCursor::ControlCursor (juce::Component& in) : inside (in)
{
    setInterceptsMouseClicks (false, false);
    setAlwaysOnTop (true);
    setVisible (false);
    in.addChildComponent (this);
}

bool ControlCursor::isControl (const juce::Component& c)
{
    if (dynamic_cast<const juce::Button*> (&c) != nullptr || dynamic_cast<const juce::ComboBox*> (&c) != nullptr || dynamic_cast<const juce::Slider*> (&c) != nullptr
         || dynamic_cast<const KeyTarget*> (&c) != nullptr)
        return true;
    if (const auto* editor = dynamic_cast<const juce::TextEditor*> (&c))
        return ! editor->isReadOnly();
    const auto* label = dynamic_cast<const juce::Label*> (&c);
    return label != nullptr && (label->isEditableOnSingleClick() || label->isEditableOnDoubleClick());
}

/** Where it is, as far as it can be seen. What's in a list that scrolls counts as seen, because it can be brought there. */
juce::Rectangle<int> ControlCursor::areaOf (const juce::Component& c) const
{
    auto area = inside.getLocalArea (&c, c.getLocalBounds());
    for (auto* parent = c.getParentComponent(); parent != nullptr && parent != &inside; parent = parent->getParentComponent())
    {
        if (dynamic_cast<const juce::Viewport*> (parent) != nullptr)
            break;
        area = area.getIntersection (inside.getLocalArea (parent, parent->getLocalBounds()));
    }
    return area;
}

std::vector<juce::Component*> ControlCursor::findControls() const
{
    std::vector<juce::Component*> found;
    const auto collect = [&] (auto&& self, const juce::Component& in) -> void
    {
        std::vector<juce::Component*> children;
        for (auto* child : in.getChildren())
            if (child != this && child->isVisible() && child->getWidth() > 0 && child->getHeight() > 0 && dynamic_cast<const ControlCursor*> (child) == nullptr)
                children.push_back (child);
        // The way it's read: line by line. Things that share most of a line's height are on the same one.
        std::stable_sort (children.begin(), children.end(), [] (const auto* a, const auto* b) { return a->getY() < b->getY(); });
        for (size_t from = 0; from < children.size();)
        {
            size_t to = from + 1;
            const int half = children[from]->getY() + children[from]->getHeight() / 2;
            while (to < children.size() && children[to]->getY() < half)
                ++to;
            std::stable_sort (children.begin() + (long) from, children.begin() + (long) to, [] (const auto* a, const auto* b) { return a->getX() < b->getX(); });
            from = to;
        }
        for (auto* child : children)
        {
            if (isControl (*child))
            {
                if (const auto area = areaOf (*child); child->isEnabled() && area.getWidth() > 3 && area.getHeight() > 3)
                    found.push_back (child);
            }
            else
                self (self, *child);
        }
    };
    const auto* only = onlyInside != nullptr ? onlyInside() : nullptr;
    collect (collect, only != nullptr ? *only : inside);
    return found;
}

juce::Component* ControlCursor::panelOf (juce::Component* c) const
{
    // A page's panels are two or three levels down. The one that isn't the whole width is what looks like a panel.
    juce::Component* panel = c;
    for (auto* parent = c; parent != nullptr && parent != &inside; parent = parent->getParentComponent())
    {
        if (parent->getWidth() * 10 > inside.getWidth() * 9 && parent->getHeight() * 10 > inside.getHeight() * 7)
            break;
        panel = parent;
    }
    return panel;
}

//==============================================================================
void ControlCursor::choose (juce::Component* next)
{
    if (next != turning)
        finish();
    chosen = next;
    words.clear();
    sayTicks = 0;
    if (next != nullptr)
    {
        for (auto* viewport = next->findParentComponentOfClass<juce::Viewport>(); viewport != nullptr; viewport = viewport->findParentComponentOfClass<juce::Viewport>())
            if (auto* content = viewport->getViewedComponent())
            {
                const auto area = content->getLocalArea (next, next->getLocalBounds()).expanded (6);
                const auto seen = viewport->getViewArea();
                viewport->setViewPosition (area.getX() < seen.getX() ? area.getX() : juce::jmax (seen.getX(), area.getRight() - seen.getWidth()),
                                           area.getY() < seen.getY() ? area.getY() : juce::jmax (seen.getY(), area.getBottom() - seen.getHeight()));
            }
        startTimerHz (15);
    }
    else
        stopTimer();
    place();
}

void ControlCursor::clicked (juce::Component* on)
{
    for (auto* c = on; c != nullptr && c != &inside; c = c->getParentComponent())
        if (dynamic_cast<juce::Slider*> (c) != nullptr || dynamic_cast<NumberBox*> (c) != nullptr)
            return choose (c);
    clear();
}

void ControlCursor::place()
{
    if (chosen == nullptr || ! chosen->isShowing())
    {
        setVisible (false);
        return;
    }
    ring = areaOf (*chosen).expanded (kRing);
    auto area = ring;
    if (words.isNotEmpty())
    {
        const int width = juce::roundToInt (juce::GlyphArrangement::getStringWidth (font (13.5f, Weight::medium), words)) + 24;
        const bool above = ring.getY() > kWords + 4;
        auto label = juce::Rectangle<int> (width, kWords).withCentre ({ ring.getCentreX(), 0 }).withY (above ? ring.getY() - kWords - 2 : ring.getBottom() + 2);
        area = area.getUnion (label.constrainedWithin (inside.getLocalBounds()));
    }
    setBounds (area);
    setVisible (true);
    repaint();
}

void ControlCursor::paint (juce::Graphics& g)
{
    const auto box = (ring - getPosition()).toFloat().reduced (1.5f);
    const float round = juce::jmin (12.0f, box.getHeight() * 0.5f, box.getWidth() * 0.5f);
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.drawRoundedRectangle (box, round, 3.4f);
    g.setColour (juce::Colours::white.withAlpha (0.95f));
    g.drawRoundedRectangle (box, round, 1.8f);
    if (words.isEmpty())
        return;
    const auto all = getLocalBounds();
    const auto label = ((ring - getPosition()).getY() >= kWords ? all.withHeight (kWords) : all.withTop (all.getBottom() - kWords)).toFloat();
    const float width = juce::GlyphArrangement::getStringWidth (font (13.5f, Weight::medium), words) + 22.0f;
    const auto pill = label.withSizeKeepingCentre (juce::jmin (label.getWidth(), width), (float) kWords - 2.0f);
    g.setColour (juce::Colour (0xf20c1211));
    g.fillRoundedRectangle (pill, 9.0f);
    g.setColour (juce::Colours::white.withAlpha (0.35f));
    g.drawRoundedRectangle (pill.reduced (0.5f), 9.0f, 1.0f);
    g.setColour (Colours::text);
    g.setFont (font (13.5f, Weight::medium));
    g.drawText (words, pill, juce::Justification::centred, false);
}

void ControlCursor::say (const juce::String& text)
{
    words = text;
    sayTicks = 22;
    place();
}

void ControlCursor::timerCallback()
{
    if (chosen == nullptr)
        return clear();
    if (turning != nullptr && ++idle > 9)
        finish();
    if (sayTicks > 0 && --sayTicks == 0)
        words.clear();
    const auto before = getBounds();
    if (const auto now = areaOf (*chosen).expanded (kRing); now != ring || ! isVisible() || ! chosen->isShowing() || (words.isEmpty() && before != ring))
        place();
}

void ControlCursor::finish()
{
    if (auto* slider = turning.getComponent())
    {
        turning = nullptr;
        if (slider->onDragEnd)
            slider->onDragEnd();
    }
}

//==============================================================================
void ControlCursor::go (int direction, bool wholePanel)
{
    const auto all = findControls();
    if (all.empty())
        return clear();
    const int count = (int) all.size();
    const auto found = std::find (all.begin(), all.end(), chosen.getComponent());
    if (found == all.end())
        return choose (direction > 0 ? all.front() : all.back());
    int at = (int) (found - all.begin());
    if (wholePanel)
    {
        const auto* panel = panelOf (chosen);
        for (int i = 0; i < count; ++i)
        {
            at = (at + direction + count) % count;
            if (panelOf (all[(size_t) at]) != panel)
                break;
        }
        // Backwards it has come to the end of a panel, so on to its beginning.
        if (direction < 0)
            while (at > 0 && panelOf (all[(size_t) at - 1]) == panelOf (all[(size_t) at]))
                --at;
        return choose (all[(size_t) at]);
    }
    choose (all[(size_t) ((at + direction + count) % count)]);
}

bool ControlCursor::goTowards (juce::Point<int> direction)
{
    const auto from = areaOf (*chosen);
    juce::Component* best = nullptr;
    int least = 1 << 30;
    for (auto* other : findControls())
    {
        if (other == chosen)
            continue;
        const auto to = areaOf (*other);
        const int along = direction.x != 0 ? (to.getCentreX() - from.getCentreX()) * direction.x : (to.getCentreY() - from.getCentreY()) * direction.y;
        const int gap = direction.x != 0 ? juce::jmax (0, to.getY() - from.getBottom(), from.getY() - to.getBottom()) : juce::jmax (0, to.getX() - from.getRight(), from.getX() - to.getRight());
        const int across = std::abs (direction.x != 0 ? to.getCentreY() - from.getCentreY() : to.getCentreX() - from.getCentreX());
        if (along < 4)
            continue;
        if (const int cost = along + gap * 4 + across; cost < least)
        {
            least = cost;
            best = other;
        }
    }
    if (best != nullptr)
        choose (best);
    return true;
}

bool ControlCursor::turn (juce::Slider& s, double steps, bool fine)
{
    if (turning != &s)
    {
        finish();
        if (s.onDragStart)
            s.onDragStart();
        turning = &s;
    }
    idle = 0;
    const double now = s.getValue(), step = s.getInterval();
    double next = 0.0;
    if (std::abs (steps) < 1.0e-9)
        next = s.isDoubleClickReturnEnabled() ? s.getDoubleClickReturnValue() : now;
    else
    {
        next = s.proportionOfLengthToValue (juce::jlimit (0.0, 1.0, s.valueToProportionOfLength (now) + steps * (fine ? 0.002 : 0.01)));
        if (step > 0.0 && std::abs (next - now) < step * 0.99)
            next = now + (steps > 0.0 ? step : -step);
    }
    // The slider may go when its machine does.
    const SafePointer<juce::Slider> safe (&s);
    s.setValue (juce::jlimit (s.getMinimum(), s.getMaximum(), next), juce::sendNotificationSync);
    if (safe != nullptr)
        say ((s.getTitle().isNotEmpty() ? s.getTitle() + "  " : juce::String()) + s.getTextFromValue (s.getValue()));
    return true;
}

bool ControlCursor::press (bool menu)
{
    auto* c = chosen.getComponent();
    if (menu)
    {
        // As a click with the right button in the middle of it. The menu opens where the mouse is, so that goes there too.
        const auto middle = c->getLocalBounds().getCentre().toFloat();
        auto source = juce::Desktop::getInstance().getMainMouseSource();
        source.setScreenPosition (c->localPointToGlobal (middle));
        if (auto* slider = dynamic_cast<MenuSlider*> (c))
        {
            if (slider->onMenu)
                slider->onMenu();
            return true;
        }
        // Buttons have no menu of their own, but what they're on often does: a track, a strip or a machine.
        const auto now = juce::Time::getCurrentTime();
        const juce::MouseEvent e (source, middle, juce::ModifierKeys::rightButtonModifier, juce::MouseInputSource::defaultPressure, juce::MouseInputSource::defaultOrientation,
                                  juce::MouseInputSource::defaultRotation, juce::MouseInputSource::defaultTiltX, juce::MouseInputSource::defaultTiltY, c, c, now, middle, now, 1, false);
        const int open = getNumCurrentlyModalComponents();
        for (auto* parent = c->getParentComponent(); parent != nullptr && parent != &inside && getNumCurrentlyModalComponents() == open; parent = parent->getParentComponent())
        {
            const SafePointer<juce::Component> safe (parent);
            parent->mouseDown (e.getEventRelativeTo (parent));
            if (safe == nullptr)
                break;
            if (getNumCurrentlyModalComponents() == open)
                parent->mouseUp (e.getEventRelativeTo (parent));
        }
        return true;
    }
    if (auto* button = dynamic_cast<juce::Button*> (c))
        button->triggerClick();
    else if (auto* box = dynamic_cast<juce::ComboBox*> (c))
        box->showPopup();
    else if (auto* editor = dynamic_cast<juce::TextEditor*> (c))
    {
        editor->grabKeyboardFocus();
        editor->selectAll();
    }
    else if (auto* label = dynamic_cast<juce::Label*> (c))
        label->showEditor();
    else
        return false;
    return true;
}

bool ControlCursor::handleKey (const juce::KeyPress& key)
{
    using K = juce::KeyPress;
    const int code = key.getKeyCode();
    const auto mods = key.getModifiers();
    const bool up = code == K::upKey, down = code == K::downKey, left = code == K::leftKey, right = code == K::rightKey;
    if (turning != nullptr && ! up && ! down && ! left && ! right)
        finish();
    if (code == K::tabKey)
    {
        go (mods.isShiftDown() ? -1 : 1, mods.isCtrlDown());
        return true;
    }
    if (chosen == nullptr || ! chosen->isShowing() || mods.isCtrlDown() || mods.isCommandDown() || mods.isAltDown())
        return false;
    if (code == K::escapeKey)
    {
        clear();
        return true;
    }
    if (auto* target = dynamic_cast<KeyTarget*> (chosen.getComponent()); target != nullptr && target->pressKey (key))
        return true;
    if (code == K::returnKey)
        return press (mods.isShiftDown());
    if (code == K::F10Key && mods.isShiftDown())
        return press (true);

    const int way = up || right ? 1 : down || left ? -1 : 0;
    if (auto* slider = dynamic_cast<juce::Slider*> (chosen.getComponent()))
    {
        if (way != 0)
            return turn (*slider, way, mods.isShiftDown());
        if (code == K::pageUpKey || code == K::pageDownKey)
            return turn (*slider, code == K::pageUpKey ? 10 : -10, false);
        if (code == '0')
            return turn (*slider, 0, false);
        return false;
    }
    if (auto* number = dynamic_cast<NumberBox*> (chosen.getComponent()); number != nullptr && way != 0)
    {
        number->nudge (way * (mods.isShiftDown() ? 0.1 : 1.0));
        return true;
    }
    if (auto* box = dynamic_cast<juce::ComboBox*> (chosen.getComponent()); box != nullptr && (up || down))
    {
        // Up is what stands higher in the list.
        const int next = box->getSelectedItemIndex() + (up ? -1 : 1);
        if (juce::isPositiveAndBelow (next, box->getNumItems()))
            box->setSelectedItemIndex (next, juce::sendNotificationSync);
        return true;
    }
    if (way != 0 && ! mods.isShiftDown())
        return goTowards ({ right ? 1 : left ? -1 : 0, down ? 1 : up ? -1 : 0 });
    return false;
}

} // namespace root
