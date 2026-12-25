#include "Programs.h"

namespace root
{

ProgramBar::ProgramBar (Context context) : c (context)
{
    for (auto* child : std::initializer_list<juce::Component*> { &stop, &play, &record, &typing, &back })
        addAndMakeVisible (child);
    stop.makeRound();
    play.makeRound (Colours::play);
    record.makeRound (Colours::record);
    stop.onClick   = [this] { onStop(); };
    play.onClick   = [this] { onPlay(); };
    record.onClick = [this] { onRecord(); };
    typing.onClick = [this] { onTyping(); };
    typing.makeRound();
    back.onClick   = [this] { onBack(); };
    back.setTooltip ("Close this window. The program goes back into Root's");
    keepKeyboardFree (*this);
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    refresh();
    startTimerHz (24);
}

ProgramBar::~ProgramBar()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void ProgramBar::refresh()
{
    timerCallback();
    repaint (songArea);
}

void ProgramBar::timerCallback()
{
    play.setToggleState (c.engine.isPlaying(), juce::dontSendNotification);
    typing.setToggleState (c.view.typeToPlay, juce::dontSendNotification);
    record.setToggleState (c.session.isRecording(), juce::dontSendNotification);
    const auto& p = c.session.getProject();
    const double beats = c.playheadSeconds() * p.bpm / 60.0;
    const int perBar = juce::jmax (1, juce::roundToInt (p.secondsPerBar() * p.bpm / 60.0)), beat = juce::jmax (0, (int) std::floor (beats + 1.0e-6));
    const auto now = juce::String (beat / perBar + 1).paddedLeft ('0', 3) + "." + juce::String (beat % perBar + 1);
    if (std::exchange (clock, now) != now)
        repaint (clockArea);
}

void ProgramBar::resized()
{
    auto area = getLocalBounds().reduced (12, 0);
    back.setBounds (area.removeFromRight (128).withSizeKeepingCentre (126, 28));
    area.removeFromRight (10);
    auto middle = getLocalBounds().withSizeKeepingCentre (236, getHeight());
    for (auto* button : { &stop, &play, &record, &typing })
        button->setBounds (middle.removeFromLeft (36).withSizeKeepingCentre (30, 30));
    middle.removeFromLeft (10);
    clockArea = middle.withSizeKeepingCentre (middle.getWidth(), 28);
    songArea = area.withLeft (clockArea.getRight() + 14);
}

void ProgramBar::paint (juce::Graphics& g)
{
    WindowBar::paint (g);
    glass::draw (g, clockArea.toFloat(), 10.0f, glass::Piece::well);
    drawCounter (g, clock, clockArea.toFloat().withSizeKeepingCentre (40.0f, 28.0f), 16.0f, Colours::text);
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    g.setFont (font (13.5f));
    g.setColour (Colours::muted);
    g.drawText (c.session.getProject().name + (track != nullptr ? ", " + track->name : c.view.selectedTrack == Project::kMaster ? ", Mix Bus" : ""), songArea, juce::Justification::centredRight, true);
}

//==============================================================================
ProgramView::ProgramView (Context context, App app, Page& p) : GlassView (app), bar (context), page (p), c (context)
{
    addAndMakeVisible (bar);
    page.onLayout = [this] (bool live) { layGlass (live); };
    addAndMakeVisible (page);
}

ProgramView::~ProgramView()
{
    if (page.getParentComponent() == this)
    {
        page.onLayout = nullptr;
        removeChildComponent (&page);
    }
}

void ProgramView::layGlass (bool live)
{
    startGlass();
    addSlabs (page, page.getSlabs());
    finishGlass (live);
}

/** Its colour glows round the window while recording, as round Root's own. */
void ProgramView::paint (juce::Graphics& g)
{
    GlassView::paint (g);
    if (c.session.isRecording())
        paintRecording (g);
}

void ProgramView::resized()
{
    GlassView::resized();
    auto area = getLocalBounds().reduced (fillsScreen() ? 4 : kEdge);
    bar.setBounds (area.removeFromTop (WindowBar::kHeight));
    page.setBounds (area.reduced (10, 0).withTrimmedBottom (10));
    layGlass (false);
}

//==============================================================================
ProgramWindow::ProgramWindow (Context context, App app, Page& page, juce::Rectangle<int> place)
    : GlassWindow (lookOf (app).name, { ProgramView::kSmallestWidth, ProgramView::kSmallestHeight }), program (new ProgramView (context, app, page))
{
    setBounds (place);
    setView (program, &program->bar);
    setVisible (true);
    dress();
}

} // namespace root
