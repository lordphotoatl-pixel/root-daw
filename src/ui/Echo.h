#pragma once

#include "Cursor.h"
#include "View.h"

namespace root
{

/** Every take recorded on the selected track, one under the other.
    Drag across the best part of one to use it. */
class TakeList : public juce::Component,
                 public juce::SettableTooltipClient,
                 public KeyTarget,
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
    /** Up and down choose a take, and Enter uses all of it. */
    bool pressKey (const juce::KeyPress&) override;

private:
    enum class Part { none, body, use, remove };
    struct Hit { int take = 0; Part part = Part::none; };

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    const Track* getTrack() const    { return c.session.getProject().findTrack (c.view.selectedTrack); }
    int left() const                 { return kNames; }
    static constexpr int kNames = 236;
    float xFor (double time) const   { return (float) left() + (float) ((time - scrolled()) * c.view.pixelsPerSecond); }
    double timeAt (int x) const      { return scrolled() + (x - left()) / c.view.pixelsPerSecond; }
    /** The song's own place, unless what matters here is out of sight there. */
    double scrolled() const          { return elsewhere.value_or (c.view.scrollSeconds); }
    /** Goes to a time if it can't be seen. */
    void lookAt (double time, double before);
    void lookAtChosen();
    Hit findHit (juce::Point<int>) const;
    /** The stretch around a time that plays from one clip on the track. */
    juce::Range<double> stretchAt (const Track&, const Clip& take, double time) const;
    void use (int takeId, double from, double to);
    void paintTake (juce::Graphics&, const Track&, const Clip& take, int number, juce::Rectangle<int> lane) const;

    Context c;
    int scrollY = 0, playheadX = -1, shownTrack = 0, keyed = -1;     // keyed: the line the arrows are on
    double seenScroll = -1.0, seenZoom = 0.0;
    std::optional<double> elsewhere;
    int shownClip = 0;
    double seenPlayhead = 0.0;
    bool wasShowing = false;
    Hit hovered, pressed;
    juce::Range<double> brush;
};

} // namespace root
