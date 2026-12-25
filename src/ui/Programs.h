#pragma once

#include "Pages.h"
#include "TransportBar.h"

namespace root
{

/** The top of Kiln's, Echo's or Stomp's own window: which track it's working on, playing, the clock and the way back. */
class ProgramBar : public WindowBar, private juce::ChangeListener, private juce::Timer
{
public:
    explicit ProgramBar (Context context);
    ~ProgramBar() override;
    std::function<void()> onPlay, onStop, onRecord, onBack, onTyping;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { refresh(); }
    void timerCallback() override;
    void refresh();

    Context c;
    IconButton stop { Icon::stop, "Stop" }, play { Icon::play, "Play or stop (Space)", Colours::play }, record { Icon::record, "Record armed tracks (R)", Colours::record };
    IconButton typing { Icon::keys, "Play the chosen track from your computer's keyboard (F2). F1 shows which key does what", Colours::listen };
    juce::TextButton back { "Back into Root" };
    juce::Rectangle<int> clockArea, songArea;
    juce::String clock;
};

/** What fills a program's own window: the bar, and the same page that Root's window shows otherwise. */
class ProgramView : public GlassView
{
public:
    ProgramView (Context context, App app, Page& page);
    ~ProgramView() override;
    void paint (juce::Graphics&) override;
    void resized() override;

    ProgramBar bar;
    Page& page;
    static constexpr int kSmallestWidth = 964, kSmallestHeight = 634;

private:
    void layGlass (bool live);
    Context c;
};

class ProgramWindow : public GlassWindow
{
public:
    ProgramWindow (Context context, App app, Page& page, juce::Rectangle<int> place);
    void closeButtonPressed() override    { program->bar.onBack(); }
    ProgramView* const program;
};

} // namespace root
