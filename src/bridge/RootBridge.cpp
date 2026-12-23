// The Root Bridge: a plugin for other DAWs that carries sound to and from Root on the same computer.
#include "engine/Bridge.h"
#include <juce_audio_utils/juce_audio_utils.h>

class RootBridge : public juce::AudioProcessor,
                   private juce::AsyncUpdater
{
public:
    enum Mode { send, receive, insert };

    RootBridge()
        : AudioProcessor (BusesProperties().withInput ("In", juce::AudioChannelSet::stereo()).withOutput ("Out", juce::AudioChannelSet::stereo()))
    {
        addParameter (lane = new juce::AudioParameterInt ({ "lane", 1 }, "Lane", 1, root::Bridge::kLanes, 1));
        addParameter (mode = new juce::AudioParameterChoice ({ "mode", 1 }, "Mode", { "Send to Root", "Receive from Root", "Insert through Root" }, send));
        addParameter (measure = new juce::AudioParameterBool ({ "measure", 1 }, "Measure delay", false));
    }
    ~RootBridge() override    { cancelPendingUpdate(); }

    const juce::String getName() const override                  { return "Root Bridge"; }
    void prepareToPlay (double, int block) override
    {
        if (bridge == nullptr)
            bridge = root::Bridge::open();
        back.setSize (2, juce::jmax (block, 8192));
        reader.reset();
        listening = 0;
        updateLatency();
    }
    void releaseResources() override                             {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    {
        return l.getMainInputChannelSet() == juce::AudioChannelSet::stereo() && l.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
    }
    double getTailLengthSeconds() const override                 { return 0.0; }
    bool acceptsMidi() const override                            { return false; }
    bool producesMidi() const override                           { return false; }
    juce::AudioProcessorEditor* createEditor() override          { return new juce::GenericAudioProcessorEditor (*this); }
    bool hasEditor() const override                              { return true; }
    int getNumPrograms() override                                { return 1; }
    int getCurrentProgram() override                             { return 0; }
    void setCurrentProgram (int) override                        {}
    const juce::String getProgramName (int) override             { return {}; }
    void changeProgramName (int, const juce::String&) override   {}

    using AudioProcessor::processBlock;
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) override
    {
        const int count = buffer.getNumSamples(), where = lane->get() - 1, what = mode->getIndex();
        if (bridge == nullptr || count > back.getNumSamples())
            return;
        if (std::exchange (lastLane, where) != where)
            reader.reset();
        if (std::exchange (lastMode, what) != what)
            triggerAsyncUpdate();     // only an insert is late

        auto* left = buffer.getWritePointer (0);
        auto* right = buffer.getWritePointer (1);
        const bool measuring = what == insert && measure->get();
        if (measuring && ! std::exchange (wasMeasuring, true))
            listening = (int) getSampleRate();
        else if (! measuring)
        {
            wasMeasuring = false;
            listening = 0;
        }
        if (listening > 0)   // nothing but one click, once what was on its way has died down
        {
            buffer.clear();
            const int half = (int) getSampleRate() / 2;
            if (listening > half && listening - count <= half)
                left[listening - half - 1] = right[listening - half - 1] = 0.7f;
        }
        if (what != receive)
            bridge->write (root::Bridge::toRoot, where, left, right, count, getSampleRate());
        if (what == send)
            return;

        const bool alive = reader.read (bridge->getRing (root::Bridge::fromRoot, where), back.getWritePointer (0), back.getWritePointer (1), count, getSampleRate());
        if (listening > 0)
        {
            const int clickAt = listening - (int) getSampleRate() / 2 - 1;
            for (int n = juce::jmax (0, clickAt); n < count && listening > 0; ++n)
                if (std::abs (back.getSample (0, n)) > 0.05f)
                {
                    found = n - clickAt;
                    listening = 0;
                    triggerAsyncUpdate();
                }
            buffer.clear();
            if (listening > 0)
            {
                listening = juce::jmax (0, listening - count);
                if (listening == 0)
                    triggerAsyncUpdate();   // nothing came back, so the delay stays what it was
            }
            return;
        }
        for (int ch = 0; ch < 2; ++ch)
        {
            if (what == receive)
                buffer.addFrom (ch, 0, back, ch, 0, count);
            else if (alive)      // with no Root at the other end, the sound goes by
                buffer.copyFrom (ch, 0, back, ch, 0, count);
        }
    }

    void getStateInformation (juce::MemoryBlock& block) override
    {
        juce::MemoryOutputStream stream (block, false);
        stream.writeInt (lane->get());
        stream.writeInt (mode->getIndex());
        stream.writeInt (found);
    }
    void setStateInformation (const void* data, int size) override
    {
        juce::MemoryInputStream stream (data, (size_t) size, false);
        *lane = juce::jlimit (1, root::Bridge::kLanes, stream.readInt());
        *mode = juce::jlimit (0, 2, stream.readInt());
        found = juce::jlimit (0, 1 << 18, stream.readInt());
        updateLatency();
    }

private:
    void handleAsyncUpdate() override
    {
        updateLatency();
        if (measure->get() && listening == 0)
            measure->setValueNotifyingHost (0.0f);
    }
    void updateLatency()    { setLatencySamples (mode->getIndex() == insert ? found.load() : 0); }

    juce::AudioParameterInt* lane;
    juce::AudioParameterChoice* mode;
    juce::AudioParameterBool* measure;
    std::unique_ptr<root::Bridge> bridge;
    root::BridgeReader reader;
    juce::AudioBuffer<float> back;
    int lastLane = -1, lastMode = -1;
    std::atomic<int> listening { 0 };
    bool wasMeasuring = false;
    std::atomic<int> found { 0 };
};

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()    { return new RootBridge(); }
