#pragma once

#include "engine/Session.h"
#include "Theme.h"
#include <bitset>
#include <map>
#include <set>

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
    std::set<int> selectedClips;                 // all of them, selectedClip among them
    std::set<int> automationShown;               // tracks whose automation is open in the timeline
    enum Page { kMixer, kNotes, kKiln, kEcho, kStomp, kInstruments = 100, kPitch, kTakes, kMastering };     // the last ones open a page at one of its parts
    int featured = 0;                            // the machine that Kiln shows large
    std::function<void (int x, const juce::ModifierKeys&, const juce::MouseWheelDetails&)> wheelTimeline;   // scrolls or zooms it from elsewhere
    std::function<void (int page)> openDock;     // brings up a page, or a panel of one
    std::function<void (int deviceId)> openPlugin;    // shows a plugin's own window
    std::map<int, std::pair<juce::uint32, float>> peaks;    // see Context::getDevicePeak
    std::function<void()> autoMix;               // see MainView
    std::function<void()> showPlugins;           // the list of plugins, and where to look for them
    bool metersBefore = false, metersAverage = true;    // meters look ahead of the faders, and show the average level inside the peak
    bool typeToPlay = false;                     // the computer keyboard plays notes instead of being shortcuts

    // How the chosen track is played, on any page and with any keyboard
    int playOn = 0;                              // 0 is what suits the instrument, or guitar, bass, keys and pads
    int playOctave = 4, chordStyle = 0;
    float touch = 0.5f;                          // how hard, from 0.1 to 1
    bool ring = false;                           // notes ring on after they're let go
    std::bitset<128> typed;                      // what the computer keyboard is playing now
    void setPlaying (int octave, float howHard, bool ringOn)
    {
        octave = juce::jlimit (0, 8, octave);
        howHard = juce::jlimit (0.1f, 1.0f, howHard);
        if (octave == playOctave && juce::approximatelyEqual (howHard, touch) && ringOn == ring)
            return;
        playOctave = octave;
        touch = howHard;
        ring = ringOn;
        sendChangeMessage();
    }

    void select (int trackId, int clipId)
    {
        const auto clips = clipId != 0 ? std::set<int> { clipId } : std::set<int>();
        if (selectedTrack != trackId || selectedClip != clipId || selectedClips != clips)
        {
            selectedTrack = trackId;
            selectedClip = clipId;
            selectedClips = clips;
            sendChangeMessage();
        }
    }
    void selectClips (std::set<int> clips)
    {
        selectedClips = std::move (clips);
        if (! selectedClips.contains (selectedClip))
            selectedClip = selectedClips.empty() ? 0 : *selectedClips.begin();
        sendChangeMessage();
    }

    bool isShowingAutomation (int trackId) const    { return automationShown.contains (trackId); }
    void showAutomation (int trackId, bool show)
    {
        if (show)
            automationShown.insert (trackId);
        else
            automationShown.erase (trackId);
        sendChangeMessage();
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

    /** The loudest a machine has been lately. More than one picture of it can ask at the same time. */
    float getDevicePeak (int deviceId) const
    {
        auto& [when, peak] = view.peaks[deviceId];
        if (const auto now = juce::Time::getMillisecondCounter(); now - when > 24)
        {
            when = now;
            peak = session.takeDevicePeak (deviceId);
        }
        return peak;
    }
    double playheadSeconds() const    { return (double) engine.getPlayhead() / engine.getSampleRate(); }
};

} // namespace root
