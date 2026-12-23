#pragma once

#include "PitchEditor.h"
#include "Rack.h"

namespace root
{

/** Every take recorded on the selected track, one under the other and in line with the timeline above.
    Drag across the best part of one to use it. */
class TakeList : public juce::Component,
                 public juce::SettableTooltipClient,
                 private juce::ChangeListener,
                 private juce::Timer
{
public:
    explicit TakeList (Context context);
    ~TakeList() override;

    void paint (juce::Graphics&) override;
    void visibilityChanged() override;
    void mouseMove (const juce::MouseEvent&) override;
    void mouseExit (const juce::MouseEvent&) override;
    void mouseDown (const juce::MouseEvent&) override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseUp (const juce::MouseEvent&) override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

private:
    enum class Part { none, body, use, remove };
    struct Hit { int take = 0; Part part = Part::none; };

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    const Track* getTrack() const    { return c.session.getProject().findTrack (c.view.selectedTrack); }
    int left() const                 { return c.view.lanesLeft; }
    float xFor (double time) const   { return (float) left() + (float) ((time - c.view.scrollSeconds) * c.view.pixelsPerSecond); }
    double timeAt (int x) const      { return c.view.scrollSeconds + (x - left()) / c.view.pixelsPerSecond; }
    Hit findHit (juce::Point<int>) const;
    /** The stretch around a time that plays from one clip on the track. */
    juce::Range<double> stretchAt (const Track&, const Clip& take, double time) const;
    void use (int takeId, double from, double to);
    void paintTake (juce::Graphics&, const Track&, const Clip& take, int number, juce::Rectangle<int> lane) const;

    Context c;
    int scrollY = 0, playheadX = -1, shownTrack = 0;
    double seenScroll = -1.0, seenZoom = 0.0;
    int seenLeft = 0;
    Hit hovered, pressed;
    juce::Range<double> brush;
};

/** The vocal module: its strip of machines, the pitch editor and the takes, one at a time. */
class Echo : public juce::Component
{
public:
    explicit Echo (Context context);
    ~Echo() override;

    /** The buttons that switch between the views, for the row of tabs. */
    juce::Component& getSwitch();
    void showView (int view);
    bool handleKey (const juce::KeyPress& key)    { return pitch.isVisible() && pitch.handleKey (key); }

    void resized() override;

private:
    class Switch;
    Rack strip;
    PitchEditor pitch;
    TakeList takes;
    std::unique_ptr<Switch> buttons;
};

} // namespace root
