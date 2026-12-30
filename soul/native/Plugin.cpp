// The Soul plugin. It passes a track's sound through untouched and, when someone asks it to, lets the Soul app hear it.
// Or, on another track, it brings in what everyone else in the studio says and plays.
#include "Look.h"
#include "Shared.h"
#include <juce_audio_utils/juce_audio_utils.h>

#if JUCE_MAC
static const char* const kMissing = "The Soul app isn't on this Mac. Drag it into Applications and open it once.";
#else
static const char* const kMissing = "The Soul app isn't on this computer. Run Soul's installer.";
#endif

class SoulPlugin : public juce::AudioProcessor, private juce::Timer
{
public:
    SoulPlugin()
        : AudioProcessor (BusesProperties().withInput ("In", juce::AudioChannelSet::stereo()).withOutput ("Out", juce::AudioChannelSet::stereo()))
    {
        addParameter (mode = new juce::AudioParameterChoice ({ "mode", 1 }, "Mode", { "Send to Soul", "Bring Soul in" }, 0));
        addParameter (volume = new juce::AudioParameterFloat ({ "volume", 1 }, "Soul volume", { -60.0f, 12.0f, 0.1f }, 0.0f, juce::AudioParameterFloatAttributes().withLabel ("dB")));
    }
    ~SoulPlugin() override
    {
        stopTimer();
        if (auto* s = slot.load(); s != nullptr && s->owner == id)
        {
            s->sending = 0;
            s->owner = 0;
        }
    }

    /** Takes a place among this computer's plugins. Not in the constructor, so a DAW that only looks at the plugin leaves no trace. */
    void connect()
    {
        if (link == nullptr)
            link = std::make_unique<soul::Link>();
        if (! *link)
            return;
        auto* s = slot.load();
        if (s != nullptr && s->owner == id)
            return;
        s = link->claim (id);
        if (s != nullptr)
        {
            s->name.set (label (*s));
            s->host.set (juce::PluginHostType().getHostDescription());
            s->mode = mode->getIndex();
        }
        slot = s;
        if (! isTimerRunning())
            startTimer (250);
    }

    void prepareToPlay (double, int block) override
    {
        extra.setSize (2, juce::jmax (64, block));
        reader.reset();
        gain.reset (getSampleRate(), 0.03);
        gain.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (volume->get(), -60.0f));
        if (juce::MessageManager::existsAndIsCurrentThread())
            connect();
        else
            juce::MessageManager::callAsync ([weak = juce::WeakReference<SoulPlugin> (this)] { if (weak != nullptr) weak->connect(); });
    }
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& l) const override
    {
        const auto in = l.getMainInputChannelSet(), out = l.getMainOutputChannelSet();
        return in == out && (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
    }

    void processBlock (juce::AudioBuffer<float>& sound, juce::MidiBuffer&) override    { process (sound); }
    void processBlock (juce::AudioBuffer<double>& sound, juce::MidiBuffer&) override    { process (sound); }
    bool supportsDoublePrecisionProcessing() const override    { return true; }
    void processBlockBypassed (juce::AudioBuffer<float>&, juce::MidiBuffer&) override    { stepAside(); }
    void processBlockBypassed (juce::AudioBuffer<double>&, juce::MidiBuffer&) override   { stepAside(); }

    const juce::String getName() const override                 { return "Soul"; }
    bool acceptsMidi() const override                           { return false; }
    bool producesMidi() const override                          { return false; }
    double getTailLengthSeconds() const override                { return 0.0; }
    int getNumPrograms() override                               { return 1; }
    int getCurrentProgram() override                            { return 0; }
    void setCurrentProgram (int) override                       {}
    const juce::String getProgramName (int) override            { return {}; }
    void changeProgramName (int, const juce::String&) override  {}
    bool hasEditor() const override                             { return true; }
    juce::AudioProcessorEditor* createEditor() override;

    void updateTrackProperties (const TrackProperties& p) override
    {
        const juce::ScopedLock l (nameLock);
        track = p.name.value_or (juce::String());
    }
    void getStateInformation (juce::MemoryBlock& state) override
    {
        juce::MemoryOutputStream out (state, false);
        out << "{\"mode\":" << mode->getIndex() << ",\"volume\":" << volume->get() << "}";
    }
    void setStateInformation (const void* data, int size) override
    {
        const auto v = juce::JSON::parse (juce::String::fromUTF8 (static_cast<const char*> (data), size));
        if (! v.isObject())
            return;
        *mode = juce::jlimit (0, 1, (int) v["mode"]);
        *volume = juce::jlimit (-60.0f, 12.0f, (float) v["volume"]);
    }

    soul::Memory* shared() const    { return link != nullptr && *link ? link->operator->() : nullptr; }
    soul::Slot* place() const       { auto* s = slot.load(); return s != nullptr && s->owner == id ? s : nullptr; }

    juce::AudioParameterChoice* mode;
    juce::AudioParameterFloat* volume;
    std::atomic<float> peak { 0.0f };

private:
    /** The track's name, or a number where the DAW doesn't tell it (Root doesn't). */
    juce::String label (const soul::Slot& s) const
    {
        const juce::ScopedLock l (nameLock);
        return track.isNotEmpty() ? track : "Soul plugin " + juce::String ((int) (&s - shared()->slots) + 1);
    }
    void timerCallback() override
    {
        connect();
        if (auto* s = place())
        {
            s->beat = juce::Time::getMillisecondCounter();
            s->name.set (label (*s));
            s->mode = mode->getIndex();
            if (mode->getIndex() != soul::sendMode || ! shared()->isAppAlive())
                s->sending = 0;
        }
    }
    void stepAside() noexcept
    {
        peak = 0.0f;
        reader.reset();
        if (auto* s = place())
            s->beat = juce::Time::getMillisecondCounter();
    }

    /** No waiting, no memory asked for, no files, nothing but sums and copies. */
    template <typename Sample> void process (juce::AudioBuffer<Sample>& sound) noexcept
    {
        const juce::ScopedNoDenormals quick;
        const int samples = sound.getNumSamples(), channels = juce::jmin (2, sound.getNumChannels());
        auto* s = place();
        if (samples == 0 || channels == 0 || s == nullptr)
            return;
        s->beat = juce::Time::getMillisecondCounter();
        float loudest = 0.0f;
        for (int ch = 0; ch < channels; ++ch)
            loudest = juce::jmax (loudest, (float) sound.getMagnitude (ch, 0, samples));

        const bool live = ! isNonRealtime();       // a bounce runs faster than the clock, so nobody could listen to it
        if (mode->getIndex() == soul::sendMode)
        {
            reader.reset();
            if (live && s->sending != 0)
                send (*s, sound, channels, samples);
        }
        else if (live)
        {
            const float level = juce::Decibels::decibelsToGain (volume->get(), -60.0f);
            gain.setTargetValue (level);
            const int most = extra.getNumSamples();
            loudest = 0.0f;
            for (int from = 0; from < samples; from += most)
            {
                const int n = juce::jmin (most, samples - from);
                auto *left = extra.getWritePointer (0), *right = extra.getWritePointer (1);
                if (! reader.read (link->operator->()->back, left, right, n, getSampleRate()))
                    continue;
                for (int i = 0; i < n; ++i)
                {
                    const float g = gain.getNextValue();
                    left[i] *= g;
                    right[i] *= g;
                    loudest = juce::jmax (loudest, std::abs (left[i]), std::abs (right[i]));
                    if (channels == 1)
                        sound.addSample (0, from + i, (Sample) (0.5f * (left[i] + right[i])));
                    else
                    {
                        sound.addSample (0, from + i, (Sample) left[i]);
                        sound.addSample (1, from + i, (Sample) right[i]);
                    }
                }
            }
        }
        s->level = loudest;
        if (loudest > peak)
            peak = loudest;
    }

    template <typename Sample> void send (soul::Slot& s, const juce::AudioBuffer<Sample>& sound, int channels, int samples) noexcept
    {
        double seconds = 0.0, beats = 0.0, bpm = 0.0;
        bool playing = false;
        const double rate = getSampleRate();
        if (auto* head = getPlayHead())
            if (const auto p = head->getPosition())
            {
                playing = p->getIsPlaying() || p->getIsRecording();
                bpm = p->getBpm().orFallback (0.0);
                beats = p->getPpqPosition().orFallback (0.0);
                seconds = p->getTimeInSamples() ? (double) *p->getTimeInSamples() / rate : p->getTimeInSeconds().orFallback (0.0);
            }
        marker.mark (s, s.ring.written, rate, seconds, beats, bpm, playing);
        const auto* left = sound.getReadPointer (0);
        const auto* right = sound.getReadPointer (channels - 1);
        const int most = extra.getNumSamples();
        for (int from = 0; from < samples; from += most)
        {
            const int n = juce::jmin (most, samples - from);
            auto *l = extra.getWritePointer (0), *r = extra.getWritePointer (1);
            for (int i = 0; i < n; ++i)
            {
                l[i] = (float) left[from + i];
                r[i] = (float) right[from + i];
            }
            soul::writeRing (s.ring, l, r, n, rate, n);
        }
    }

    const juce::uint32 id = (juce::uint32) juce::Random::getSystemRandom().nextInt ({ 1, 0x7fffffff });
    std::unique_ptr<soul::Link> link;
    std::atomic<soul::Slot*> slot { nullptr };
    juce::AudioBuffer<float> extra;
    soul::Marker marker;
    root::BridgeReader reader;
    juce::SmoothedValue<float> gain;
    juce::CriticalSection nameLock;
    juce::String track;

    JUCE_DECLARE_WEAK_REFERENCEABLE (SoulPlugin)
};

//==============================================================================
class SoulEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    static constexpr int kWidth = 460, kHeight = 290;

    explicit SoulEditor (SoulPlugin& p) : AudioProcessorEditor (p), plugin (p)
    {
        for (auto* b : { &sendTab, &receiveTab, &main, &mic, &talk, &open, &studio })
            addAndMakeVisible (b);
        sendTab.onClick = [this] { setMode (0); };
        receiveTab.onClick = [this] { setMode (1); };
        main.onClick = [this]
        {
            auto* m = plugin.shared();
            auto* s = plugin.place();
            if (m == nullptr || ! m->isAppAlive())
                launch();
            else if (m->room.get().isEmpty())
                ++m->askShow;
            else if (s != nullptr)
                s->wants = s->sending != 0 ? 2 : 1;
        };
        mic.onClick = [this] { if (auto* m = plugin.shared()) ++m->askMic; };
        talk.onStateChange = [this]
        {
            if (const bool now = talk.isDown(); now != holding)
                if (auto* m = plugin.shared())
                    m->holdTalk += (holding = now) ? 1 : -1;
        };
        open.onClick = [this] { if (auto* m = plugin.shared(); m != nullptr && m->isAppAlive()) ++m->askShow; else launch(); };
        studio.onClick = [this] { showStudio (! showing); };
        volume.setSliderStyle (juce::Slider::LinearHorizontal);
        volume.setTextBoxStyle (juce::Slider::TextBoxRight, false, 62, 20);
        volume.setTextValueSuffix (" dB");
        volume.setTitle ("Volume of what comes in");
        volume.setColour (juce::Slider::trackColourId, soul::colour::red);
        volume.setColour (juce::Slider::backgroundColourId, juce::Colours::white.withAlpha (0.15f));
        volume.setColour (juce::Slider::thumbColourId, soul::colour::text);
        volume.setColour (juce::Slider::textBoxTextColourId, soul::colour::text);
        volume.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
        addChildComponent (volume);
        plugin.connect();
        timerCallback();
        setSize (kWidth, kHeight);
        startTimerHz (20);
    }
    ~SoulEditor() override
    {
        if (holding)
            if (auto* m = plugin.shared())
                --m->holdTalk;
    }

    void paint (juce::Graphics& g) override
    {
        soul::paintSky (g, getLocalBounds());
        auto area = getLocalBounds().removeFromTop (kHeight).reduced (14);
        auto top = area.removeFromTop (40);
        soul::paintLogo (g, top.removeFromLeft (40).toFloat().reduced (1.0f));
        top.removeFromLeft (10);
        g.setColour (soul::colour::text);
        g.setFont (soul::font (17.0f, true));
        g.drawText ("Soul", top.removeFromTop (22), juce::Justification::centredLeft);
        g.setColour (soul::colour::soft);
        g.setFont (soul::font (12.0f));
        g.drawText (where, top.withTrimmedRight (120), juce::Justification::centredLeft);

        const auto card = cardArea().toFloat();
        soul::paintGlass (g, card);
        auto in = cardArea().reduced (16, 0);
        in.removeFromTop (54);
        g.setColour (soul::colour::text);
        g.setFont (soul::font (13.0f));
        g.drawFittedText (says, in.removeFromTop (36), juce::Justification::topLeft, 2);
        const auto bar = in.removeFromTop (8).toFloat().withTrimmedTop (1.0f);
        g.setColour (juce::Colours::black.withAlpha (0.35f));
        g.fillRoundedRectangle (bar, 3.5f);
        const float full = juce::jlimit (0.0f, 1.0f, (juce::Decibels::gainToDecibels (level, -60.0f) + 60.0f) / 60.0f);
        if (full > 0.0f)
        {
            g.setGradientFill ({ soul::colour::red.withAlpha (active ? 1.0f : 0.45f), bar.getX(), 0.0f, soul::colour::redLit.withAlpha (active ? 1.0f : 0.45f), bar.getRight(), 0.0f, false });
            g.fillRoundedRectangle (bar.withWidth (juce::jmax (7.0f, bar.getWidth() * full)), 3.5f);
        }
    }

    void resized() override
    {
        auto area = getLocalBounds().removeFromTop (kHeight).reduced (14);
        auto top = area.removeFromTop (40);
        open.setBounds (top.removeFromRight (108).withSizeKeepingCentre (108, 28));
        auto in = cardArea().reduced (16, 14);
        auto tabs = in.removeFromTop (28);
        sendTab.setBounds (tabs.removeFromLeft (tabs.getWidth() / 2).withTrimmedRight (4));
        receiveTab.setBounds (tabs.withTrimmedLeft (4));
        in.removeFromTop (72);
        main.setBounds (in.removeFromTop (34));
        volume.setBounds (main.getBounds());
        auto bottom = area.removeFromBottom (30);
        const int w = (bottom.getWidth() - 16) / 3;
        mic.setBounds (bottom.removeFromLeft (w));
        bottom.removeFromLeft (8);
        talk.setBounds (bottom.removeFromLeft (w));
        bottom.removeFromLeft (8);
        studio.setBounds (bottom);
       #if JUCE_WEB_BROWSER
        if (page != nullptr)
            page->setBounds (getLocalBounds().withTrimmedTop (kHeight));
       #endif
    }

private:
    juce::Rectangle<int> cardArea() const    { return juce::Rectangle<int> (14, 66, kWidth - 28, 164).withWidth (getWidth() - 28); }
    void setMode (int to)
    {
        plugin.mode->beginChangeGesture();
        *plugin.mode = to;
        plugin.mode->endChangeGesture();
        timerCallback();
    }
    void launch()
    {
        const auto app = soul::findApp();
        problem = app.exists() && app.startAsProcess() ? juce::String() : juce::String (kMissing);
        opening = problem.isEmpty() ? juce::Time::getMillisecondCounter() : 0;
    }

    void showStudio (bool on)
    {
       #if JUCE_WEB_BROWSER
        page.reset();
        showing = false;
        auto* m = plugin.shared();
        if (on && m != nullptr && m->isAppAlive())
        {
            address = m->url.get();
            page = soul::PageView::create (address + "?view", "Plugin view");
            if (page == nullptr)
                problem = "Showing the studio in here needs Microsoft Edge WebView2. The Soul window works without it.";
            else
            {
                page->onGone = [safe = juce::Component::SafePointer<SoulEditor> (this)] { if (safe != nullptr) safe->showStudio (false); };
                addAndMakeVisible (*page);
                showing = true;
            }
        }
        setSize (showing ? 980 : kWidth, showing ? kHeight + 520 : kHeight);
        studio.setButtonText (showing ? "Hide the studio" : "Show the studio");
       #else
        juce::ignoreUnused (on);
        if (auto* m = plugin.shared())
            ++m->askShow;
       #endif
    }

    void timerCallback() override
    {
        auto* m = plugin.shared();
        auto* s = plugin.place();
        const bool here = m != nullptr && m->isAppAlive(), sends = plugin.mode->getIndex() == soul::sendMode;
        const auto room = here ? m->room.get() : juce::String();
        const bool sending = here && s != nullptr && s->sending != 0;
        if (here)
        {
            problem.clear();
            opening = 0;
        }
        const bool soon = opening != 0 && juce::Time::getMillisecondCounter() - opening < 15000;
        const int people = here ? juce::jmax (0, m->people.load()) : 0;

        juce::String nowWhere = ! here ? "The Soul app isn't open" : m->signedIn == 0 ? "Not signed in" : room.isEmpty() ? "Not in a studio" : room + (people > 1 ? ", " + juce::String (people) + " people" : ", only you");
        juce::String nowSays;
        if (problem.isNotEmpty())                 nowSays = problem;
        else if (m == nullptr)                    nowSays = "This computer won't let Soul's programs talk to each other.";
        else if (s == nullptr)                    nowSays = "All 32 places for Soul plugins are taken. Remove one you don't use.";
        else if (sends && sending)                nowSays = people > 1 ? "Everyone in the studio hears this track." : "Sending. Nobody else is here yet.";
        else if (sends)                           nowSays = room.isEmpty() ? "Go into a studio, then send this track's sound to everyone there." : "Nobody hears this track until you send it.";
        else                                      nowSays = room.isEmpty() ? "What people say and play in the studio comes in on this track." : "What the others say and play comes in here. Keep this track out of what you send, or they'll hear themselves.";

        main.setButtonText (! here ? (soon ? "Opening Soul..." : "Open Soul") : room.isEmpty() ? "Go to Soul" : sending ? "Stop sending" : "Send to everyone here");
        main.setEnabled (! soon && (! here || s != nullptr));
        main.setLit (sending || (here && ! room.isEmpty()) || ! here);
        main.setVisible (sends || room.isEmpty());
        volume.setVisible (! main.isVisible());
        sendTab.setLit (sends);
        receiveTab.setLit (! sends);
        const bool inside = here && room.isNotEmpty();
        mic.setEnabled (inside);
        mic.setLit (inside && m->mic != 0);
        mic.setButtonText (inside && m->mic != 0 ? "Microphone on" : "Microphone off");
        talk.setEnabled (inside && m->mic != 0);
        talk.setLit (inside && m->talking != 0);
        talk.setButtonText (inside && m->talking != 0 ? "People hear you" : "Hold to talk");
        studio.setEnabled (here);

       #if JUCE_WEB_BROWSER
        if (showing && (! here || m->url.get() != address))
            juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<SoulEditor> (this)] { if (safe != nullptr) safe->showStudio (false); });
       #endif

        level = juce::jmax (plugin.peak.exchange (0.0f), level * 0.82f);
        const bool nowActive = sending || (! sends && inside);
        if (nowWhere != where || nowSays != says || nowActive != active)
        {
            where = nowWhere;
            says = nowSays;
            active = nowActive;
            repaint();
        }
        repaint (cardArea().withTrimmedTop (86).withHeight (16));
    }

    SoulPlugin& plugin;
    soul::GlassButton sendTab { "Send this track" }, receiveTab { "Bring the studio in" }, main { "Open Soul" }, mic { "Microphone off" }, talk { "Hold to talk" }, open { "Soul window" }, studio { "Show the studio" };
    juce::Slider volume;
    juce::SliderParameterAttachment attachment { *plugin.volume, volume };
    juce::String where, says, problem, address;
    juce::uint32 opening = 0;
    float level = 0.0f;
    bool active = false, holding = false, showing = false;
   #if JUCE_WEB_BROWSER
    std::unique_ptr<soul::PageView> page;
   #endif
};

juce::AudioProcessorEditor* SoulPlugin::createEditor()    { return new SoulEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()    { return new SoulPlugin(); }
