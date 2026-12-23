#pragma once

#include "Browser.h"
#include "Notes.h"
#include "Rack.h"

namespace root
{

class TrackHeader;
class LaneHeader;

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

    static constexpr int kHeaderWidth = 236, kRulerHeight = 56, kTrackHeight = 88, kLaneHeight = 58, kMasterHeight = 26;

    void zoom (double factor, int anchorX);
    void zoomToFit();
    void deleteSelection();
    void copySelection (bool cut);
    /** Puts what was copied at the playhead, on the selected track and the ones below it. */
    void paste();
    void selectAll();
    void addMarkerAtPlayhead();
    void jumpToMarker (int direction);
    void splitAtPlayhead();
    void duplicateSelection();
    void addTrack();
    void addGroupTrack();
    void showTrack (int trackId);
    static constexpr const char* kTrackDragId = "root-track:";

    void paint (juce::Graphics&) override;
    void paintOverChildren (juce::Graphics&) override;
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
    /** A track, one of its lines of automation, or the heading above the master's. */
    struct Row { int y = 0, height = 0, track = 0, trackId = 0; bool isLane = false; Control control; };    // track is -1 for the master
    void layOutRows();
    /** Heights are within the lanes, scrolled as they are now. Null if there's nothing there. */
    const Row* rowAt (int y) const;
    /** Index of the track at a height. Past the last one, it's the number of tracks. */
    int trackIndexAt (int y) const;
    int yOfTrack (int index) const;
    int getContentHeight() const    { return rows.empty() ? 0 : rows.back().y + rows.back().height; }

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
    std::vector<Row> rows;
    std::vector<std::unique_ptr<TrackHeader>> headers;
    std::vector<std::unique_ptr<LaneHeader>> laneHeaders;
    std::unique_ptr<juce::Component> masterHeader;
    juce::TextButton addButton { "Add track" }, groupButton { "Add group" };
    juce::ScrollBar horizontal { false }, vertical { true };
    int dropTrack = -1, dropGap = -1;            // a gap between tracks, when it's a track that's being moved
    struct Copied { int track = 0; Clip clip; };     // counted from the topmost track
    std::vector<Copied> clipboard;
    double dropTime = 0.0, drawnUpTo = 0.0;
    bool droppingMachine = false;
    int ticks = 0;
};

} // namespace root
