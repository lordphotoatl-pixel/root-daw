#include "Testing.h"

using namespace root;

namespace
{
constexpr double kRate = 48000.0;

/** A song whose clips are made up on the spot. */
struct Song
{
    explicit Song (const juce::File& f) : folder (f) {}

    int addTrack (const juce::AudioBuffer<float>& sound)
    {
        auto data = std::make_shared<AudioData>();
        data->file = folder.getChildFile ("made up " + juce::String (project.nextId) + ".wav");
        data->buffer = sound;
        data->sampleRate = kRate;
        data->peaks.build (data->buffer);
        pool.put (data);
        auto& track = project.addTrack();
        Clip clip;
        clip.file = data->file;
        clip.length = data->getLengthSeconds();
        const int id = track.id;
        project.placeClip (track, clip);
        return id;
    }

    juce::AudioBuffer<float> render (int numSamples, juce::int64 start = 0) const
    {
        auto mix = buildMix (project, pool, kRate);
        MixRenderer mixer;
        mixer.prepare (kRate);
        juce::AudioBuffer<float> out (2, numSamples);
        for (int done = 0; done < numSamples;)
        {
            const int count = juce::jmin (480, numSamples - done);
            std::array<double, MixRenderer::kMaxBlock> l {}, r {};
            const auto context = MixRenderer::contextAt (start + done, kRate, project.bpm, true);
            mixer.render (mix.tracks, context, start + done, count, true, 1.0f, 0.0f, nullptr, 0, 0, {}, l.data(), r.data());
            mixer.processMaster (mix.master, context, start + done, count, l.data(), r.data());
            mixer.applyMasterGain (mix.master, mix.masterGain, start + done, count, l.data(), r.data());
            for (int n = 0; n < count; ++n)
            {
                out.setSample (0, done + n, (float) l[(size_t) n]);
                out.setSample (1, done + n, (float) r[(size_t) n]);
            }
            done += count;
        }
        return out;
    }

    Project project;
    AudioPool pool;
    juce::File folder;
};

juce::AudioBuffer<float> steady (double seconds, float level)
{
    juce::AudioBuffer<float> buffer (1, (int) (seconds * kRate));
    for (int n = 0; n < buffer.getNumSamples(); ++n)
        buffer.setSample (0, n, level);
    return buffer;
}

int loudestAt (const juce::AudioBuffer<float>& buffer)
{
    int best = 0;
    for (int n = 0; n < buffer.getNumSamples(); ++n)
        if (std::abs (buffer.getSample (0, n)) > std::abs (buffer.getSample (0, best)))
            best = n;
    return best;
}
}

void waitForSession (Session& session)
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
void testGroups (const juce::File& folder)
{
    Song song (folder);
    auto& p = song.project;
    const int a = song.addTrack (steady (2.0, 0.1f)), b = song.addTrack (steady (2.0, 0.2f));
    const int group = p.addGroup().id, reverb = p.addGroup ("Echoes").id;
    const auto level = [&] { return (double) song.render (24000).getSample (0, 20000); };
    CHECK (near (level(), 0.3, 1.0e-4));

    // A group passes on what plays into it, at its own level.
    p.findTrack (a)->output = p.findTrack (b)->output = group;
    CHECK (near (level(), 0.3, 1.0e-4));
    p.findTrack (group)->gainDb = -6.0206f;
    CHECK (near (level(), 0.15, 1.0e-4));

    // A send adds a copy, after the fader or before it.
    p.findTrack (a)->sends.push_back ({ reverb, 0.0f, false });
    CHECK (near (level(), 0.25, 1.0e-4));
    p.findTrack (a)->gainDb = -6.0206f;
    CHECK (near (level(), 0.125 + 0.05, 1.0e-4));
    p.findTrack (a)->sends[0].beforeFader = true;
    CHECK (near (level(), 0.125 + 0.1, 1.0e-4));
    p.findTrack (a)->gainDb = 0.0f;
    p.findTrack (a)->sends[0].beforeFader = false;

    // Solo: only what comes from, or goes through, the track on solo.
    p.findTrack (a)->solo = true;
    CHECK (near (level(), 0.05 + 0.1, 1.0e-4));
    p.findTrack (a)->solo = false;
    p.findTrack (group)->solo = true;
    CHECK (near (level(), 0.15, 1.0e-4));
    p.findTrack (group)->solo = false;
    p.findTrack (reverb)->solo = true;
    CHECK (near (level(), 0.1, 1.0e-4));
    p.findTrack (reverb)->solo = false;
    p.findTrack (b)->mute = true;
    CHECK (near (level(), 0.05 + 0.1, 1.0e-4));
    p.findTrack (b)->mute = false;

    // Nothing can play into itself, straight away or by a detour.
    CHECK (! p.canRoute (group, group) && ! p.canRoute (a, b) && p.canRoute (group, reverb));
    p.findTrack (group)->output = reverb;
    CHECK (! p.canRoute (reverb, group) && near (level(), 0.25, 1.0e-4));
    const auto order = p.getMixOrder();
    CHECK (order.size() == 4 && order[2] == group && order[3] == reverb);

    // Groups hold no clips or instruments, and removing one lets its tracks go.
    CHECK (p.addNoteClip (group, 0.0, 1.0) == 0 && p.addDevice (group, "stomp.acoustic") == 0);
    const auto text = p.toJson (folder);
    std::erase_if (p.tracks, [group] (const Track& t) { return t.id == group; });
    p.tidy();
    CHECK (p.findTrack (a)->output == 0 && near (level(), 0.4, 1.0e-4));

    Project back;
    CHECK (Project::fromJson (text, folder, back).wasOk() && back.tracks.size() == 4);
    CHECK (back.tracks[0].output == back.tracks[2].id && back.tracks[2].isGroup && back.tracks[2].output == back.tracks[3].id);
    CHECK (back.tracks[0].sends.size() == 1 && back.tracks[0].sends[0].target == back.tracks[3].id && near (back.tracks[0].sends[0].gainDb, 0.0, 1.0e-6));
    // A damaged file can't make a circle.
    CHECK (Project::fromJson (R"({"format":"root-project","version":4,"tracks":[{"group":true,"output":1},{"group":true,"output":0,"sends":[{"to":1},{"to":7}]}]})", folder, back).wasOk());
    CHECK (back.tracks[0].output == back.tracks[1].id && back.tracks[1].output == 0 && back.tracks[1].sends.empty());

    const int copy = p.duplicateTrack (a);
    CHECK (copy != 0 && p.tracks[1].id == copy && p.tracks[1].clips.size() == 1 && p.tracks[1].clips[0].id != p.tracks[0].clips[0].id && p.tracks[1].sends.size() == 1);
}

void testGroupTiming (const juce::File& folder)
{
    // One click, heard straight, through a late machine on its track, through a late group, and by way of a late send.
    // However it goes, it has to land on the same sample.
    juce::AudioBuffer<float> click (1, 48000);
    click.clear();
    click.setSample (0, 20000, 0.5f);
    const auto addLate = [] (Project& p, int track)
    {
        auto* device = p.findDeviceState (p.addDevice (track, "echo.harmony"));
        const auto* info = findDevice (device->type);
        for (const char* voice : { "voice1", "voice2", "voice3", "voice4" })
            if (const int knob = info->findParam (voice); knob >= 0)
                device->values[(size_t) knob] = 0.0f;
    };
    for (const int way : { 0, 1, 2, 3, 4, 5 })
    {
        Song song (folder);
        auto& p = song.project;
        const int straight = song.addTrack (click), other = song.addTrack (click);
        const int group = p.addGroup().id;
        p.findTrack (straight)->mute = way != 0 && way != 5;
        if (way == 1 || way == 3) addLate (p, other);
        if (way >= 2)             addLate (p, group);
        if (way == 2 || way == 3) p.findTrack (other)->output = group;
        if (way >= 4)             p.findTrack (other)->sends.push_back ({ group, 0.0f, false });
        for (const juce::int64 start : { 0, 19990, 15000 })
        {
            const auto out = song.render (24000, start);
            CHECK (loudestAt (out) == 20000 - start);
            float elsewhere = 0.0f;
            for (int n = 0; n < out.getNumSamples(); ++n)
                if (n != 20000 - start)
                    elsewhere = juce::jmax (elsewhere, std::abs (out.getSample (0, n)));
            CHECK (elsewhere < 0.01f);
        }
        p.findTrack (other)->mute = true;
        p.findTrack (straight)->mute = false;
        CHECK (loudestAt (song.render (24000)) == 20000);
    }

    // The same on the master, where an export has to leave out the wait at the start.
    Song song (folder);
    song.addTrack (click);
    addLate (song.project, Project::kMaster);
    const auto file = folder.getChildFile ("late.wav");
    CHECK (exportMix (buildMix (song.project, song.pool, kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
    juce::String error;
    const auto heard = song.pool.loadFile (file, kRate, error);
    CHECK (heard != nullptr && heard->buffer.getNumSamples() == 48000 && loudestAt (heard->buffer) == 20000);
}

//==============================================================================
void testAutomation (const juce::File& folder)
{
    AutoLane lane;
    CHECK (lane.put (1.0, 0.5f) == 0 && lane.put (3.0, 1.0f) == 1 && lane.put (2.0, 0.0f) == 1 && lane.put (2.0, 0.1f) == 1 && lane.points.size() == 3);
    CHECK (near (lane.at (0.0), 0.5, 1e-6) && near (lane.at (1.5), 0.3, 1e-6) && near (lane.at (9.0), 1.0, 1e-6) && near (lane.at (1.9, true), 0.5, 1e-6));
    lane.points.clear();
    for (int i = 0; i <= 100; ++i)
        lane.put (i * 0.01, i < 50 ? 0.0f : (float) (i - 50) * 0.02f);
    lane.simplify (0.0, 1.0, false);
    CHECK (lane.points.size() <= 4 && near (lane.at (0.75), 0.5, 0.01) && near (lane.at (0.4), 0.0, 0.01));

    Song song (folder);
    auto& p = song.project;
    const int track = song.addTrack (steady (4.0, 0.1f));
    const auto at = [&] (double seconds, int channel = 0) { return (double) song.render (4096, (juce::int64) (seconds * kRate) - 2048).getSample (channel, 2048); };

    // Volume in decibels, pan, and off at the bottom.
    auto* volume = p.addLane (track, Control::volume());
    volume->points = { { 1.0, 0.0f }, { 2.0, -12.0f }, { 3.0, -60.0f } };
    CHECK (near (at (0.5), 0.1, 1e-4) && near (at (1.5), 0.05012, 1e-3) && near (at (2.0), 0.02512, 1e-3) && near (at (3.5), 0.0, 1e-5));
    volume->on = false;
    CHECK (near (at (3.5), 0.1, 1e-4));
    p.addLane (track, Control::pan())->points = { { 0.0, -1.0f }, { 2.0, 1.0f } };
    CHECK (near (at (0.1, 1), 0.1 * std::sqrt (2.0) * std::sin (0.05 * 1.5707963), 1e-3) && near (at (1.0), 0.1, 1e-3) && near (at (3.0, 0), 0.0, 1e-4));
    std::erase_if (p.findTrack (track)->automation, [] (const AutoLane& l) { return l.control == Control::pan(); });

    // A send, a knob on a machine, and the master.
    const int group = p.addGroup().id;
    p.findTrack (track)->sends.push_back ({ group, 0.0f, false });
    p.addLane (track, Control::send (group))->points = { { 0.0, -60.0f }, { 1.0, -60.0f }, { 1.001, 0.0f } };
    CHECK (near (at (0.5), 0.1, 1e-4) && near (at (2.0), 0.2, 1e-4));
    p.addLane (Project::kMaster, Control::volume())->points = { { 0.0, -6.0206f } };
    CHECK (near (at (2.0), 0.1, 1e-4));
    p.masterAutomation.clear();

    const auto* info = findDevice ("echo.harmony");
    const int device = p.addDevice (track, "echo.harmony"), knob = info->findParam ("lead");
    CHECK (device != 0 && knob >= 0);
    p.findTrack (track)->sends.clear();
    p.tidy();
    CHECK (p.findLane (track, Control::send (group)) == nullptr);   // it went with the send
    for (const char* voice : { "voice1", "voice2", "voice3", "voice4" })
        p.findDeviceState (device)->values[(size_t) info->findParam (voice)] = 0.0f;
    p.addLane (track, Control::device (device, knob))->points = { { 1.0, 0.0f }, { 1.001, 1.0f } };
    CHECK (std::abs (at (0.8)) < 0.02 && at (2.0) > 0.08);

    // Saved with places instead of ids, and gone with what it moved.
    p.addDevice (track, "echo.channel", 0);
    p.addMarker (12.5, "Chorus");
    p.addMarker (3.0);
    p.addLane (Project::kMaster, Control::volume())->points = { { 0.0, -3.0f }, { 5.0, -60.0f } };
    Project back;
    CHECK (Project::fromJson (p.toJson (folder), folder, back).wasOk());
    CHECK (back.tracks[0].automation.size() == 2 && ! back.tracks[0].automation[0].on && back.tracks[0].automation[0].points.size() == 3);
    CHECK (back.tracks[0].automation.back().control == Control::device (back.tracks[0].devices[1].id, knob) && back.tracks[0].automation.back().points == p.findLane (track, Control::device (device, knob))->points);
    CHECK (back.masterAutomation.size() == 1 && back.markers.size() == 2 && back.markers[1].name == "Chorus" && near (back.markers[0].time, 3.0, 1e-9));
    const int copy = back.duplicateTrack (back.tracks[0].id);
    CHECK (back.findTrack (copy)->automation.back().control.id == back.findTrack (copy)->devices[1].id);
    back.setTempo (60.0);
    CHECK (near (back.markers[0].time, 6.0, 1e-9));
    back.tracks[0].devices.clear();
    back.tidy();
    CHECK (back.tracks[0].automation.size() == 1);
}

void testWritingAutomation (const juce::File& folder)
{
    Engine engine;
    engine.prepare (kRate, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Moves").wasOk());
    const int track = session.getProject().tracks[0].id;
    const auto volume = Control::volume();
    FakeDevice device (engine, 480);

    // By hand, with nothing automated: just the fader.
    session.moveControl (track, volume, -3.0f);
    CHECK (near (session.getProject().tracks[0].gainDb, -3.0, 1e-6) && session.getProject().tracks[0].automation.empty());

    // Written while playing.
    session.setWritingAutomation (true);
    engine.play();
    device.run (100);                                         // one second
    session.beginControl (track, volume);
    for (int i = 0; i <= 50; ++i)
    {
        session.moveControl (track, volume, -3.0f - 0.2f * (float) i);
        device.run (2);
        session.pump();
    }
    device.run (100);                                         // held still for a second
    session.pump();
    session.endControl();
    const auto* lane = session.getProject().findLane (track, volume);
    CHECK (lane != nullptr && lane->points.size() < 12);
    if (lane == nullptr)
        return;
    CHECK (near (lane->at (0.9), -3.0, 0.1) && near (lane->at (1.5), -8.0, 0.4) && near (lane->at (2.5), -13.0, 0.1) && near (lane->at (99.0), -13.0, 0.1));
    CHECK (near (session.getProject().tracks[0].gainDb, -3.0, 1e-6));

    // Over the middle of it: before and after stay as they were.
    session.setWritingAutomation (false);
    engine.seek ((juce::int64) (1.4 * kRate));
    device.run (1);
    session.beginControl (track, volume);
    session.moveControl (track, volume, 2.0f);
    device.run (20);
    session.pump();
    session.endControl();
    lane = session.getProject().findLane (track, volume);
    CHECK (near (lane->at (1.3), -6.0, 0.4) && near (lane->at (1.5), 2.0, 0.1) && near (lane->at (1.8), -11.0, 0.5));
    CHECK (session.undo() && near (session.getProject().findLane (track, volume)->at (1.5), -8.0, 0.4));

    // Standing still, it sets one point where the playhead is.
    session.stopTransport();
    device.run (4);
    engine.seek ((juce::int64) (10.0 * kRate));
    device.run (1);
    session.moveControl (track, volume, -20.0f);
    CHECK (near (session.getProject().findLane (track, volume)->points.back().time, 10.0, 0.01) && near (session.getControlNow (track, volume), -20.0, 1e-4));
}

//==============================================================================
void testBackups (const juce::File& folder)
{
    const auto settle = [] (Session& session)
    {
        session.pump();
        for (int i = 0; i < 100 && ! Session::getRecoveryFile (session.getProjectFile()).existsAsFile(); ++i)
            juce::Thread::sleep (10);
    };
    juce::File file;
    {
        Engine engine;
        engine.prepare (kRate, 0);
        Session session (engine);
        CHECK (session.createProject (folder, "Safe").wasOk());
        file = session.getProjectFile();
        session.backupSeconds = 0;
        session.pump();
        CHECK (! Session::getRecoveryFile (file).existsAsFile());
        session.edit ([] (Project& p) { p.addTrack ("Unsaved"); });
        settle (session);
        CHECK (Session::getRecoveryFile (file).existsAsFile());
        CHECK (session.save().wasOk() && ! Session::getRecoveryFile (file).existsAsFile());
        CHECK (session.getBackups().size() == 1);
        session.edit ([] (Project& p) { p.addTrack ("Lost?"); });
        settle (session);
    }   // as if it had crashed here
    CHECK (Session::getRecoveryFile (file).existsAsFile());

    Engine engine;
    engine.prepare (kRate, 100);
    Session session (engine);
    // Not wanted: it isn't asked about again, but it's kept among the earlier versions.
    const auto unsaved = Session::getRecoveryFile (file).loadFileAsString();
    CHECK (session.openProject (file).wasOk() && session.getProject().tracks.size() == 2 && ! session.hasUnsavedChanges());
    CHECK (! Session::getRecoveryFile (file).existsAsFile() && session.getBackups().size() == 2);
    for (const auto& backup : session.getBackups())
        if (backup.loadFileAsString() == unsaved)
            CHECK (backup.moveFileTo (Session::getRecoveryFile (file)));
    // Wanted: it's all back.
    CHECK (Session::getRecoveryFile (file).existsAsFile() && session.getBackups().size() == 1);
    CHECK (session.openProject (file, true).wasOk() && session.getProject().tracks.size() == 3 && session.hasUnsavedChanges());
    session.discardRecovery();
    CHECK (! Session::getRecoveryFile (file).existsAsFile());

    // Back to the first version, and undo that.
    CHECK (session.restoreBackup (session.getBackups().front()).wasOk() && session.getProject().tracks.size() == 1);
    CHECK (session.undo() && session.getProject().tracks.size() == 3);
    CHECK (session.save().wasOk());

    // A crash in the middle of a recording: the take is put back where it was.
    session.setSwitch (session.getProject().tracks[1].id, [] (Track& t) { t.armed = true; });
    engine.seek (24000);
    FakeDevice device (engine, 480, 100);
    device.run (1);
    CHECK (session.startRecording (0).wasOk());
    device.run (1);
    settle (session);
    device.run (400);
    juce::Thread::sleep (300);
    const auto crashed = folder.getChildFile ("Crashed");
    CHECK (file.getParentDirectory().copyDirectoryTo (crashed));   // the disk as it is at this moment
    session.stopTransport();
    device.run (2);
    session.pump();

    Session after (engine);
    const auto copy = crashed.getChildFile (file.getFileName());
    CHECK (after.openProject (copy, true).wasOk());
    const auto& track = after.getProject().tracks[1];
    CHECK (track.clips.size() == 1 && track.takes.size() == 1);
    if (! track.clips.empty())
        CHECK (near (track.clips[0].start, 0.5, 1e-6) && near (track.clips[0].offset, 100 / kRate, 1e-6) && track.clips[0].length > 2.0);

    // A copy brings its recordings along.
    waitForSession (session);
    CHECK (session.saveCopy (folder, "Safe copy").wasOk() && session.saveCopy (folder, "Safe copy").failed());
    Session other (engine);
    CHECK (other.openProject (folder.getChildFile ("Safe copy").getChildFile ("Safe copy.root")).wasOk());
    CHECK (other.getProject().tracks.size() == 3 && other.getProject().tracks[1].clips.size() == 1 && other.getProject().tracks[1].clips[0].file.existsAsFile()
            && other.getProject().tracks[1].clips[0].file.isAChildOf (folder.getChildFile ("Safe copy")));
}

//==============================================================================
void testLoudness (const juce::File& folder)
{
    // The reference in the standard: a 997 Hz tone at full level in one channel measures -3.01.
    for (const double rate : { 44100.0, 48000.0, 96000.0 })
    {
        Loudness meter;
        meter.prepare (rate);
        const auto tone = sine (997.0, rate, 5.0, 1.0f);
        std::vector<float> silence ((size_t) tone.getNumSamples(), 0.0f);
        meter.process (tone.getReadPointer (0), silence.data(), tone.getNumSamples());
        CHECK (near (meter.getIntegrated(), -3.01, 0.05) && near (meter.getMomentary(), -3.01, 0.05) && near (meter.getShortTerm(), -3.01, 0.05));
        CHECK (near (meter.getTruePeak(), 0.0, 0.1));
        // Quiet parts don't count towards the whole (EBU Tech 3341, case 3).
        meter.reset();
        const auto play = [&] (float db, double seconds)
        {
            const auto part = sine (1000.0, rate, seconds, juce::Decibels::decibelsToGain (db));
            meter.process (part.getReadPointer (0), part.getReadPointer (0), part.getNumSamples());
        };
        play (-36.0f, 10.0);
        play (-23.0f, 60.0);
        play (-36.0f, 10.0);
        CHECK (near (meter.getIntegrated(), -23.0, 0.1));
    }
    // A tone whose samples all miss its peaks: they read -3 dB, the real peak is 0.
    Loudness meter;
    meter.prepare (kRate);
    std::vector<float> between (48000);
    for (size_t n = 0; n < between.size(); ++n)
        between[n] = (float) std::sin (juce::MathConstants<double>::halfPi * (double) n + juce::MathConstants<double>::pi / 4.0) * (n < 480 ? (float) n / 480.0f : 1.0f);
    meter.process (between.data(), between.data(), 48000);
    CHECK (near (meter.getTruePeak(), 0.0, 0.3));

    // Export to a target: quiet material comes up, and peaks stay under the ceiling.
    Song song (folder);
    juce::Random random (3);
    juce::AudioBuffer<float> music (1, 48000 * 12);
    for (int n = 0; n < music.getNumSamples(); ++n)
    {
        const double beat = std::fmod (n / 24000.0, 1.0);
        music.setSample (0, n, 0.05f * (float) std::sin (n * 0.05) + (float) std::exp (-beat * 18.0) * 0.5f * (random.nextFloat() * 2.0f - 1.0f));
    }
    const int one = song.addTrack (music);
    auto& p = song.project;
    const auto yes = [] (double) { return true; };
    juce::String error;
    for (const auto& [format, quality, rate] : { std::tuple (FileKind::wav, 24, 0.0), std::tuple (FileKind::wav, 16, 0.0), std::tuple (FileKind::wav, 32, 96000.0), std::tuple (FileKind::flac, 16, 44100.0), std::tuple (FileKind::flac, 24, 0.0),
                                                 std::tuple (FileKind::aiff, 24, 0.0), std::tuple (FileKind::aiff, 16, 44100.0), std::tuple (FileKind::alac, 24, 0.0), std::tuple (FileKind::alac, 16, 44100.0), std::tuple (FileKind::alac, 24, 96000.0),
                                                 std::tuple (FileKind::ogg, 256, 48000.0), std::tuple (FileKind::ogg, 64, 44100.0), std::tuple (FileKind::mp3, 320, 0.0), std::tuple (FileKind::mp3, 128, 44100.0), std::tuple (FileKind::mp3, 64, 96000.0),
                                                 std::tuple (FileKind::aac, 192, 0.0), std::tuple (FileKind::aac, 96, 44100.0), std::tuple (FileKind::opus, 160, 44100.0), std::tuple (FileKind::opus, 64, 0.0), std::tuple (FileKind::opus, 256, 0.0) })
    {
        const auto& kind = getFileKind (format);
        const bool lossy = ! kind.qualities.empty();
        const auto called = juce::String (kind.name) + " " + juce::String (quality) + " at " + juce::String (rate);
        const auto want = [&] (bool good, const juce::String& what) { ++checks; if (! good) { ++failures; std::cout << "  FAILED: " << called << ": " << what << "\n"; } };
        if (! canMake (format))
        {
            std::cout << "  " << kind.name << " isn't made on this computer\n";
            continue;
        }
        ExportSettings settings { folder.getChildFile (called.replaceCharacter (' ', '_') + kind.extension), 0.0, 12.0, lossy ? 24 : quality };
        settings.kind = format;
        settings.kbps = lossy ? quality : 0;
        settings.sampleRate = rate;
        settings.loudness = -14.0f;
        settings.title = juce::String::fromUTF8 ("Caf\xc3\xa9 song \xf0\x9f\x8e\xb5");
        const auto result = exportMix (buildMix (p, song.pool, kRate), kRate, settings, yes);
        want (result.result.wasOk(), result.result.getErrorMessage());
        want (near (result.loudness, -14.0, 0.2) && result.truePeakDb <= -0.95f, "loudness " + juce::String (result.loudness) + ", peak " + juce::String (result.truePeakDb));
        const double fileRate = fitRate (format, rate > 0.0 ? rate : kRate);
        const double guess = estimateFileSize (format, 12.0, fileRate, quality, quality), size = (double) settings.file.getSize();
        want (size < guess * 1.5 && size > guess * 0.4, "it's " + juce::String (size) + " bytes, not about " + juce::String (guess));
        const auto file = song.pool.loadFile (settings.file, fileRate, error);
        want (file != nullptr && file->buffer.getNumChannels() == 2, "can't be opened again: " + error);
        if (file == nullptr || file->buffer.getNumChannels() != 2)
            continue;
        const int length = file->buffer.getNumSamples();
        want (near (length, 12.0 * fileRate, lossy ? 3000 : 2), "is " + juce::String (length) + " samples long");
        meter.prepare (fileRate);
        meter.process (file->buffer.getReadPointer (0), file->buffer.getReadPointer (1), length);
        // Bursts of noise are the hardest thing there is to make small. The usual encoders lose as much of them, and Windows' own for AAC a little more.
        want (near (meter.getIntegrated(), -14.0, ! lossy ? 0.3 : quality >= 160 ? (format == FileKind::aac ? 1.2 : 0.7) : 2.5) && meter.getTruePeak() < (lossy ? 3.0f : -0.9f), "opened again it's at " + juce::String (meter.getIntegrated()) + " LUFS, peak " + juce::String (meter.getTruePeak()));
        juce::AudioFormatManager formats;
        formats.registerBasicFormats();
        if (! lossy && format != FileKind::alac)
        {
            const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (settings.file));
            want (reader != nullptr && near (reader->sampleRate, fileRate, 0.1) && (int) reader->bitsPerSample == quality, "the sample rate or the bits");
        }
       #if JUCE_LINUX
        // Another program should think so too.
        juce::ChildProcess other;
        if (juce::File ("/usr/bin/ffprobe").exists() && other.start (juce::StringArray { "ffprobe", "-v", "warning", "-show_entries", "stream=codec_name,sample_rate,channels,duration:format_tags=title:stream_tags=title", "-of", "default=nw=1", settings.file.getFullPathName() }))
        {
            const auto said = other.readAllProcessOutput();
            static const std::map<FileKind, const char*> codecs { { FileKind::wav, "pcm_" }, { FileKind::flac, "flac" }, { FileKind::ogg, "vorbis" }, { FileKind::aiff, "pcm_s" }, { FileKind::alac, "alac" }, { FileKind::mp3, "mp3" }, { FileKind::opus, "opus" } };
            want (said.contains (juce::String ("codec_name=") + codecs.at (format)) && said.contains ("sample_rate=" + juce::String (juce::roundToInt (fileRate))) && said.contains ("channels=2"), "ffprobe says " + said);
            want (near (said.fromFirstOccurrenceOf ("duration=", false, false).getDoubleValue(), 12.0, 0.06), "ffprobe says " + said);
            want (! (format == FileKind::mp3 || format == FileKind::opus || format == FileKind::alac) || said.contains (settings.title), "the title: " + said);
            juce::ChildProcess whole;
            whole.start (juce::StringArray { "ffmpeg", "-v", "warning", "-i", settings.file.getFullPathName(), "-f", "null", "-" });
            auto complaints = juce::StringArray::fromLines (whole.readAllProcessOutput().trim()).joinIntoString ("\n");
            if (complaints.contains ("Guessed Channel Layout") && ! complaints.containsChar ('\n'))
                complaints.clear();
            want (complaints.isEmpty(), "ffmpeg says " + complaints);
        }
       #endif
    }

    // Parts on their own add up to the whole, sends included, when the master does nothing.
    const int two = song.addTrack (steady (12.0, 0.1f));
    const int group = p.addGroup().id;
    p.findTrack (one)->sends.push_back ({ group, -6.0f, false });
    p.findTrack (two)->output = group;
    p.addTrack ("Empty");
    CHECK (getStemTracks (p) == std::vector<int> ({ one, two }));
    const auto whole = song.render (48000);
    const auto isolated = [&] (int id) 
    {
        const auto all = std::exchange (song.project, isolateTrack (song.project, id));
        auto part = song.render (48000);
        song.project = all;
        return part;
    };
    const auto first = isolated (one), second = isolated (two);
    float worst = 0.0f;
    for (int n = 0; n < 48000; ++n)
        worst = juce::jmax (worst, std::abs (whole.getSample (0, n) - first.getSample (0, n) - second.getSample (0, n)));
    CHECK (worst < 1.0e-5f && first.getMagnitude (0, 48000) > 0.1f);
}
