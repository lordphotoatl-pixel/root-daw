#include "Echo.h"
#include "Display.h"

namespace root
{

static constexpr int kLane = 58;

TakeList::TakeList (Context context) : c (context)
{
    setOpaque (true);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    startTimerHz (30);
}

TakeList::~TakeList()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void TakeList::visibilityChanged()                                { if (isVisible()) changeListenerCallback (nullptr); }

void TakeList::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    if (std::exchange (shownTrack, c.view.selectedTrack) != shownTrack)
        scrollY = 0;
    const auto* track = getTrack();
    scrollY = juce::jlimit (0, juce::jmax (0, (track != nullptr ? (int) track->takes.size() * kLane : 0) - getHeight()), scrollY);
    repaint();
}

void TakeList::timerCallback()
{
    if (! isShowing())
        return;
    if (std::abs (seenScroll - c.view.scrollSeconds) > 1.0e-9 || std::abs (seenZoom - c.view.pixelsPerSecond) > 1.0e-9 || seenLeft != left())
    {
        seenScroll = c.view.scrollSeconds;
        seenZoom = c.view.pixelsPerSecond;
        seenLeft = left();
        repaint();
    }
    const int x = (int) xFor (c.playheadSeconds());
    if (const int old = std::exchange (playheadX, x); old != x)
    {
        repaint (old - 1, 0, 3, getHeight());
        repaint (x - 1, 0, 3, getHeight());
    }
}

TakeList::Hit TakeList::findHit (juce::Point<int> at) const
{
    const auto* track = getTrack();
    if (track == nullptr)
        return {};
    const int lane = (at.y + scrollY) / kLane, index = (int) track->takes.size() - 1 - lane;   // the newest is on top
    if (at.y < 0 || index < 0 || index >= (int) track->takes.size())
        return {};
    const auto& take = track->takes[(size_t) index];
    if (at.x < left())
        return { take.id, at.x >= left() - 34 ? Part::remove : at.x >= left() - 104 ? Part::use : Part::none };
    const double time = timeAt (at.x);
    return { take.id, time >= take.start && time < take.end() ? Part::body : Part::none };
}

juce::Range<double> TakeList::stretchAt (const Track& track, const Clip& take, double time) const
{
    double from = take.start, to = take.end();
    for (const auto& clip : track.clips)
        for (const double edge : { clip.start, clip.end() })
            if (edge <= time)
                from = juce::jmax (from, edge);
            else
                to = juce::jmin (to, edge);
    return { from, to };
}

void TakeList::use (int takeId, double from, double to)
{
    int id = 0;
    c.session.edit ([&] (Project& p) { id = p.useTake (c.view.selectedTrack, takeId, from, to); });
    if (id != 0)
        c.view.select (c.view.selectedTrack, id);
}

//==============================================================================
void TakeList::mouseMove (const juce::MouseEvent& e)
{
    const auto hit = findHit (e.getPosition());
    if (hit.take == hovered.take && hit.part == hovered.part)
        return;
    hovered = hit;
    setMouseCursor (hit.part == Part::body ? juce::MouseCursor::IBeamCursor : juce::MouseCursor::NormalCursor);
    setTooltip (hit.part == Part::body ? "Drag across a part to use it, or click to use it between the cuts on the track"
              : hit.part == Part::use ? "Use all of this take" : hit.part == Part::remove ? "Take it off this list. The recording stays in the project's Audio folder" : "");
    repaint();
}

void TakeList::mouseExit (const juce::MouseEvent&)    { hovered = {}; repaint(); }

void TakeList::mouseDown (const juce::MouseEvent& e)
{
    pressed = c.session.isRecording() || e.mods.isPopupMenu() ? Hit() : findHit (e.getPosition());
    brush = {};
}

void TakeList::mouseDrag (const juce::MouseEvent& e)
{
    if (pressed.part != Part::body || e.getDistanceFromDragStart() < 4)
        return;
    brush = juce::Range<double>::between (timeAt (e.getMouseDownX()), timeAt (e.x));
    repaint();
}

void TakeList::mouseUp (const juce::MouseEvent& e)
{
    const auto press = std::exchange (pressed, {});
    const auto painted = std::exchange (brush, {});
    const auto* track = getTrack();
    if (press.part == Part::none || track == nullptr || c.session.isRecording())
        return;
    const auto found = std::find_if (track->takes.begin(), track->takes.end(), [&] (const Clip& t) { return t.id == press.take; });
    if (found == track->takes.end())
        return;
    const auto take = *found;
    if (press.part == Part::body && ! painted.isEmpty())
        return use (take.id, painted.getStart(), painted.getEnd());
    const auto hit = findHit (e.getPosition());
    if (hit.take != press.take || hit.part != press.part)
        return;
    if (press.part == Part::body)
    {
        const auto stretch = stretchAt (*track, take, timeAt (e.x));
        use (take.id, stretch.getStart(), stretch.getEnd());
    }
    else if (press.part == Part::use)
        use (take.id, take.start, take.end());
    else
        c.session.edit ([&, trackId = track->id] (Project& p) { std::erase_if (p.findTrack (trackId)->takes, [&] (const Clip& t) { return t.id == take.id; }); });
}

void TakeList::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel)
{
    if (e.mods.isCtrlDown() || e.mods.isShiftDown() || std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
    {
        if (c.view.wheelTimeline)
            c.view.wheelTimeline (juce::jmax (0, e.x - left()), e.mods, wheel);
        return;
    }
    scrollY -= juce::roundToInt (wheel.deltaY * 200.0f);
    changeListenerCallback (nullptr);
}

//==============================================================================
void TakeList::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff080d12));
    const auto* track = getTrack();
    if (track == nullptr || track->takes.empty())
    {
        g.setColour (Colours::muted);
        g.setFont (font (15.0f));
        auto area = getLocalBounds().withSizeKeepingCentre (juce::jmin (getWidth() - 40, 620), 60);
        g.drawText (track == nullptr ? "Pick a track to see its takes." : "Everything you record on " + track->name + " is kept here as a take.", area.removeFromTop (24), juce::Justification::centred, true);
        if (track != nullptr)
        {
            g.setColour (Colours::faint);
            g.drawText ("Turn the loop on and record to sing a part again and again.", area.removeFromTop (24), juce::Justification::centred, true);
        }
        return;
    }
    const int count = (int) track->takes.size();
    for (int lane = 0; lane < count; ++lane)
    {
        const juce::Rectangle<int> area (0, lane * kLane - scrollY, getWidth(), kLane);
        if (area.intersects (getLocalBounds()))
            paintTake (g, *track, track->takes[(size_t) (count - 1 - lane)], count - lane, area);
    }

    // Where the track itself is cut, so it's clear what a click will pick.
    g.setColour (Colours::text.withAlpha (0.16f));
    for (const auto& clip : track->clips)
        for (const double edge : { clip.start, clip.end() })
            if (const float x = xFor (edge); x > (float) left())
                g.fillRect (x, 0.0f, 1.0f, (float) juce::jmin (getHeight(), count * kLane - scrollY));
    if (playheadX >= left())
    {
        g.setColour (Colours::text);
        g.fillRect (playheadX, 0, 1, getHeight());
    }
}

void TakeList::paintTake (juce::Graphics& g, const Track& track, const Clip& take, int number, juce::Rectangle<int> lane) const
{
    const auto accent = Colours::echo;
    auto label = lane.withWidth (left());
    g.setColour (Colours::panel);
    g.fillRect (label);
    g.setColour (juce::Colour (0xff04070a));
    g.fillRect (lane.withTrimmedTop (kLane - 1));

    // Which parts of it are on the track now
    juce::Array<juce::Range<double>> playing;
    for (const auto& clip : track.clips)
        if (clip.isNotes == take.isNotes && (take.isNotes ? clip.name == take.name : clip.file == take.file)
             && std::abs ((clip.start - clip.offset) - (take.start - take.offset)) < 1.0e-4)
            if (const auto part = juce::Range<double> (clip.start, clip.end()).getIntersectionWith ({ take.start, take.end() }); ! part.isEmpty())
                playing.add (part);

    // Over the takes, the number, name and buttons
    auto text = label.reduced (12, 0).withTrimmedRight (92);
    g.setFont (font (20.0f, Weight::semibold));
    g.setColour (playing.isEmpty() ? Colours::faint : accent);
    g.drawText (juce::String (number), text.removeFromLeft (30), juce::Justification::centredLeft, false);
    g.setFont (font (14.0f));
    g.setColour (playing.isEmpty() ? Colours::muted : Colours::text);
    g.drawFittedText (take.name, text, juce::Justification::centredLeft, 2, 0.9f);
    const bool here = hovered.take == take.id;
    const auto button = juce::Rectangle<int> (left() - 102, lane.getY(), 62, kLane).withSizeKeepingCentre (62, 26).toFloat();
    g.setColour (here && hovered.part == Part::use ? accent.withAlpha (0.35f) : Colours::raised);
    g.fillRoundedRectangle (button, 3.0f);
    g.setColour (Colours::text);
    g.setFont (font (14.0f, Weight::medium));
    g.drawText ("Use all", button, juce::Justification::centred, false);
    const auto cross = juce::Rectangle<int> (left() - 34, lane.getY(), 30, kLane).withSizeKeepingCentre (9, 9).toFloat();
    g.setColour (here && hovered.part == Part::remove ? Colours::text : Colours::faint);
    g.drawLine ({ cross.getTopLeft(), cross.getBottomRight() }, 1.5f);
    g.drawLine ({ cross.getTopRight(), cross.getBottomLeft() }, 1.5f);

    // The recording
    juce::Graphics::ScopedSaveState state (g);
    g.reduceClipRegion (lane.withTrimmedLeft (left()));
    const auto body = juce::Rectangle<float>::leftTopRightBottom (xFor (take.start), (float) lane.getY() + 3.0f, xFor (take.end()), (float) lane.getBottom() - 4.0f);
    g.setColour (accent.withMultipliedSaturation (0.5f).withMultipliedBrightness (0.2f));
    g.fillRoundedRectangle (body, 3.0f);
    const auto paintSound = [&] (juce::Range<double> part, juce::Colour colour)
    {
        const int first = juce::jmax (left(), (int) xFor (part.getStart())), last = juce::jmin (getWidth(), (int) std::ceil (xFor (part.getEnd())));
        juce::RectangleList<float> shapes;
        if (take.isNotes)
        {
            const double beat = 60.0 / c.session.getProject().bpm;
            for (const auto& note : take.notes)
            {
                const double start = take.start - take.offset + note.start * beat;
                if (start >= part.getStart() && start < part.getEnd())
                    shapes.addWithoutMerging ({ xFor (start), body.getBottom() - 3.0f - (body.getHeight() - 6.0f) * (float) (note.pitch - 24) / 84.0f, juce::jmax (2.0f, (float) (note.length * beat * c.view.pixelsPerSecond) - 1.0f), 2.0f });
            }
        }
        else if (const auto audio = c.session.getAudio (take.file))
            for (int x = first; x < last; ++x)
            {
                const double from = timeAt (x) - take.start + take.offset, to = timeAt (x + 1) - take.start + take.offset;
                const auto range = audio->peaks.getRange (audio->buffer, juce::jmax ((juce::int64) 0, (juce::int64) (from * audio->sampleRate)), (juce::int64) (to * audio->sampleRate) + 1);
                const float top = body.getCentreY() - juce::jmin (1.0f, range.getEnd()) * body.getHeight() * 0.48f, bottom = body.getCentreY() - juce::jmax (-1.0f, range.getStart()) * body.getHeight() * 0.48f;
                shapes.addWithoutMerging ({ (float) x, top, 1.0f, juce::jmax (1.0f, bottom - top) });
            }
        g.setColour (colour);
        g.fillRectList (shapes);
    };
    paintSound ({ take.start, take.end() }, accent.withMultipliedSaturation (0.45f).withMultipliedBrightness (0.5f));
    for (const auto& part : playing)
    {
        const auto lit = body.withLeft (xFor (part.getStart())).withRight (xFor (part.getEnd()));
        g.setColour (accent.withAlpha (0.2f));
        g.fillRoundedRectangle (lit, 3.0f);
        paintSound (part, accent.brighter (0.25f));
        g.setColour (accent.withAlpha (0.8f));
        g.drawRoundedRectangle (lit.reduced (0.5f), 3.0f, 1.2f);
    }
    if (pressed.take == take.id && ! brush.isEmpty())
    {
        const auto part = brush.getIntersectionWith ({ take.start, take.end() });
        const auto over = body.withLeft (xFor (part.getStart())).withRight (xFor (part.getEnd()));
        g.setColour (Colours::text.withAlpha (0.16f));
        g.fillRect (over);
        g.setColour (Colours::text);
        g.drawRect (over, 1.4f);
    }
}

//==============================================================================
class Echo::Switch : public juce::Component
{
public:
    explicit Switch (Echo& e)
    {
        const std::pair<const char*, const char*> names[] { { "Strip", "The machines the voice goes through" }, { "Pitch", "Every sung note, to move and tune by hand" }, { "Takes", "Everything recorded on this track, to pick the best parts from" } };
        for (int i = 0; i < 3; ++i)
        {
            auto& button = buttons[(size_t) i];
            button.setButtonText (names[i].first);
            button.setTooltip (names[i].second);
            button.setColour (juce::TextButton::buttonOnColourId, Colours::echo.withMultipliedBrightness (0.45f));
            button.setColour (juce::TextButton::textColourOnId, Colours::text);
            button.onClick = [&e, i] { e.showView (i); };
            addAndMakeVisible (button);
        }
        keepKeyboardFree (*this);
        setSize (246, 30);
    }
    void resized() override
    {
        auto area = getLocalBounds().reduced (0, 3);
        for (auto& button : buttons)
            button.setBounds (area.removeFromLeft (80).withTrimmedRight (2));
    }
    std::array<juce::TextButton, 3> buttons;
};

Echo::Echo (Context context) : strip (context, "echo"), pitch (context), takes (context), buttons (std::make_unique<Switch> (*this))
{
    addChildComponent (strip);
    addChildComponent (pitch);
    addChildComponent (takes);
    showView (0);
}

Echo::~Echo() = default;

juce::Component& Echo::getSwitch()    { return *buttons; }

void Echo::showView (int view)
{
    for (const auto& [index, panel] : { std::pair (0, (juce::Component*) &strip), std::pair (1, (juce::Component*) &pitch), std::pair (2, (juce::Component*) &takes) })
    {
        panel->setVisible (index == view);
        buttons->buttons[(size_t) index].setToggleState (index == view, juce::dontSendNotification);
    }
}

void Echo::resized()
{
    for (auto* panel : std::initializer_list<juce::Component*> { &strip, &pitch, &takes })
        panel->setBounds (getLocalBounds());
}

} // namespace root
