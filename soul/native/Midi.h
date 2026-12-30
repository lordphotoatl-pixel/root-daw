#pragma once
// MIDI keyboards and pads on this computer, open only while somebody has an instrument in their hands, because Windows lends each of them to one program at a time.
#include <juce_audio_devices/juce_audio_devices.h>

namespace soul
{

class MidiKeys : private juce::MidiInputCallback, private juce::AsyncUpdater
{
public:
    /** tell gets whole messages for the page: { t: midi, names } and { t: midi, e: [[status, a, b]] }. It may be called from any thread. */
    explicit MidiKeys (std::function<void (const juce::var&)> tell) : say (std::move (tell)) {}
    ~MidiKeys() override;

    /** Opens everything that's plugged in, or lets it all go. From any thread. */
    void want (bool on)     { wanted = on; triggerAsyncUpdate(); }
    /** What a message is for the page, or nothing for clocks and other chatter. */
    static juce::var toPage (const juce::MidiMessage&);

private:
    void handleIncomingMidiMessage (juce::MidiInput*, const juce::MidiMessage&) override;
    void handleAsyncUpdate() override;

    const std::function<void (const juce::var&)> say;
    std::atomic<bool> wanted { false };
    std::map<juce::String, std::unique_ptr<juce::MidiInput>> open;
    std::optional<juce::MidiDeviceListConnection> changes;
};

} // namespace soul
