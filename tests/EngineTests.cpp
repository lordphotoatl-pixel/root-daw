#include "Testing.h"
#include "devices/RemotePlugin.h"
#include "devices/Plugins.h"

using namespace root;

static void waitForLoading (Session& session)
{
    for (int i = 0; i < 500; ++i)
    {
        juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
        if (! session.isLoading())
            return;
    }
    CHECK (! "loading timed out");
}

//==============================================================================
static void testResampler()
{
    for (const auto& [from, to] : { std::pair (44100.0, 48000.0), std::pair (96000.0, 44100.0) })
    {
        const auto result = resample (sine (1000.0, from, 1.0), from, to);
        CHECK (near (result.getNumSamples(), to, 2));
        const auto ideal = sine (1000.0, to, 1.0);
        float worst = 0.0f;
        for (int n = 500; n < result.getNumSamples() - 500; ++n)
            worst = juce::jmax (worst, std::abs (result.getSample (0, n) - ideal.getSample (0, n)));
        CHECK (worst < 0.001f);
    }
    // 30 kHz can't exist at 44.1 kHz. It must vanish, not fold back into the audible range.
    const auto aliased = resample (sine (30000.0, 96000.0, 0.5), 96000.0, 44100.0);
    CHECK (aliased.getMagnitude (500, aliased.getNumSamples() - 1000) < 0.001f);
}

static void testProjectEditing()
{
    Project p;
    auto& track = p.addTrack();
    const juce::File file = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("x.wav");
    p.placeClip (track, { 0, "a", file, 0.0, 0.0, 10.0, 0.0f, false, {} });
    p.placeClip (track, { 0, "b", file, 4.0, 0.0, 2.0, 0.0f, false, {} });
    CHECK (track.clips.size() == 3);
    CHECK (near (track.clips[0].end(), 4.0, 1e-9));
    CHECK (near (track.clips[2].start, 6.0, 1e-9) && near (track.clips[2].offset, 6.0, 1e-9) && near (track.clips[2].end(), 10.0, 1e-9));
    CHECK (track.clips[0].id != track.clips[2].id);

    const int right = p.splitClip (track.clips[1].id, 5.0);
    CHECK (right != 0 && track.clips.size() == 4);
    CHECK (near (p.findClip (right)->offset, 1.0, 1e-9));
    CHECK (p.splitClip (right, 99.0) == 0);
    CHECK (p.removeClip (right) && track.clips.size() == 3);

    p.name = "Song \"one\"";
    p.bpm = 93.5;
    track.gainDb = -4.5f;
    track.armed = true;
    Project back;
    CHECK (Project::fromJson (p.toJson (file.getParentDirectory()), file.getParentDirectory(), back).wasOk());
    CHECK (back.name == p.name && near (back.bpm, 93.5, 1e-9) && back.tracks.size() == 1 && back.tracks[0].clips.size() == 3);
    CHECK (near (back.tracks[0].gainDb, -4.5, 1e-6) && back.tracks[0].clips[0].file == file);
    CHECK (! back.tracks[0].armed);
    CHECK (Project::fromJson ("{ not json", {}, back).failed());
    CHECK (Project::fromJson ("{\"format\":\"root-project\",\"version\":1,\"bpm\":\"fast\",\"tracks\":[{\"clips\":[{\"start\":-5}]}]}", {}, back).wasOk());
    CHECK (near (back.bpm, 120.0, 1e-9) && back.tracks[0].clips.empty());
}

static void testPlaybackAndExport (const juce::File& folder)
{
    const double rate = 48000.0;
    const auto source = folder.getChildFile ("tone.wav");
    const auto tone = sine (440.0, rate, 1.0);
    writeWav (source, tone, rate);

    Engine engine;
    engine.prepare (rate, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Playback").wasOk());
    CHECK (session.createProject (folder, "Playback").failed());
    const int trackId = session.getProject().tracks[0].id;
    session.importFiles ({ source }, trackId, 0.5);
    waitForLoading (session);
    CHECK (session.getProject().tracks[0].clips.size() == 1);
    CHECK (session.getAudioFolder().getChildFile ("tone.wav").existsAsFile());

    FakeDevice device (engine, 480);
    CHECK (device.run (3).getMagnitude (0, 1440) < 1.0e-9f);   // silent until Play

    engine.play();
    auto out = device.run (200);
    CHECK (out.getMagnitude (0, 24000) < 1.0e-9f);
    float worst = 0.0f;
    for (int n = 0; n < 48000; ++n)
        worst = juce::jmax (worst, std::abs (out.getSample (0, 24000 + n) - tone.getSample (0, n)));
    CHECK (worst < 0.0001f);                                 // sample-accurate, unity gain
    CHECK (engine.getPlayhead() == 96000);

    // Loop: position wraps to the exact sample.
    session.adjust ([] (Project& p) { p.loopOn = true; p.loopStart = 0.5; p.loopEnd = 0.51; });
    session.stopTransport();
    device.run (2);
    engine.seek (24000);
    engine.play();
    out = device.run (4);
    CHECK (engine.getPlayhead() == 24000);
    CHECK (near (out.getSample (0, 480 + 50), tone.getSample (0, 50), 0.0001));
    session.adjust ([] (Project& p) { p.loopOn = false; });

    // Mute and solo fade to silence.
    session.setSwitch (trackId, [] (Track& t) { t.mute = true; });
    engine.seek (24000);
    out = device.run (50);
    CHECK (out.getMagnitude (12000, 480) < 0.0001f);
    session.setSwitch (trackId, [] (Track& t) { t.mute = false; });
    session.edit ([] (Project& p) { p.addTrack().solo = true; });
    engine.seek (24000);
    CHECK (device.run (50).getMagnitude (12000, 480) < 0.0001f);
    CHECK (session.undo() && session.getProject().tracks.size() == 1);
    CHECK (session.redo() && session.getProject().tracks.size() == 2);
    session.undo();

    // A split must be inaudible.
    session.edit ([] (Project& p) { p.splitClip (p.tracks[0].clips[0].id, 0.9); });
    CHECK (session.getProject().tracks[0].clips.size() == 2);

    // Stop doesn't leave a step in the waveform.
    engine.seek (30000);
    device.run (10);
    session.stopTransport();
    out = device.run (4);
    float jump = std::abs (out.getSample (0, 0) - device.played[device.played.size() - (size_t) out.getNumSamples() - 1]);
    for (int n = 1; n < out.getNumSamples(); ++n)
        jump = juce::jmax (jump, std::abs (out.getSample (0, n) - out.getSample (0, n - 1)));
    CHECK (jump < 0.05f);
    CHECK (out.getMagnitude (960, 960) < 1.0e-9f);

    // Export gives the same samples as the source, at the fader's level.
    session.edit ([] (Project& p) { p.tracks[0].gainDb = -6.0206f; });
    const auto target = folder.getChildFile ("mix.wav");
    const auto exported = exportMix (buildMix (session.getProject(), session.getPool(), rate), rate,
                                     { target, 0.0, session.getProject().getLength(), 24 }, [] (double) { return true; });
    CHECK (exported.result.wasOk() && near (exported.peak, 0.25, 0.001));
    juce::String error;
    const auto mix = session.getPool().loadFile (target, rate, error);
    CHECK (mix != nullptr && mix->buffer.getNumSamples() == 72000 && mix->buffer.getNumChannels() == 2);
    worst = 0.0f;
    for (int n = 0; mix != nullptr && n < 48000; ++n)
        worst = juce::jmax (worst, std::abs (mix->buffer.getSample (1, 24000 + n) - 0.5f * tone.getSample (0, n)));
    CHECK (worst < 0.0001f);

    const auto cancelled = exportMix ({}, rate, { target, 0.0, 1.0, 24 }, [] (double) { return false; });
    CHECK (cancelled.result.failed() && target.getSize() > 100000);

    // Save, reopen, same song.
    CHECK (session.hasUnsavedChanges() && session.save().wasOk() && ! session.hasUnsavedChanges());
    const auto projectFile = session.getProjectFile();
    CHECK (session.openProject (projectFile).wasOk());
    waitForLoading (session);
    CHECK (session.getProject().tracks[0].clips.size() == 2 && session.getAudio (session.getProject().tracks[0].clips[0].file) != nullptr);

    // A missing file is reported and doesn't stop the project from opening.
    juce::String message;
    session.onMessage = [&] (const juce::String& text) { message = text; };
    session.getAudioFolder().getChildFile ("tone.wav").deleteFile();
    CHECK (session.openProject (projectFile).wasOk());
    waitForLoading (session);
    CHECK (message.contains ("tone.wav") && session.isMissing (session.getProject().tracks[0].clips[0].file));
}

static void testRecording (const juce::File& folder)
{
    // The engine plays a click, a pretend cable returns it 700 samples later, and Root records it.
    // Once the device's latency is taken off, the take must sit exactly on top of the original.
    const double rate = 48000.0;
    constexpr int latency = 700;
    juce::AudioBuffer<float> clicks (1, 48000);
    clicks.clear();
    for (const int at : { 0, 10000, 33333 })
        clicks.setSample (0, at, 0.8f);
    const auto source = folder.getChildFile ("clicks.wav");
    writeWav (source, clicks, rate);

    Engine engine;
    engine.prepare (rate, latency);
    Session session (engine);
    CHECK (session.createProject (folder, "Recording").wasOk());
    CHECK (session.startRecording (0).failed());             // nothing is armed yet
    session.importFiles ({ source }, session.getProject().tracks[0].id, 1.0);
    waitForLoading (session);
    session.edit ([] (Project& p) { p.addTrack ("Vox: 1"); });
    const int voxId = session.getProject().tracks[1].id;
    session.setSwitch (voxId, [] (Track& t) { t.armed = true; });

    FakeDevice device (engine, 256, latency);
    engine.seek (24000);
    device.run (1);
    CHECK (session.startRecording (1).wasOk());              // one bar of count-in at 120 BPM = 2 seconds
    device.run (100);
    CHECK (engine.isCountingIn() && engine.getPlayhead() == 24000);
    double start = 0.0;
    CHECK (! session.getRecordingStart (start));
    for (int i = 0; i < 60; ++i)
    {
        device.run (10);
        juce::Thread::sleep (2);
        session.pump();
    }
    CHECK (session.getRecordingStart (start) && near (start, 0.5, 1e-9));
    CHECK (! session.getLiveWaveform (voxId).empty());
    session.stopTransport();
    device.run (4);
    session.pump();
    CHECK (! session.isRecording());

    const auto& vox = *session.getProject().findTrack (voxId);
    CHECK (vox.clips.size() == 1);
    if (! vox.clips.empty())
    {
        const auto& clip = vox.clips[0];
        const auto audio = session.getAudio (clip.file);
        CHECK (audio != nullptr && near (clip.start, 0.5, 1e-9) && clip.file.isAChildOf (session.getAudioFolder()));
        for (const double at : { 1.0, 1.0 + 10000 / rate, 1.0 + 33333 / rate })
        {
            const int n = (int) std::llround ((at - clip.start + clip.offset) * rate);
            CHECK (audio != nullptr && near (audio->buffer.getSample (0, n), 0.8, 0.001));
            CHECK (audio != nullptr && near (audio->buffer.getSample (0, n + 1), 0.0, 0.001));
        }
    }

    // Stopping during the count-in leaves no clip and no stray file behind.
    const int filesBefore = session.getAudioFolder().getNumberOfChildFiles (juce::File::findFiles);
    CHECK (session.startRecording (2).wasOk());
    device.run (5);
    session.stopTransport();
    device.run (2);
    session.pump();
    CHECK (session.getProject().findTrack (voxId)->clips.size() == 1);
    CHECK (session.getAudioFolder().getNumberOfChildFiles (juce::File::findFiles) == filesBefore);

    // Undo removes the take from the timeline and keeps the audio file.
    CHECK (session.undo() && session.getProject().findTrack (voxId)->clips.empty());
    CHECK (session.getAudioFolder().getNumberOfChildFiles (juce::File::findFiles) == filesBefore);
}

static void testMetronome()
{
    Engine engine;
    engine.prepare (48000.0, 0);
    engine.metronome = true;
    engine.bpm = 100.0;
    engine.play();
    FakeDevice device (engine, 333);
    const auto out = device.run (500);
    int beats = 0;
    for (int beat = 0; beat < 5; ++beat)
    {
        const int at = beat * 28800;
        const bool quietBefore = at == 0 || out.getMagnitude (at - 200, 200) < 0.01f;
        if (quietBefore && out.getMagnitude (at, 200) > 0.2f)
            ++beats;
    }
    CHECK (beats == 5);
}

/** The state handover, under stress: one thread plays while another keeps replacing the project. */
static void testThreadHandover (const juce::File& folder)
{
    Engine engine;
    engine.prepare (48000.0, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Threads").wasOk());
    session.importFiles ({ folder.getChildFile ("tone.wav") }, 0, 0.0);
    waitForLoading (session);

    struct Device : juce::AudioIODevice
    {
        Device() : AudioIODevice ("Fake", "Fake") {}
        juce::StringArray getOutputChannelNames() override { return {}; }
        juce::StringArray getInputChannelNames() override { return {}; }
        juce::Array<double> getAvailableSampleRates() override { return {}; }
        juce::Array<int> getAvailableBufferSizes() override { return {}; }
        int getDefaultBufferSize() override { return 64; }
        juce::String open (const juce::BigInteger&, const juce::BigInteger&, double, int) override { return {}; }
        void close() override {}
        bool isOpen() override { return true; }
        void start (juce::AudioIODeviceCallback*) override {}
        void stop() override {}
        bool isPlaying() override { return true; }
        juce::String getLastError() override { return {}; }
        int getCurrentBufferSizeSamples() override { return 64; }
        double getCurrentSampleRate() override { return 48000.0; }
        int getCurrentBitDepth() override { return 24; }
        juce::BigInteger getActiveOutputChannels() const override { return 3; }
        juce::BigInteger getActiveInputChannels() const override { return 3; }
        int getOutputLatencyInSamples() override { return 0; }
        int getInputLatencyInSamples() override { return 0; }
    } fake;

    engine.audioDeviceAboutToStart (&fake);
    std::atomic<bool> finished { false };
    std::thread audio ([&]
    {
        FakeDevice device (engine, 64);
        while (! finished)
            device.run (8);
    });
    engine.play();
    for (int i = 0; i < 3000; ++i)
    {
        session.edit ([i] (Project& p)
        {
            p.addDevice (p.addTrack().id, deviceCatalogue()[(size_t) i % deviceCatalogue().size()].id);
            p.addDevice (Project::kMaster, "kiln." + juce::String (i % 2 ? "gluecomp" : "spacelattice"));
            if (i % 3 == 0 && p.tracks.size() > 6) p.tracks.resize (2);
            if (p.masterDevices.size() > 4) p.masterDevices.clear();
        });
        if (i % 50 == 0)
            session.undo();
        if (i % 97 == 0)
            engine.seek (i);
    }
    finished = true;
    audio.join();
    engine.audioDeviceStopped();
    CHECK (engine.getPlayhead() > 0);
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI juceRuntime;
    const juce::StringArray arguments (argv, argc);
    if (argc > 1 && arguments[1] == root::PluginStore::kScanArgument)   // the tests look at plugins the way Root does
        return juce::SystemStats::getEnvironmentVariable ("ROOT_TEST_PLUGIN_MOOD", {}) == "shell" ? scanPretendShell (arguments)
                                                                                                  : root::PluginStore::scanOne (arguments) ? 0 : 1;
    if (root::PluginHostProcess::isWanted (arguments))
    {
        const root::PluginHostProcess host (arguments);
        juce::MessageManager::getInstance()->runDispatchLoop();
        // On a Mac that comes straight back in a program that isn't an app, and a plugin's process has to stay.
        while (juce::MessageManager::getInstance()->runDispatchLoopUntil (1000)) {}
        return 0;
    }
    root::PluginStore::get().findAudioUnits = false;   // the plugins that happen to be on a Mac, except where they're the test
    setBridgeName ("-tests-" + juce::String::toHexString (juce::Random::getSystemRandom().nextInt()));   // not the one a real Root would use
    const auto folder = juce::File::createTempFile ("root-tests");
    folder.createDirectory();

    if (argc > 1 && arguments[1] == "ui")
    {
        auto parts = arguments;
        parts.removeRange (0, 2);
        testUi (folder, parts);
        folder.deleteRecursively();
        std::cout << checks - failures << " of " << checks << " checks passed" << std::endl;
        return failures == 0 ? 0 : 1;
    }

    if (argc > 2 && arguments[1] == "levels")       // how loud every part of every template is
    {
        const auto place = juce::File::getCurrentWorkingDirectory().getChildFile (arguments[2]);
        arguments[3] == "sounds" ? playSounds (place) : measureTemplates (place, arguments[3]);
        folder.deleteRecursively();
        return 0;
    }
    if (argc > 1 && arguments[1] == "catalogue")    // every machine with its settings, for writing templates and presets
    {
        for (const auto& device : deviceCatalogue())
        {
            std::cout << device.id << " | " << device.name << " | " << (device.kind == DeviceKind::instrument ? "instrument" : device.kind == DeviceKind::notes ? "notes" : "effect")
                      << " | " << device.module << "/" << device.section << "/" << device.category << " | octave " << device.octave << " | " << device.blurb << " |";
            for (const auto& param : device.params)
                std::cout << " " << param.id << "=" << param.initial << (param.text ? "(" + param.text (param.initial) + ")" : juce::String());
            std::cout << std::endl;
        }
        folder.deleteRecursively();
        return 0;
    }

    const std::pair<const char*, std::function<void()>> tests[] = {
        { "resampler",           [&] { testResampler(); } },
        { "project editing",     [&] { testProjectEditing(); } },
        { "playback and export", [&] { testPlaybackAndExport (folder); } },
        { "recording",           [&] { testRecording (folder); } },
        { "metronome",           [&] { testMetronome(); } },
        { "catalogue",           [&] { testCatalogue(); } },
        { "every effect",        [&] { testEveryEffect(); } },
        { "effect accuracy",     [&] { testEffectAccuracy(); } },
        { "instruments",         [&] { testInstruments(); } },
        { "note machines",       [&] { testNoteMachines(); } },
        { "notes",               [&] { testNotes (folder); } },
        { "echo",                [&] { testEcho (folder); } },
        { "poor",                [&] { testPoor (folder); } },
        { "pitch editor",        [&] { testPitchEditor (folder); } },
        { "takes",               [&] { testTakes (folder); } },
        { "stomp",               [&] { testStomp(); } },
        { "chords",              [&] { testChords(); } },
        { "racks",               [&] { testRacks (folder); } },
        { "groups",              [&] { testGroups (folder); } },
        { "group timing",        [&] { testGroupTiming (folder); } },
        { "automation",          [&] { testAutomation (folder); } },
        { "writing automation",  [&] { testWritingAutomation (folder); } },
        { "backups",             [&] { testBackups (folder); } },
        { "loudness",            [&] { testLoudness (folder); } },
        { "mastering",           [&] { testMastering (folder); } },
        { "templates",           [&] { testTemplates (folder); } },
        { "moving clips",        [&] { testMovingClips (folder); } },
        { "auto mix",            [&] { testAutoMix (folder); } },
        { "recovery",            [&] { testRecovery (folder); } },
        { "presets",             [&] { testPresets (folder); } },
        { "graph",               [&] { testGraph(); } },
        { "playhead",            [&] { testDraggingThePlayhead (folder); } },
        { "sidechain",           [&] { testSidechain (folder); } },
        { "vcas",                [&] { testVcas (folder); } },
        { "direct outs",         [&] { testDirectOuts (folder); } },
        { "low latency",         [&] { testLowLatency (folder); } },
        { "late playing",        [&] { testLatePlaying (folder); } },
        { "hardware insert",     [&] { testHardwareInsert (folder); } },
        { "printing",            [&] { testPrinting (folder); } },
        { "meters",              [&] { testMeters (folder); } },
        { "magnets",             [&] { testMagnets(); } },
        { "real time",           [&] { testRealTime (folder); } },
        { "plugins",             [&] { testPlugins (folder); } },
        { "separate plugins",    [&] { testSeparatePlugins (folder); } },
       #if JUCE_MAC
        { "audio units",         [&] { testAudioUnits (folder); } },
       #endif
        { "mono plugins",        [&] { testMonoPlugins (folder); } },
        { "shells",              [&] { testShells (folder); } },
        { "bridge",              [&] { testBridge (folder); } },
        { "bridge plugin",       [&] { testBridgePlugin(); } },
        { "remote",              [&] { testRemote (folder); } },
        { "inbox",               [&] { testInbox (folder); } },
        { "thread handover",     [&] { testThreadHandover (folder); } },
    };
    for (const auto& [name, test] : tests)
    {
        if (argc > 1 && juce::String (name) != argv[1])   // run just one by naming it
            continue;
        std::cout << name << std::endl;
        test();
    }

    folder.deleteRecursively();
    std::cout << checks - failures << " of " << checks << " checks passed" << std::endl;
    return failures == 0 ? 0 : 1;
}
