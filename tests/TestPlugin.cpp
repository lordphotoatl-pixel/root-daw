// A plugin that does simple things exactly, so the tests can tell whether Root runs it properly.
#include <juce_audio_utils/juce_audio_utils.h>

class TestPlugin : public juce::AudioProcessor
{
public:
    static constexpr int kDelay = 100;

    TestPlugin()
        : AudioProcessor (getMood() == "mono" ? BusesProperties().withInput ("In", juce::AudioChannelSet::mono()).withOutput ("Out", juce::AudioChannelSet::mono())
                                              : BusesProperties().withInput ("In", juce::AudioChannelSet::stereo()).withOutput ("Out", juce::AudioChannelSet::stereo())
                                                                 .withInput ("Key", juce::AudioChannelSet::stereo(), false))
    {
        const auto mood = getMood();
        if (mood == "crash")
            std::abort();
        addParameter (gain = new juce::AudioParameterFloat ({ "gain", 1 }, "Gain", 0.0f, 1.0f, 1.0f));
        addParameter (mode = new juce::AudioParameterChoice ({ "mode", 1 }, "Mode", { "Plain", "Flipped" }, 0));
        addParameter (trouble = new juce::AudioParameterChoice ({ "trouble", 1 }, "Trouble", { "None", "Crash", "Hang" }, 0));
        setLatencySamples (kDelay);
    }
    static juce::String getMood()    { return juce::SystemStats::getEnvironmentVariable ("ROOT_TEST_PLUGIN_MOOD", {}); }

    const juce::String getName() const override                  { return "Root Test Plugin"; }
    void prepareToPlay (double, int) override                    { line.setSize (2, kDelay); line.clear(); at = 0; }
    void releaseResources() override                             {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override    { return l.getMainOutputChannelSet() == (getMood() == "mono" ? juce::AudioChannelSet::mono() : juce::AudioChannelSet::stereo()); }
    double getTailLengthSeconds() const override                 { return 0.0; }
    bool acceptsMidi() const override                            { return true; }
    bool producesMidi() const override                           { return false; }
    juce::AudioProcessorEditor* createEditor() override          { return new juce::GenericAudioProcessorEditor (*this); }
    bool hasEditor() const override                              { return true; }
    int getNumPrograms() override                                { return 1; }
    int getCurrentProgram() override                             { return 0; }
    void setCurrentProgram (int) override                        {}
    const juce::String getProgramName (int) override             { return {}; }
    void changeProgramName (int, const juce::String&) override   {}

    /** Out comes what went in, a little later, times the gain, plus a steady 0.25 while any note is held, plus the sidechain at once. */
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi) override
    {
        if (trouble->getIndex() == 1)
            std::abort();
        while (trouble->getIndex() == 2)
            juce::Thread::sleep (10);
        const auto key = getBusCount (true) > 1 && getChannelCountOfBus (true, 1) > 0 ? getBusBuffer (buffer, true, 1) : juce::AudioBuffer<float>();
        auto event = midi.begin();
        for (int n = 0; n < buffer.getNumSamples(); ++n)
        {
            for (; event != midi.end() && (*event).samplePosition <= n; ++event)
                held += (*event).getMessage().isNoteOn() ? 1 : (*event).getMessage().isNoteOff() && held > 0 ? -1 : 0;
            for (int ch = 0; ch < getMainBusNumOutputChannels(); ++ch)
            {
                auto& slot = line.getWritePointer (ch)[at];
                const float in = buffer.getSample (ch, n) + (held > 0 ? 0.25f : 0.0f);
                buffer.setSample (ch, n, slot * gain->get() * (mode->getIndex() == 1 ? -1.0f : 1.0f)
                                            + (ch < key.getNumChannels() ? key.getSample (ch, n) : 0.0f));
                slot = in;
            }
            at = (at + 1) % kDelay;
        }
    }

    void getStateInformation (juce::MemoryBlock& block) override
    {
        juce::MemoryOutputStream stream (block, false);
        stream.writeFloat (gain->get());
        stream.writeInt (mode->getIndex());
    }
    void setStateInformation (const void* data, int size) override
    {
        juce::MemoryInputStream stream (data, (size_t) size, false);
        *gain = stream.readFloat();
        *mode = stream.readInt();
    }

private:
    juce::AudioParameterFloat* gain;
    juce::AudioParameterChoice* mode;
    juce::AudioParameterChoice* trouble;
    juce::AudioBuffer<float> line;
    int at = 0, held = 0;
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()    { return new TestPlugin(); }
