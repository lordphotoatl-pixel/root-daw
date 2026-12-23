#pragma once

#include "engine/Session.h"
#include "Theme.h"

namespace root
{

/** What the panels share about the view: zoom, scroll, snap and selection. */
struct ViewState : juce::ChangeBroadcaster
{
    double pixelsPerSecond = 60.0;
    double scrollSeconds = 0.0;
    int scrollY = 0;
    double snapBeats = 1.0;          // 0 = off, -1 = whole bars
    int selectedClip = 0, selectedTrack = 0;     // the track can be Project::kMaster
    enum Page { kMixer, kNotes, kKiln, kEcho, kStomp, kInstruments = 100, kPitch, kTakes };     // the last three open a page at one of its views
    int lanesLeft = 236;                         // how far from the window's left edge the timeline's lanes begin
    std::function<void (int x, const juce::ModifierKeys&, const juce::MouseWheelDetails&)> wheelTimeline;   // scrolls or zooms it from elsewhere
    std::function<void (int page)> openDock;     // brings up a panel at the bottom
    bool typeToPlay = false;                     // the computer keyboard plays notes instead of being shortcuts

    void select (int trackId, int clipId)
    {
        if (selectedTrack != trackId || selectedClip != clipId)
        {
            selectedTrack = trackId;
            selectedClip = clipId;
            sendChangeMessage();
        }
    }

    double snap (double time, const Project& project) const
    {
        if (std::abs (snapBeats) < 1.0e-9)
            return juce::jmax (0.0, time);
        const double grid = snapBeats < 0.0 ? project.secondsPerBar() : snapBeats * 60.0 / project.bpm;
        return juce::jmax (0.0, std::round (time / grid) * grid);
    }
};

/** Everything a panel needs to do its job. */
struct Context
{
    Engine& engine;
    Session& session;
    ViewState& view;
    juce::AudioDeviceManager& devices;

    double playheadSeconds() const    { return (double) engine.getPlayhead() / engine.getSampleRate(); }
};

} // namespace root
