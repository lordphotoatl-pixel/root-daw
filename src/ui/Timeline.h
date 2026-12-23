#pragma once

#include "Browser.h"
#include "Notes.h"
#include "Rack.h"

namespace root
{

class TrackHeader;

/** The main recording stage: ruler, track headers and clips. */
class Timeline : public juce::Component,
                 public juce::FileDragAndDropTarget,
                 public juce::DragAndDropTarget,
                 private juce::ChangeListener,
                 private juce::ScrollBar::Listener,
                 private juce::Timer
{
public:
    explicit Timeline (Context context);
    ~Timeline() override;

    static constexpr int kHeaderWidth = 236, kRulerHeight = 40, kTrackHeight = 88;

    void zoom (double factor, int anchorX);
    void zoomToFit();
    void deleteSelection();
    void splitAtPlayhead();
    void duplicateSelection();
    void addTrack();

    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override;

    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragMove (const juce::StringArray&, int x, int y) override     { showDrop ({ x, y }); }
    void fileDragExit (const juce::StringArray&) override                   { hideDrop(); }
    void filesDropped (const juce::StringArray& files, int x, int y) override;
    bool isInterestedInDragSource (const SourceDetails&) override;
    void itemDragMove (const SourceDetails&) override;
    void itemDragExit (const SourceDetails&) override                       { hideDrop(); }
    void itemDropped (const SourceDetails&) override;

private:
    class Ruler;
    class Lanes;
    class Playhead;

    double timeAt (int x) const     { return c.view.scrollSeconds + x / c.view.pixelsPerSecond; }
    float  xFor (double time) const { return (float) ((time - c.view.scrollSeconds) * c.view.pixelsPerSecond); }
    /** Index of the track at a height within the lanes. May be out of range. */
    int trackIndexAt (int y) const  { return juce::roundToInt (std::floor ((double) (y + c.view.scrollY) / kTrackHeight)); }

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void scrollBarMoved (juce::ScrollBar*, double newStart) override;
    void timerCallback() override;
    void moveBy (int x, const juce::ModifierKeys&, const juce::MouseWheelDetails&);
    void updateScrollBars();
    void scrollTo (double seconds);
    void placePlayhead();
    void showDrop (juce::Point<int> position);
    void hideDrop();
    void drop (const juce::Array<juce::File>& files, juce::Point<int> position);

    Context c;
    std::unique_ptr<Ruler> ruler;
    std::unique_ptr<Lanes> lanes;
    std::unique_ptr<Playhead> playhead;
    juce::Component headerArea;
    std::vector<std::unique_ptr<TrackHeader>> headers;
    juce::TextButton addButton { "Add track" };
    juce::ScrollBar horizontal { false }, vertical { true };
    int dropTrack = -1;
    double dropTime = 0.0, drawnUpTo = 0.0;
    int ticks = 0;
};

} // namespace root
