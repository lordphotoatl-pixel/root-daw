#pragma once

#include "Glass.h"
#include "View.h"
#include "engine/Remote.h"

namespace root
{

/** Root's side of Soul's small panels: tells what's open and what the chosen track is doing, and does what's pressed there.
    What it does goes through the same doors as Root's own buttons, so it can be undone in the same way. */
class RemoteDesk : private juce::Timer
{
public:
    struct Hooks
    {
        std::function<bool()> isSongOpen;
        std::function<bool (App)> isOpen;
        std::function<juce::String()> play, record;      // what's in the way, or nothing
        std::function<void (App)> show;
    };
    RemoteDesk (Context context, const juce::File& file, Hooks hooks);
    ~RemoteDesk() override;

    juce::var describe() const;
    juce::var describeLevels() const;
    /** Does one thing that was asked for. Gives what's in the way, or nothing. */
    juce::String obey (const juce::var& order);
    bool isListening() const    { return listening; }

    static constexpr int kMostTracks = 16, kMostMachines = 6;

private:
    void timerCallback() override;
    /** Values that come one after another from a slider are one step to undo. */
    void hold (const juce::String& what, const std::function<void()>& begin);
    void letGo();
    juce::String carryOut (const juce::var& order);
    void followTake();
    juce::String turn (int trackId, const Control& control, float value);
    juce::String turnVoice (const char* type, const char* param, float value);
    /** Whether a machine is still on the chosen track, in this program. */
    bool isThere (int deviceId, App program) const;
    const Track* chosen() const    { return c.session.getProject().findTrack (c.view.selectedTrack); }

    Context c;
    const Hooks hooks;
    Remote remote;
    bool listening = false;
    juce::String held;
    juce::uint32 heldAt = 0;
    int heldRevision = 0;
    bool heldControl = false;
    Project beforeTempo;

    // The last take, to throw away if it's still the last thing that happened
    int takesTrack = 0, takesBefore = 0, takeRevision = -1;
    bool wasRecording = false;
    int ticks = 0;
};

} // namespace root
