#include "Testing.h"
#include <set>

using namespace root;

namespace
{

using Buffer = juce::AudioBuffer<float>;

/** Drums, a chord and a gliding voice, so every kind of effect has something to work on. */
Buffer testSong (double rate, double seconds)
{
    Buffer song (2, (int) (rate * seconds));
    dsp::Random random;
    double phase = 0.0;
    for (int n = 0; n < song.getNumSamples(); ++n)
    {
        const double t = n / rate, beat = std::fmod (t, 0.5);
        const double kick = std::sin (2.0 * dsp::kPi * (50.0 * beat - 12.0 * std::exp (-beat * 30.0))) * std::exp (-beat * 9.0) * 0.4;
        const double hat = random.bipolar() * std::exp (-std::fmod (t, 0.25) * 60.0) * 0.12;
        double chord = 0.0;
        for (const double hz : { 220.0, 277.18, 329.63 })
            chord += std::sin (2.0 * dsp::kPi * hz * t) * 0.05;
        phase += (300.0 + 60.0 * std::sin (t * 3.0)) / rate;
        const double voice = (phase - std::floor (phase) - 0.5) * 0.12;
        song.setSample (0, n, (float) (kick + hat + chord + voice));
        song.setSample (1, n, (float) (kick - hat * 0.5 + chord + voice));
    }
    return song;
}

struct Outcome { float peak = 0.0f; double level = 0.0; bool finite = true; };

/** Runs a processor directly, without the safety net a DeviceNode adds. */
Outcome run (DeviceProcessor& processor, const std::vector<float>& values, const std::vector<int>& stepValues, Buffer& audio, PlayContext context)
{
    Outcome outcome;
    std::array<int, DeviceProcessor::kSteps> steps {};
    std::copy (stepValues.begin(), stepValues.end(), steps.begin());
    const double perSample = context.bpm / 60.0 / context.rate;
    double sum = 0.0;
    for (int at = 0; at < audio.getNumSamples(); at += DeviceProcessor::kMaxBlock)
    {
        const int count = juce::jmin (DeviceProcessor::kMaxBlock, audio.getNumSamples() - at);
        processor.process (audio.getWritePointer (0, at), audio.getWritePointer (1, at), count, values.data(), steps.data(), context);
        if (context.playing)
            context.beat += count * perSample;
    }
    for (int ch = 0; ch < 2; ++ch)
        for (int n = 0; n < audio.getNumSamples(); ++n)
        {
            const float x = audio.getSample (ch, n);
            outcome.finite = outcome.finite && std::isfinite (x);
            outcome.peak = juce::jmax (outcome.peak, std::abs (x));
            sum += x * x;
        }
    outcome.level = 10.0 * std::log10 (sum / audio.getNumSamples() / 2.0 + 1.0e-12);
    return outcome;
}

std::vector<float> valuesOf (const DeviceInfo& info, std::initializer_list<std::pair<const char*, float>> changes = {})
{
    auto values = makeDeviceState (info).values;
    for (const auto& [id, value] : changes)
    {
        const int index = info.findParam (id);
        CHECK (index >= 0);
        if (index >= 0)
            values[(size_t) index] = value;
    }
    return values;
}

/** Strength of one frequency, 0 dB = a full-scale sine. */
double toneLevel (const Buffer& audio, double hz, double rate, int from)
{
    double re = 0.0, im = 0.0, weight = 0.0;
    const int count = audio.getNumSamples() - from;
    for (int n = 0; n < count; ++n)
    {
        const double window = 0.5 - 0.5 * std::cos (2.0 * dsp::kPi * n / count), angle = 2.0 * dsp::kPi * hz * n / rate;
        re += audio.getSample (0, from + n) * window * std::cos (angle);
        im += audio.getSample (0, from + n) * window * std::sin (angle);
        weight += window;
    }
    return 20.0 * std::log10 (2.0 * std::sqrt (re * re + im * im) / weight + 1.0e-9);
}

} // namespace

void testCatalogue()
{
    std::set<juce::String> ids, names;
    for (const auto& info : deviceCatalogue())
    {
        CHECK (ids.insert (info.id).second);
        if (! names.insert (info.module + info.name).second)
            std::cout << "    two are called " << info.name << "\n";
        CHECK (info.name.isNotEmpty() && info.section.isNotEmpty() && info.blurb.isNotEmpty());
        CHECK (! info.params.empty() && (int) info.params.size() <= DeviceNode::kMaxValues);
        CHECK (info.steps.empty() || info.steps.size() == (size_t) DeviceProcessor::kSteps);
        for (const auto& param : info.params)
            for (const float v : { 0.0f, 0.33f, 1.0f })
            {
                const auto text = param.text (v);
                const bool fits = text.isNotEmpty() && text.length() < 20;
                CHECK (fits);
                if (! fits)
                    std::cout << "    " << info.id << " " << param.label << " says \"" << text << "\"\n";
            }
        for (const auto& pad : info.pads)
            CHECK (info.findParam (pad.param) >= 0);
    }
    CHECK (names.size() == deviceCatalogue().size());
    CHECK (std::count_if (deviceCatalogue().begin(), deviceCatalogue().end(), [] (const auto& info) { return info.module == "kiln"; }) >= 1183);
    CHECK (std::count_if (deviceCatalogue().begin(), deviceCatalogue().end(), [] (const auto& info) { return info.module == "stomp"; }) >= 529);
}

void testEveryEffect()
{
    const bool report = juce::SystemStats::getEnvironmentVariable ("ROOT_REPORT", {}).isNotEmpty();
    const PlayContext playing { 48000.0, 120.0, 0.0, true }, stopped { 48000.0, 120.0, 0.0, false };
    const auto song = testSong (48000.0, 2.0);
    auto dry = song;
    double dryLevel = 0.0;
    for (int ch = 0; ch < 2; ++ch)
        dryLevel += std::pow (song.getRMSLevel (ch, 0, song.getNumSamples()), 2.0) / 2.0;
    dryLevel = 10.0 * std::log10 (dryLevel);

    eachDevice ([] (const DeviceInfo& info) { return info.kind == DeviceKind::effect && ! info.goesOutside; },   // with nothing connected, a hardware insert does nothing
                [&] (const DeviceInfo& info)
    {
        juce::Random random (7 + extraSeed());
        const auto complain = [&info] (const juce::String& problem) { std::cout << "    " << info.id << ": " << problem << "\n"; };

        // As it comes out of the box
        auto audio = song;
        auto processor = info.create (48000.0);
        const auto began = juce::Time::getMillisecondCounterHiRes();
        auto values = valuesOf (info);
        if (const int trigger = info.findParam ("trig"); trigger >= 0 && info.steps.empty())
            values[(size_t) trigger] = 1.0f;   // does nothing until it's held
        auto lead = song;
        run (*processor, valuesOf (info), info.steps, lead, playing);   // give it something to have heard
        const auto first = run (*processor, values, info.steps, audio, playing);
        const double cost = (juce::Time::getMillisecondCounterHiRes() - began) / 40.0;   // % of real time
        double difference = 0.0;
        for (int n = 0; n < song.getNumSamples(); ++n)
            difference += (std::pow (audio.getSample (0, n) - song.getSample (0, n), 2.0) + std::pow (audio.getSample (1, n) - song.getSample (1, n), 2.0)) / 2.0;
        difference = 10.0 * std::log10 (difference / song.getNumSamples() + 1.0e-12) - dryLevel;
        if (report)
            std::cout << "REPORT " << info.id << " " << juce::String (first.level - dryLevel, 1) << " " << juce::String (first.peak, 2) << " "
                      << juce::String (difference, 1) << " " << juce::String (cost, 2) << "\n";
        const bool sensible = first.finite && first.peak < 4.0f && first.level > dryLevel - 24.0 && first.level < dryLevel + 5.0;
        CHECK (sensible);
        if (! sensible)
            complain ("level " + juce::String (first.level - dryLevel, 1) + " dB, peak " + juce::String (first.peak, 2));
        const bool leavesAlone = info.id == "stomp.tuner" || info.id == "stomp.gate" || info.id == "kiln.ygatehold" || info.id == "kiln.laswhgate" || info.id == "kiln.fltapestop";   // unless muted, or it's quiet, or stopped
        CHECK (difference > -60.0 || leavesAlone);   // it does something
        if (difference <= -60.0 && ! leavesAlone)
            complain ("makes no difference");

        // Every knob at its extremes, and jumping about, at other sample rates too
        for (int pass = 0; pass < 6; ++pass)
        {
            for (auto& value : values)
                value = pass == 0 ? 0.0f : pass == 1 ? 1.0f : random.nextFloat();
            auto steps = info.steps;
            for (auto& step : steps)
                step = random.nextInt (info.stepNames.size() + 1);
            const double rate = pass % 3 == 0 ? 44100.0 : pass % 3 == 1 ? 96000.0 : 48000.0;
            auto wild = testSong (rate, 0.8);
            wild.applyGain (2.0f);
            auto other = info.create (rate);
            auto outcome = run (*other, values, steps, wild, { rate, pass == 4 ? 60.0 : 171.0, 3.7, true });
            for (auto& value : values)
                value = random.nextFloat();
            wild = testSong (rate, 0.4);
            const auto second = run (*other, values, steps, wild, { rate, 140.0, 0.0, true });
            const bool tame = outcome.finite && second.finite && outcome.peak < 40.0f && second.peak < 40.0f;
            CHECK (tame);
            if (! tame)
                complain ("pass " + juce::String (pass) + " peaks at " + juce::String (outcome.peak, 1) + " and " + juce::String (second.peak, 1));
        }

        // Silence in, stopped: it has to die away and stay quiet
        float left = 1.0f;
        for (int second = 0; second < 25 && left > 0.0001f; ++second)
        {
            Buffer quiet (2, 48000);
            quiet.clear();
            left = run (*processor, valuesOf (info), info.steps, quiet, stopped).peak;
        }
        CHECK (left <= 0.0001f);
        if (left > 0.0001f)
            complain ("still sounding after 25 s: " + juce::String (left, 5));
        processor->reset();
        Buffer quiet (2, 4800);
        quiet.clear();
        const float after = run (*processor, valuesOf (info), info.steps, quiet, stopped).peak;
        CHECK (after < 1.0e-6f);
        if (after >= 1.0e-6f)
            complain ("reset leaves " + juce::String (after, 7));
    });
}

void testEffectAccuracy()
{
    const double rate = 48000.0;
    const PlayContext playing { rate, 120.0, 0.0, true };
    const auto process = [&] (const char* id, std::initializer_list<std::pair<const char*, float>> changes, Buffer audio, std::vector<int> steps = {})
    {
        const auto* info = findDevice (id);
        CHECK (info != nullptr);
        if (info != nullptr)
            run (*info->create (rate), valuesOf (*info, changes), steps.empty() ? info->steps : steps, audio, playing);
        return audio;
    };

    // Echoes land on the beat: a dotted eighth at 120 BPM is 375 ms.
    {
        Buffer click (2, 48000);
        click.clear();
        click.setSample (0, 0, 1.0f);
        click.setSample (1, 0, 1.0f);
        const auto* info = findDevice ("kiln.dottedlyric");
        CHECK (info != nullptr && info->params[0].text (info->params[0].initial) == "1/8 D");
        const auto echo = process ("kiln.dottedlyric", { { "mix", 1.0f } }, click);
        int loudest = 0;
        for (int n = 100; n < 30000; ++n)
            if (std::abs (echo.getSample (0, n)) > std::abs (echo.getSample (0, loudest)))
                loudest = n;
        CHECK (near (loudest, 18000, 20));
    }

    // Pitch: an octave up doubles the frequency, cleanly, and tuning lands on the note.
    {
        const auto up = process ("kiln.octaveair", { { "mix", 1.0f }, { "semi", 1.0f } }, sine (440.0, rate, 1.5, 0.4f, 2));
        CHECK (toneLevel (up, 880.0, rate, 24000) > toneLevel (up, 440.0, rate, 24000) + 35.0);
        const auto* tuner = findDevice ("kiln.softtunemajor");
        CHECK (tuner != nullptr);
        const float a = 9.0f / 11.0f;   // A major
        const auto tuned = process ("kiln.softtunemajor", { { "mix", 1.0f }, { "root", a }, { "amt", 1.0f } }, sine (450.0, rate, 3.0, 0.4f, 2));
        CHECK (toneLevel (tuned, 440.0, rate, 96000) > -13.0);
        CHECK (toneLevel (tuned, 440.0, rate, 96000) > toneLevel (tuned, 450.0, rate, 96000) + 30.0);
    }

    // The pitch tracker is right to within 3 cents across a singer's range, at any sample rate.
    for (const double sampleRate : { 44100.0, 48000.0, 96000.0 })
        for (const double hz : { 82.4, 130.8, 220.0, 440.0, 880.0 })
        {
            dsp::PitchTracker tracker;
            tracker.prepare (sampleRate);
            double phase = 0.0;
            for (int n = 0; n < (int) (sampleRate * 0.2); ++n)
            {
                phase += hz / sampleRate;
                phase -= std::floor (phase);
                tracker.push ((float) (0.3 * (phase - 0.5) + 0.2 * std::sin (phase * 2.0 * dsp::kPi)));
            }
            const double cents = tracker.getFrequency() > 0.0f ? 1200.0 * std::log2 (tracker.getFrequency() / hz) : 9999.0;
            CHECK (std::abs (cents) < 3.0);
            if (std::abs (cents) >= 3.0)
                std::cout << "    " << hz << " Hz at " << sampleRate << ": off by " << cents << " cents\n";
        }

    // Distortion doesn't alias: 9 kHz driven hard folds a harmonic back to 3 kHz (45 - 48) unless it's handled.
    {
        const auto driven = process ("kiln.tubelead", {}, sine (9000.0, rate, 1.0, 0.5f, 2));
        CHECK (toneLevel (driven, 3000.0, rate, 4800) < toneLevel (driven, 9000.0, rate, 4800) - 45.0);
    }

    // Low end goes mono, and polarity flips exactly.
    {
        auto wide = sine (40.0, rate, 1.0, 0.5f, 2);
        wide.applyGain (1, 0, wide.getNumSamples(), -1.0f);
        const auto narrowed = process ("kiln.submonoclub", {}, wide);
        CHECK (narrowed.getMagnitude (24000, 24000) < 0.15f);
        const auto tone = sine (100.0, rate, 0.5, 0.5f, 2);
        const auto flipped = process ("kiln.polarityflip", { { "on", 1.0f } }, tone);
        CHECK (near (flipped.getSample (0, 12120), -tone.getSample (0, 12120), 0.001));
    }

    // A gate follows its steps: on for the first 16th, off for the second.
    {
        std::vector<int> steps (16, 0);
        for (size_t i = 0; i < 16; i += 2)
            steps[i] = 1;
        const auto gated = process ("kiln.trancegatepro", {}, sine (440.0, rate, 0.5, 0.5f, 2), steps);
        CHECK (gated.getMagnitude (1000, 4500) > 3.0f * gated.getMagnitude (7000, 4500));
    }

    // Mix at zero leaves the sound alone.
    eachDevice ([] (const DeviceInfo& info) { return info.module == "kiln" && info.kind == DeviceKind::effect && info.findParam ("mix") >= 0; }, [&] (const DeviceInfo& info)
        {
            const auto song = testSong (rate, 0.2);
            const auto through = process (info.id.toRawUTF8(), { { "mix", 0.0f } }, song);
            float worst = 0.0f;
            for (int n = 0; n < song.getNumSamples(); ++n)
                worst = juce::jmax (worst, std::abs (through.getSample (0, n) - song.getSample (0, n)));
            CHECK (worst < 1.0e-5f || info.id == "kiln.crisptopexciter");
            if (worst >= 1.0e-5f)
                std::cout << "    " << info.id << " at zero mix changes the sound by " << worst << "\n";
        });
}

/** What every machine has besides its own knobs: how hard it's pushed, how much of it is heard, and how wide it is. */
static void testCommonControls()
{
    const double rate = 48000.0;
    const auto run = [&] (const juce::String& type, const std::function<void (DeviceState&)>& change, float right)
    {
        auto state = makeDeviceState (*findDevice (type));
        change (state);
        DeviceNode node (*findDevice (type), rate);
        node.apply (state);
        juce::AudioBuffer<float> sound (2, 24000);
        for (int n = 0; n < sound.getNumSamples(); ++n)
        {
            sound.setSample (0, n, 0.25f * std::sin ((float) n * 0.05f));
            sound.setSample (1, n, right * sound.getSample (0, n));
        }
        NoteBuffer notes;
        for (int at = 0; at < sound.getNumSamples(); at += 480)
            node.process (sound.getWritePointer (0, at), sound.getWritePointer (1, at), 480, PlayContext(), notes);
        return std::pair (std::move (sound), node.latency());
    };
    // With none of the effect in the blend, what went in comes out, as late as the effect is.
    std::atomic<int> lateOnes = 0;
    eachDevice ([] (const DeviceInfo& info) { return info.kind == DeviceKind::effect; }, [&] (const DeviceInfo& info)
        {
            const auto [sound, late] = run (info.id, [] (DeviceState& d) { d.blend = 0.0f; }, 0.5f);
            float worst = 0.0f;
            for (int n = 12000; n < 24000; ++n)
                worst = juce::jmax (worst, std::abs (sound.getSample (0, n) - 0.25f * std::sin ((float) (n - late) * 0.05f)));
            CHECK (worst < 1.0e-4f);
            if (worst >= 1.0e-4f)
                std::cout << "    " << info.id + " with none of it in the blend is off by " + juce::String (worst, 5) + ", late " + juce::String (late) + "\n";
            lateOnes += late > 0;
        });
    CHECK (lateOnes > 0);
    // The ducker with nothing to do lets the sound by, so the rest can be seen on its own.
    const auto quiet = [] (DeviceState& d) { d.values[0] = 1.0f; };
    const auto mono = run ("root.ducker", [&] (DeviceState& d) { quiet (d); d.width = 0.0f; }, 0.0f).first;
    CHECK (near (mono.getSample (0, 20000), mono.getSample (1, 20000), 1.0e-6) && std::abs (mono.getMagnitude (0, 12000, 12000) - 0.125f) < 0.001f);
    const auto pushed = run ("root.ducker", [&] (DeviceState& d) { quiet (d); d.inDb = 6.0f; }, 1.0f).first;
    CHECK (std::abs (pushed.getMagnitude (0, 12000, 12000) - 0.4988f) < 0.002f);
}

void testRacks (const juce::File& folder)
{
    testCommonControls();
    const double rate = 48000.0;
    const auto source = folder.getChildFile ("song.wav");
    writeWav (source, testSong (rate, 1.0), rate);
    Engine engine;
    engine.prepare (rate, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Racks").wasOk());
    const int trackId = session.getProject().tracks[0].id;
    session.importFiles ({ source }, trackId, 0.01);   // just after the start, clear of the fade that hides clicks
    for (int i = 0; i < 500 && session.isLoading(); ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil (10);

    int echo = 0;
    session.edit ([&] (Project& p)
    {
        CHECK (p.addDevice (trackId, "kiln.nothing") == 0);
        p.addDevice (trackId, "kiln.tubelead");
        echo = p.addDevice (trackId, "kiln.quarterthrow");
        p.addDevice (trackId, "kiln.trancegatepro", 0);
        p.addDevice (Project::kMaster, "kiln.hallcavern");
    });
    const auto& chain = session.getProject().tracks[0].devices;
    CHECK (chain.size() == 3 && chain[0].type == "kiln.trancegatepro" && chain[2].id == echo);

    // What you export is what you heard, devices and all.
    const auto exportSong = [&] (const char* name, bool tail)
    {
        const auto file = folder.getChildFile (name);
        const auto result = exportMix (buildMix (session.getProject(), session.getPool(), rate), rate,
                                       { file, 0.0, session.getProject().getLength(), 24, tail }, [] (double) { return true; });
        CHECK (result.result.wasOk());
        juce::String error;
        return session.getPool().loadFile (file, rate, error);
    };
    const auto mix = exportSong ("racks.wav", false);
    CHECK (mix != nullptr && mix->buffer.getNumSamples() == 48480);
    engine.play();
    FakeDevice device (engine, 512);
    const auto live = device.run (90);
    float worst = 0.0f;
    for (int n = 200; mix != nullptr && n < live.getNumSamples(); ++n)
        worst = juce::jmax (worst, std::abs (live.getSample (0, n) - mix->buffer.getSample (0, n)));
    CHECK (worst < 0.002f);

    // The echoes and the hall ring on after the song, down to silence.
    const auto rung = exportSong ("racks tail.wav", true);
    CHECK (rung != nullptr && rung->buffer.getNumSamples() > 72000 && rung->buffer.getNumSamples() < 48000 * 13);
    if (rung != nullptr)
        CHECK (rung->buffer.getMagnitude (0, 60000, 4800) > 0.001f && rung->buffer.getMagnitude (rung->buffer.getNumSamples() - 4800, 4800) < 0.0002f);

    // Bypass fades to the untouched sound and back.
    engine.stop();
    device.run (900);
    session.edit ([] (Project& p) { for (auto& state : p.tracks[0].devices) state.bypass = true; p.masterDevices[0].bypass = true; });
    device.run (4);
    engine.seek (0);
    engine.play();
    const auto clean = device.run (40);
    const auto original = session.getAudio (session.getProject().tracks[0].clips[0].file);
    CHECK (original != nullptr && near (clean.getSample (0, 5480), original->buffer.getSample (0, 5000), 1.0e-5));

    // Knobs, steps, order and trim survive a save. Undo brings a removed device back.
    session.edit ([&] (Project& p)
    {
        auto* state = p.findDeviceState (echo);
        state->values[0] = 0.8125f;
        state->trimDb = -3.5f;
        state->inDb = 2.5f;
        state->blend = 0.75f;
        state->width = 1.5f;
        p.tracks[0].devices[0].steps[3] = 1 - p.tracks[0].devices[0].steps[3];
    });
    const auto before = session.getProject();
    CHECK (session.save().wasOk() && session.openProject (session.getProjectFile()).wasOk());
    const auto& after = session.getProject();
    CHECK (after.tracks[0].devices.size() == 3 && after.masterDevices.size() == 1 && after.masterDevices[0].bypass);
    for (size_t i = 0; i < 3 && i < after.tracks[0].devices.size(); ++i)
    {
        const auto &a = before.tracks[0].devices[i], &b = after.tracks[0].devices[i];
        CHECK (a.type == b.type && a.steps == b.steps && a.bypass == b.bypass && near (a.trimDb, b.trimDb, 1.0e-6) && near (a.inDb, b.inDb, 1.0e-6) && near (a.blend, b.blend, 1.0e-6) && near (a.width, b.width, 1.0e-6) && a.values.size() == b.values.size());
        for (size_t v = 0; v < a.values.size() && v < b.values.size(); ++v)
            CHECK (near (a.values[v], b.values[v], 1.0e-6));
    }
    session.edit ([] (Project& p) { p.tracks[0].devices.clear(); });
    CHECK (session.undo() && session.getProject().tracks[0].devices.size() == 3);

    // A project naming a device this version doesn't have still opens.
    Project odd;
    CHECK (Project::fromJson (R"({"format":"root-project","version":1,"tracks":[{"devices":[{"type":"kiln.future"},{"type":"kiln.tubelead","values":{"drive":"x"},"steps":[9]}]}]})", {}, odd).wasOk());
    CHECK (odd.tracks[0].devices.size() == 1);
}
