#include "Testing.h"
#include <map>

using namespace root;

namespace
{

using Buffer = juce::AudioBuffer<float>;
constexpr double kRate = 48000.0;

struct Timed { double seconds; int pitch; float velocity; };

/** Plays notes through a device the way the mixer does, 480 samples at a time. */
Buffer perform (DeviceNode& node, const std::vector<Timed>& events, double seconds, double rate, bool playing = false, bool hasNotes = false)
{
    Buffer audio (2, (int) (seconds * rate));
    audio.clear();
    PlayContext context { rate, 120.0, 0.0, playing, hasNotes };
    for (int at = 0; at < audio.getNumSamples(); at += 480)
    {
        const int count = juce::jmin (480, audio.getNumSamples() - at);
        NoteBuffer notes;
        for (const auto& event : events)
            if (const int time = (int) (event.seconds * rate); time >= at && time < at + count)
                notes.add ({ time - at, event.pitch, event.velocity });
        context.beat = at / rate * 2.0;
        node.process (audio.getWritePointer (0, at), audio.getWritePointer (1, at), count, context, notes);
    }
    return audio;
}

bool isFinite (const Buffer& audio)
{
    for (int ch = 0; ch < audio.getNumChannels(); ++ch)
        for (int n = 0; n < audio.getNumSamples(); ++n)
            if (! std::isfinite (audio.getSample (ch, n)))
                return false;
    return true;
}

/** RMS of the loudest 200 ms, in dB. */
double loudness (const Buffer& audio, double rate)
{
    const int window = (int) (rate * 0.2);
    float loudest = 0.0f;
    for (int at = 0; at + window <= audio.getNumSamples(); at += window / 4)
        loudest = juce::jmax (loudest, std::sqrt (0.5f * (juce::square (audio.getRMSLevel (0, at, window)) + juce::square (audio.getRMSLevel (1, at, window)))));
    return juce::Decibels::gainToDecibels ((double) loudest, -120.0);
}

/** How strongly the sound repeats at this frequency's period, from -1 to 1. */
double periodicity (const Buffer& audio, double hz, double rate, int from, int count)
{
    const double lag = rate / hz;
    double both = 0.0, first = 0.0, second = 0.0;
    for (int n = from; n < from + count; ++n)
    {
        const double at = n + lag, f = at - std::floor (at);
        const double a = audio.getSample (0, n), b = audio.getSample (0, (int) at) * (1.0 - f) + audio.getSample (0, (int) at + 1) * f;
        both += a * b;
        first += a * a;
        second += b * b;
    }
    return both / std::sqrt (first * second + 1.0e-12);
}

} // namespace

void testInstruments()
{
    const bool report = juce::SystemStats::getEnvironmentVariable ("ROOT_REPORT", {}).isNotEmpty();
    const int tested = eachDevice ([] (const DeviceInfo& info) { return info.kind == DeviceKind::instrument; }, [&] (const DeviceInfo& info)
    {
        juce::Random random (11 + extraSeed());
        const auto expect = [&info] (bool condition, const juce::String& problem)
        {
            CHECK (condition);
            if (! condition)
                std::cout << "    " << info.id << ": " << problem << "\n";
        };
        const int c = 12 * (info.octave + 1);
        DeviceNode node (info, kRate);
        node.apply (makeDeviceState (info));

        // One note at a time, then a chord
        const auto single = perform (node, { { 0.0, c, 0.8f }, { 3.0, c, 0.0f } }, 3.2, kRate, false, true);
        const auto began = juce::Time::getMillisecondCounterHiRes();
        const auto chord = perform (node, { { 0.0, c, 0.8f }, { 0.0, c + 3, 0.8f }, { 0.0, c + 7, 0.8f }, { 0.0, c + 10, 0.8f } }, 1.0, kRate, false, true);
        const double cost = (juce::Time::getMillisecondCounterHiRes() - began) / 10.0;
        const double level = loudness (single, kRate);
        const float peak = juce::jmax (single.getMagnitude (0, single.getNumSamples()), chord.getMagnitude (0, chord.getNumSamples()));
        if (report)
            std::cout << "REPORT " << info.id << " " << juce::String (level, 1) << " " << juce::String (loudness (chord, kRate), 1) << " peak "
                      << juce::String (peak, 2) << " cpu " << juce::String (cost, 2) << " tuned "
                      << juce::String (periodicity (single, 440.0 * std::pow (2.0, (c - 69) / 12.0), kRate, 14400, 4800), 2) << "\n";
        expect (isFinite (single) && isFinite (chord) && peak < 2.0f, "peaks at " + juce::String (peak, 2));
        const bool more = info.origin.isNotEmpty();   // clicks and struck bars are short, and some of the originals don't listen to velocity or strike at random
        expect (level > (more ? -32.0 : -22.0) && level < (more ? -12.0 : -13.0), "a note is " + juce::String (level, 1) + " dB");
       #if ! defined (__SANITIZE_ADDRESS__) && ! defined (__SANITIZE_THREAD__)
        expect (cost < 25.0, "uses " + juce::String (cost, 1) + "% of a core");
       #else
        juce::ignoreUnused (cost);
       #endif

        // Harder is louder, and letting go of everything ends in silence.
        const auto after = [&] (std::vector<Timed> events, double seconds) { return perform (node, events, seconds, kRate, false, true); };
        after ({ { 0.0, -1, 0.0f } }, 30.0);
        const auto rest = after ({}, 0.2);
        expect (rest.getMagnitude (0, rest.getNumSamples()) < 1.0e-4f, "still sounding after 30 s: " + juce::String (rest.getMagnitude (0, rest.getNumSamples()), 6));
        const double soft = loudness (after ({ { 0.0, c, 0.25f }, { 0.4, c, 0.0f } }, 8.0), kRate);
        const double hard = loudness (after ({ { 0.0, c, 1.0f }, { 0.4, c, 0.0f } }, 1.0), kRate);
        expect (hard > soft + (more ? -10.0 : 2.0), "velocity: " + juce::String (soft, 1) + " to " + juce::String (hard, 1));

        // Any knobs, any notes, any rate
        for (int pass = 0; pass < 6; ++pass)
        {
            const double rate = pass % 3 == 0 ? 44100.0 : pass % 3 == 1 ? 96000.0 : 48000.0;
            DeviceNode wild (info, rate);
            auto state = makeDeviceState (info);
            for (auto& value : state.values)
                value = pass == 0 ? 0.0f : pass == 1 ? 1.0f : random.nextFloat();
            for (auto& step : state.steps)
                step = random.nextInt (info.stepNames.size() + 1);
            wild.apply (state);
            std::vector<Timed> events;
            for (int i = 0; i < 60; ++i)
                events.push_back ({ random.nextDouble(), random.nextInt (128), random.nextInt (3) == 0 ? 0.0f : random.nextFloat() });
            const auto audio = perform (wild, events, 1.0, rate, pass > 2);
            const float most = audio.getMagnitude (0, audio.getNumSamples());
            expect (isFinite (audio) && most < 6.0f, "pass " + juce::String (pass) + " peaks at " + juce::String (most, 1));
        }

        // A step row plays by itself with the song, but leaves the playing to notes if there are any.
        if (! info.steps.empty())
        {
            DeviceNode byItself (info, kRate), withNotes (info, kRate);
            byItself.apply (makeDeviceState (info));
            withNotes.apply (makeDeviceState (info));
            expect (loudness (perform (byItself, {}, 1.0, kRate, true), kRate) > -40.0, "its steps are silent");
            expect (loudness (perform (withNotes, {}, 1.0, kRate, true, true), kRate) < -80.0, "its steps play over notes");
        }
    });
    CHECK (tested < 0 || tested >= 334);

    // Tuning: what a key plays repeats at that key's pitch and not a fifth of a semitone away.
    for (const char* id : { "kiln.westfold", "kiln.driftsynth", "kiln.vinylsoulkeys", "kiln.spinzforge", "kiln.organhousebass" })
    {
        const auto* info = findDevice (id);
        CHECK (info != nullptr);
        if (info == nullptr)
            continue;
        DeviceNode node (*info, kRate);
        auto state = makeDeviceState (*info);
        for (const char* still : { "detune", "envfm", "index", "spring" })
            if (const int at = info->findParam (still); at >= 0)
                state.values[(size_t) at] = 0.0f;
        node.apply (state);
        const int pitch = 12 * (info->octave + 1);
        const auto audio = perform (node, { { 0.0, pitch, 0.8f } }, 1.0, kRate);
        const double hz = 440.0 * std::pow (2.0, (pitch - 69) / 12.0), right = periodicity (audio, hz, kRate, 14400, 9600);
        CHECK (right > 0.9);
        if (right <= 0.9)
            std::cout << "    " << id << " repeats only " << right << " at its pitch\n";
    }
}

void testNoteMachines()
{
    juce::Random random (5);
    int tested = 0;
    for (const auto& info : deviceCatalogue())
    {
        if (info.kind != DeviceKind::notes)
            continue;
        ++tested;
        std::vector<juce::String> runs;
        for (int pass = 0; pass < 12; ++pass)
        {
            // Hold a chord for two bars, with other notes coming and going, then let go of everything.
            DeviceNode node (info, kRate);
            auto state = makeDeviceState (info);
            if (pass > 1)
                for (auto& value : state.values)
                    value = random.nextFloat();
            node.apply (state);
            std::vector<Timed> in { { 0.0, 60, 0.8f }, { 0.0, 64, 0.8f }, { 0.01, 67, 0.7f }, { 4.0, 60, 0.0f }, { 4.0, 64, 0.0f }, { 4.0, 67, 0.0f } };
            if (pass > 1)
                for (int i = 0; i < 20; ++i)
                {
                    const double at = random.nextDouble() * 3.5;
                    const int pitch = 70 + random.nextInt (12);
                    in.push_back ({ at, pitch, 0.5f });
                    in.push_back ({ at + random.nextDouble() * 0.4, pitch, 0.0f });
                }
            std::map<int, int> sounding;
            int started = 0;
            bool ordered = true;
            juce::String heard;
            for (int at = 0; at < (int) (8.0 * kRate); at += 480)
            {
                NoteBuffer notes;
                for (const auto& event : in)
                    if (const int time = (int) (event.seconds * kRate); time >= at && time < at + 480)
                        notes.add ({ time - at, event.pitch, event.velocity });
                float silence[2][480] {};
                node.process (silence[0], silence[1], 480, { kRate, 120.0, at / kRate * 2.0, pass % 2 == 0, true }, notes);
                for (int i = 0; i < notes.count; ++i)
                {
                    const auto& event = notes.events[(size_t) i];
                    ordered = ordered && event.offset >= 0 && event.offset < 480 && (i == 0 || notes.events[(size_t) i - 1].offset <= event.offset);
                    if (event.velocity > 0.0f)
                    {
                        ++started;
                        sounding[event.pitch] = 1;
                    }
                    else if (event.pitch < 0)
                        sounding.clear();
                    else
                        sounding.erase (event.pitch);
                    heard << (at + event.offset) << ":" << event.pitch << ":" << juce::roundToInt (event.velocity * 100.0f) << " ";
                }
            }
            CHECK (ordered);
            CHECK (started >= 3);
            CHECK (sounding.empty());   // no note is ever left hanging
            if (! ordered || started < 3 || ! sounding.empty())
                std::cout << "    " << info.id << " pass " << pass << ": " << started << " notes, " << sounding.size() << " left hanging\n";
            if (pass < 2)
                runs.push_back (heard);
        }
    }
    CHECK (tested == 11);
}

void testNotes (const juce::File& folder)
{
    // The model: notes keep their place in the bar when the tempo changes, and survive a save.
    Project p;
    const int id = p.addTrack().id;
    const int clipId = p.addNoteClip (id, 2.0, 2.0);
    p.findClip (clipId)->notes = { { 0.0, 1.0, 60, 0.8f }, { 1.5, 0.5, 64, 0.5f }, { 3.0, 4.0, 67, 1.0f } };
    p.setTempo (60.0);
    CHECK (near (p.findClip (clipId)->start, 4.0, 1.0e-9) && near (p.findClip (clipId)->length, 4.0, 1.0e-9));
    Project loaded;
    CHECK (Project::fromJson (p.toJson (folder), folder, loaded).wasOk());
    CHECK (loaded.tracks[0].clips.size() == 1 && loaded.tracks[0].clips[0].isNotes && loaded.tracks[0].clips[0].notes.size() == 3);
    if (loaded.tracks[0].clips.size() == 1 && loaded.tracks[0].clips[0].notes.size() == 3)
        CHECK (loaded.tracks[0].clips[0].notes[1].pitch == 64 && near (loaded.tracks[0].clips[0].notes[1].start, 1.5, 1.0e-9));

    CHECK (p.addDevice (Project::kMaster, "kiln.westfold") == 0 && p.addDevice (Project::kMaster, "kiln.tubelead") != 0);

    // Playing: a clip with a synth, live and exported, sounds the same and starts on the sample.
    Engine engine;
    engine.prepare (kRate, 0, 480);
    Session session (engine);
    CHECK (session.createProject (folder, "Notes").wasOk());
    const int track = session.getProject().tracks[0].id;
    int synth = 0, clip = 0;
    session.edit ([&] (Project& project)
    {
        project.addDevice (track, "kiln.tubelead");
        synth = project.addDevice (track, "kiln.westfold");
        project.addDevice (track, "kiln.chordarphouse");
        clip = project.addNoteClip (track, 0.5, 2.0);
        project.findClip (clip)->notes = { { 0.0, 1.0, 48, 0.8f }, { 1.0, 1.0, 55, 0.8f }, { 1.0, 1.0, 60, 0.6f }, { 3.5, 2.0, 50, 1.0f }, { 5.0, 1.0, 40, 1.0f } };
    });
    const auto& chain = session.getProject().tracks[0].devices;
    CHECK (chain.size() == 3 && chain[0].type == "kiln.chordarphouse" && chain[1].id == synth);   // sorted into an order that works
    CHECK (session.getProject().tracks[0].hasInstrument());

    const auto exportTo = [&] (const char* name)
    {
        const auto file = folder.getChildFile (name);
        CHECK (exportMix (buildMix (session.getProject(), session.getPool(), kRate), kRate, { file, 0.0, 3.0, 24, false }, [] (double) { return true; }).result.wasOk());
        juce::String error;
        return session.getPool().loadFile (file, kRate, error);
    };
    const auto mix = exportTo ("notes.wav");
    engine.play();
    FakeDevice device (engine, 512);
    const auto live = device.run (280);
    float worst = 0.0f;
    for (int n = 0; mix != nullptr && n < live.getNumSamples(); ++n)
        worst = juce::jmax (worst, std::abs (live.getSample (0, n) - mix->buffer.getSample (0, n)));
    CHECK (mix != nullptr && worst < 0.002f);
    if (worst >= 0.002f)
        std::cout << "    live and exported differ by " << worst << "\n";
    CHECK (live.getMagnitude (0, 23900) < 1.0e-4f && live.getMagnitude (24000, 4800) > 0.02f);

    // Stopping in the middle of a note lets go of it.
    engine.stop();
    device.run (800);
    CHECK (device.run (20).getMagnitude (0, 10240) < 1.0e-4f);

    // The keyboard plays the chosen track, and only while a key is down.
    session.edit ([&] (Project& project) { project.tracks[0].devices.erase (project.tracks[0].devices.begin()); });
    session.setKeysTrack (track);
    engine.playKey (60, 0.9f);
    CHECK (device.run (20).getMagnitude (0, 10240) > 0.02f);
    session.setKeysTrack (0);   // choosing another track lets go
    device.run (800);
    CHECK (device.run (20).getMagnitude (0, 10240) < 1.0e-4f);
    engine.playKey (60, 0.0f);

    // Recording: an armed track with an instrument takes down notes where they were heard, and needs no audio input.
    session.edit ([&] (Project& project) { project.tracks[0].clips.clear(); project.tracks[0].armed = true; });
    engine.seek (48000);
    CHECK (session.startRecording (0).wasOk());
    device.run (10);
    engine.playKey (62, 0.7f);
    device.run (47);
    engine.playKey (62, 0.0f);
    engine.playKey (65, 0.5f);
    device.run (40);
    session.stopTransport();   // with the second key still down
    for (int i = 0; i < 200 && session.isRecording(); ++i)
    {
        device.run (1);
        session.pump();
    }
    const auto& clips = session.getProject().tracks[0].clips;
    CHECK (clips.size() == 1 && clips[0].isNotes && clips[0].notes.size() == 2);
    if (clips.size() == 1 && clips[0].notes.size() == 2)
    {
        const auto &first = clips[0].notes[0], &second = clips[0].notes[1];
        CHECK (near (clips[0].start, 1.0, 1.0e-6));
        CHECK (first.pitch == 62 && near (first.start, (5120.0 - 480.0) / 24000.0, 1.0e-6) && near (first.length, 47.0 * 512.0 / 24000.0, 1.0e-6));
        CHECK (second.pitch == 65 && near (second.start, first.start + first.length, 1.0e-6) && near (second.velocity, 0.5, 1.0e-6));
    }
    CHECK (session.undo() && session.getProject().tracks[0].clips.empty());

    // Sustain pedal
    engine.playKey (65, 0.0f);
    session.setKeysTrack (track);
    device.run (800);
    engine.handleIncomingMidiMessage (nullptr, juce::MidiMessage::controllerEvent (1, 64, 127));
    engine.handleIncomingMidiMessage (nullptr, juce::MidiMessage::noteOn (1, 60, 0.8f));
    engine.handleIncomingMidiMessage (nullptr, juce::MidiMessage::noteOff (1, 60));
    session.edit ([&] (Project& project) { auto* state = project.findDeviceState (synth); state->values[15] = 1.0f; });   // keeps going while held
    device.run (200);
    CHECK (device.run (100).getMagnitude (0, 51200) > 0.01f);
    engine.handleIncomingMidiMessage (nullptr, juce::MidiMessage::controllerEvent (1, 64, 0));
    device.run (800);
    CHECK (device.run (20).getMagnitude (0, 10240) < 1.0e-4f);
}
