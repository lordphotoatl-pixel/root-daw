#include "Testing.h"
#include "engine/Templates.h"
#include "devices/RootMachines.h"
#include <cstdlib>
#include <new>
#include <set>

using namespace root;

//==============================================================================
// Counts every piece of memory asked for or given back while a thread is being watched.
static thread_local bool watching = false;
static thread_local int allocations = 0;

static void* take (std::size_t size)
{
    allocations += watching ? 1 : 0;
    if (void* memory = std::malloc (size == 0 ? 1 : size))
        return memory;
    throw std::bad_alloc();
}
static void give (void* memory) noexcept
{
    allocations += watching && memory != nullptr ? 1 : 0;
    std::free (memory);
}
void* operator new (std::size_t size)                             { return take (size); }
void* operator new[] (std::size_t size)                           { return take (size); }
void operator delete (void* memory) noexcept                      { give (memory); }
void operator delete[] (void* memory) noexcept                    { give (memory); }
void operator delete (void* memory, std::size_t) noexcept         { give (memory); }
void operator delete[] (void* memory, std::size_t) noexcept       { give (memory); }

namespace
{
constexpr double kRate = 48000.0;

/** An open song that plays through a pretend audio interface with eight channels each way. */
struct Desk
{
    Desk (const juce::File& parent, const juce::String& name, int blockSize = 256, int roundTrip = 0) : folder (parent), block (blockSize), late (roundTrip)
    {
        engine.prepare (kRate, roundTrip, roundTrip / 2);
        session = std::make_unique<Session> (engine);
        CHECK (session->createProject (folder, name).wasOk());
    }

    /** Puts a sound on a new track, or on the first one if that's still empty. */
    int add (const juce::AudioBuffer<float>& sound)
    {
        const auto file = folder.getChildFile ("sound " + juce::String (++sounds) + ".wav");
        writeWav (file, sound, kRate);
        int id = 0;
        session->edit ([&] (Project& p) { id = p.tracks[0].clips.empty() ? p.tracks[0].id : p.addTrack().id; });
        session->importFiles ({ file }, id, 0.0);
        waitForSession (*session);
        return id;
    }

    /** Plays for a while. What comes in on each input is what `wire` says of what has gone out so far. */
    std::vector<std::vector<float>> run (int numSamples)
    {
        std::vector<std::vector<float>> heard (8);
        for (int done = 0; done < numSamples; done += block)
        {
            juce::AudioBuffer<float> in (8, block), out (8, block);
            for (int ch = 0; ch < 8; ++ch)
                for (int n = 0; n < block; ++n)
                {
                    const auto from = (juce::int64) played[(size_t) ch].size() + n - late;
                    in.setSample (ch, n, cable && from >= 0 && from < (juce::int64) played[(size_t) ch].size() ? played[(size_t) ch][(size_t) from] * cableGain : 0.0f);
                }
            allocations = 0;
            watching = true;
            engine.process (in.getArrayOfReadPointers(), 8, out.getArrayOfWritePointers(), 8, block);
            watching = false;
            allocated += allocations;
            for (int ch = 0; ch < 8; ++ch)
                for (int n = 0; n < block; ++n)
                {
                    heard[(size_t) ch].push_back (out.getSample (ch, n));
                    played[(size_t) ch].push_back (out.getSample (ch, n));
                }
        }
        return heard;
    }

    std::vector<std::vector<float>> playFrom (double seconds, int numSamples)
    {
        session->stopTransport();
        run (4096);
        engine.seek ((juce::int64) std::llround (seconds * kRate));
        engine.play();
        return run (numSamples);
    }

    int addDevice (int track, const char* type)
    {
        int id = 0;
        session->edit ([&] (Project& p) { id = p.addDevice (track, type); });
        CHECK (id != 0);
        return id;
    }
    Track& track (int id)    { return *const_cast<Track*> (session->getProject().findTrack (id)); }

    juce::File folder;
    Engine engine;
    std::unique_ptr<Session> session;
    int block, late, sounds = 0, allocated = 0;
    bool cable = false;
    float cableGain = 1.0f;
    std::vector<std::vector<float>> played = std::vector<std::vector<float>> (8);
};

juce::AudioBuffer<float> clickAt (int sample, int length = 48000, float level = 0.5f)
{
    juce::AudioBuffer<float> buffer (1, length);
    buffer.clear();
    buffer.setSample (0, sample, level);
    return buffer;
}

juce::AudioBuffer<float> steady (double seconds, float level)
{
    juce::AudioBuffer<float> buffer (1, (int) (seconds * kRate));
    for (int n = 0; n < buffer.getNumSamples(); ++n)
        buffer.setSample (0, n, level);
    return buffer;
}

int loudest (const std::vector<float>& sound)
{
    size_t best = 0;
    for (size_t n = 0; n < sound.size(); ++n)
        if (std::abs (sound[n]) > std::abs (sound[best]))
            best = n;
    return (int) best;
}
float level (const std::vector<float>& sound)    { return sound.empty() ? 0.0f : std::abs (sound[(size_t) loudest (sound)]); }

/** A delay of 960 samples that otherwise leaves the sound alone. */
void makeLate (Project& p, int track)
{
    auto* device = p.findDeviceState (p.addDevice (track, "echo.harmony"));
    const auto* info = findDevice (device->type);
    for (const char* voice : { "voice1", "voice2", "voice3", "voice4" })
        device->values[(size_t) info->findParam (voice)] = 0.0f;
}
}

//==============================================================================
/** Dragging the playhead while the song plays: it plays on without a crackle, and goes to the new place when it's let go. */
void testDraggingThePlayhead (const juce::File& folder)
{
    Desk desk (folder, "Dragging");
    juce::AudioBuffer<float> hum (1, (int) (8.0 * kRate));
    for (int n = 0; n < hum.getNumSamples(); ++n)
        hum.setSample (0, n, 0.5f * std::sin ((float) (juce::MathConstants<double>::twoPi * 110.0 * n / kRate)) * (n < 4 * kRate ? 1.0f : 0.5f));
    const int id = desk.add (hum);
    const auto roughest = [] (const std::vector<float>& sound)
    {
        float most = 0.0f;                // how sharply the sound bends: a click is a sudden bend, whatever its size
        for (size_t n = 2; n < sound.size(); ++n)
            most = juce::jmax (most, std::abs (sound[n] - 2.0f * sound[n - 1] + sound[n - 2]));
        return most;
    };

    for (const bool late : { false, true })
    {
        if (late)                          // a machine that has to look ahead, so that the track is played early
        {
            const int device = desk.addDevice (id, "echo.tune");
            CHECK (device != 0);
        }
        desk.playFrom (0.0, 48000);

        // Held and moved, as the mouse does it. The song goes on from where it was, as if nothing happened.
        desk.engine.holdPlayhead (true);
        std::vector<float> all;
        for (int move = 0; move < 60; ++move)
        {
            desk.engine.seek ((juce::int64) (5.0 * kRate + 911.0 * move * (move % 2 == 0 ? 1.0 : -1.0)));
            const auto part = desk.run (512)[0];
            all.insert (all.end(), part.begin(), part.end());
            CHECK (desk.engine.getPlayhead() == (juce::int64) (5.0 * kRate + 911.0 * move * (move % 2 == 0 ? 1.0 : -1.0)));    // the bar follows the mouse
        }
        if (! late)
            CHECK (roughest (all) < 0.0003f && level (all) > 0.49f);

        // Let go: over to the new place, softly.
        desk.engine.seek ((juce::int64) (6.0 * kRate));
        desk.engine.holdPlayhead (false);
        const auto over = desk.run (24064)[0];
        const auto at = desk.engine.getPlayhead();
        CHECK (at > (juce::int64) (6.4 * kRate) && at < (juce::int64) (6.6 * kRate));
        CHECK (level ({ over.end() - 4800, over.end() }) < 0.3f && level ({ over.end() - 4800, over.end() }) > 0.2f);
        if (! late)
            CHECK (roughest (over) < 0.004f);

        // Every jump on its own, without anything held (a marker, a key): soft too, wherever in the sound it falls.
        all.clear();
        for (int jump = 0; jump < 40; ++jump)
        {
            desk.engine.seek ((juce::int64) (1.0 * kRate + 1237.0 * jump));
            const auto part = desk.run (1024)[0];
            all.insert (all.end(), part.begin(), part.end());
        }
        if (! late)
            CHECK (roughest (all) < 0.004f);
    }

    // Stopped, it goes there at once, held or not.
    desk.session->stopTransport();
    desk.run (4096);
    desk.engine.holdPlayhead (true);
    desk.engine.seek (12345);
    desk.run (256);
    CHECK (desk.engine.getPlayhead() == 12345);
    desk.engine.holdPlayhead (false);
}

/** Clips are moved, trimmed and swapped while the song plays. That mustn't click. */
void testMovingClips (const juce::File& folder)
{
    Desk desk (folder, "Moving", 256);
    auto& session = *desk.session;
    const int track = desk.add (sine (220.0, kRate, 12.0, 0.5f));
    desk.engine.play();
    desk.run (4800);
    // How sharply a wave bends from one sample to the next. A click bends it far more than a tone ever does.
    const auto roughest = [] (const std::vector<float>& heard)
    {
        float worst = 0.0f;
        for (size_t n = 2; n < heard.size(); ++n)
            worst = juce::jmax (worst, std::abs (heard[n] - 2.0f * heard[n - 1] + heard[n - 2]));
        return worst;
    };
    const float calm = roughest (desk.run (9600)[0]);
    const auto during = [&] (const char* what, const std::function<void (Clip&, int)>& change)
    {
        std::vector<float> all;
        for (int i = 0; i < 24; ++i)
        {
            session.adjust ([&] (Project& p) { change (p.findTrack (track)->clips[0], i); });
            const auto heard = desk.run (2048)[0];
            all.insert (all.end(), heard.begin(), heard.end());
        }
        const float worst = roughest (all);
        std::cout << "    " << what << ": " << worst / calm << " times as rough as the tone itself\n";
        return worst;
    };
    CHECK (during ("moving a clip", [] (Clip& c, int i) { c.start = 0.00131 * (i + 1); }) < calm * 3.0f);
    CHECK (during ("slipping it", [] (Clip& c, int i) { c.offset = 0.00173 * (i % 7); }) < calm * 3.0f);
    CHECK (during ("taking it away and back", [] (Clip& c, int i) { c.start = i % 2 == 0 ? 11.0 : 0.0; }) < calm * 3.0f);
    CHECK (during ("turning it up and down", [] (Clip& c, int i) { c.start = 0.0; c.gainDb = i % 2 == 0 ? -12.0f : 0.0f; }) < calm * 3.0f);
    CHECK (desk.allocated == 0);

    // Where one recording is laid over another there's no hole and no click, whether they have more to give there or not.
    // (The tone's file begins at full speed out of silence. That start alone is 35 times as rough as the tone, and belongs to the recording.)
    const auto join = [&] (const char* what, double firstOffset, double secondOffset, double firstLength, float limit)
    {
        session.adjust ([&] (Project& p)
        {
            auto& clips = p.findTrack (track)->clips;
            auto one = clips[0], two = one;
            one.start = 0.0;
            one.offset = firstOffset;
            one.length = firstLength;
            one.gainDb = 0.0f;
            two = one;
            two.id = p.nextId++;
            two.start = 1.0;
            two.offset = secondOffset;
            two.length = 12.0 - secondOffset;
            clips = { one };
            p.placeClip (*p.findTrack (track), two);
        });
        desk.engine.seek ((juce::int64) (0.9 * kRate));
        desk.run (4096);
        const auto heard = desk.run (9600)[0];
        float quietest = 1.0f;
        for (size_t at = 0; at + 256 < heard.size(); at += 32)
            quietest = juce::jmin (quietest, juce::FloatVectorOperations::findMaximum (heard.data() + at, 256));
        std::cout << "    " << what << ": quietest " << quietest << ", " << roughest (heard) / calm << " times as rough\n";
        CHECK (quietest > 0.18f && roughest (heard) < calm * limit);
    };
    join ("two that go on beyond the cut", 0.0, 2.001, 6.0, 6.0f);
    join ("the second from its very beginning", 3.0007, 0.0, 6.0, 38.0f);
    join ("the first to its very end", 11.0, 4.0011, 1.0, 6.0f);
}

void testSidechain (const juce::File& folder)
{
    Desk desk (folder, "Sidechain");
    auto& session = *desk.session;
    juce::AudioBuffer<float> burst (1, 48000);
    burst.clear();
    for (int n = 24000; n < 36000; ++n)
        burst.setSample (0, n, 0.5f);
    const int bass = desk.add (steady (1.0, 0.1f)), kick = desk.add (burst);
    const int ducker = desk.addDevice (bass, kDucker);
    CHECK (level (desk.playFrom (0.0, 20000)[0]) > 0.099f);

    CHECK (session.getProject().canListen (kick, bass) && ! session.getProject().canListen (bass, bass));
    const auto listen = [&] (int track) { session.edit ([&] (Project& p) { CHECK (p.setSidechain (ducker, track)); }); };
    listen (kick);
    session.edit ([&] (Project& p) { p.findTrack (kick)->gainDb = -100.0f; });      // out of the mix, but still heard by the ducker
    auto out = desk.playFrom (0.0, 48000)[0];
    CHECK (near (out[20000], 0.1, 0.002) && out[34000] < 0.03f && out[47000] > 0.06f);
    CHECK (near (out[23900], 0.1, 0.001) && out[25000] < 0.06f);

    // Bass on solo still ducks. The kick on solo leaves the bass silent.
    session.setSwitch (bass, [] (Track& t) { t.solo = true; });
    CHECK (desk.playFrom (0.5, 12000)[0][10000] < 0.03f);
    session.setSwitch (bass, [] (Track& t) { t.solo = false; });
    session.setSwitch (kick, [] (Track& t) { t.solo = true; });
    CHECK (level (desk.playFrom (0.0, 20000)[0]) < 1.0e-6f);
    session.setSwitch (kick, [] (Track& t) { t.solo = false; });

    // In time, even when the kick's own machines and the bass's earlier ones are late.
    session.edit ([&] (Project& p) { makeLate (p, kick); makeLate (p, bass); });
    session.edit ([&] (Project& p) { auto& chain = p.findTrack (bass)->devices; std::swap (chain[0], chain[1]); });
    out = desk.playFrom (0.0, 48000)[0];
    CHECK (near (out[23900], 0.1, 0.005) && out[25000] < 0.06f && out[34000] < 0.03f);

    // It can't go round, it's saved, and it goes when the track goes.
    session.edit ([&] (Project& p)
    {
        const int group = p.addGroup().id;
        p.findTrack (bass)->output = group;
        CHECK (! p.canListen (group, bass) && p.canListen (kick, group));
        const int second = p.addDevice (kick, kDucker);
        CHECK (! p.setSidechain (second, bass) && ! p.setSidechain (second, group));
        CHECK (p.setSidechain (p.addDevice (Project::kMaster, kDucker), kick));
    });
    Project back;
    const auto& p = session.getProject();
    CHECK (Project::fromJson (p.toJson (folder), folder, back).wasOk());
    CHECK (back.tracks[0].devices[1].sidechain == back.tracks[1].id && back.masterDevices[0].sidechain == back.tracks[1].id && back.tracks[1].devices[0].sidechain == 0);
    std::erase_if (back.tracks, [&] (const Track& t) { return t.id == back.tracks[1].id; });
    back.tidy();
    CHECK (back.tracks[0].devices[1].sidechain == 0 && back.masterDevices[0].sidechain == 0);

    // A stem of the bass on its own still ducks, and has no kick in it.
    session.edit ([&] (Project& song) { song.masterDevices.clear(); });
    const auto live = desk.playFrom (0.0, 48000)[0];       // the kick is still turned right down
    session.edit ([&] (Project& song) { song.findTrack (kick)->gainDb = 0.0f; });
    juce::String error;
    const auto file = folder.getChildFile ("bass stem.wav");
    CHECK (exportMix (buildMix (isolateTrack (session.getProject(), bass), session.getPool(), kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
    const auto stem = session.getPool().loadFile (file, kRate, error);
    double apart = 0.0;
    for (int n = 12000; stem != nullptr && n < 48000; ++n)
        apart = std::max (apart, (double) std::abs (stem->buffer.getSample (0, n) - live[(size_t) n]));
    CHECK (stem != nullptr && apart < 0.003 && live[34000] < 0.06f && near (live[23900], 0.1, 0.002));
    CHECK (exportMix (buildMix (isolateTrack (session.getProject(), kick), session.getPool(), kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
    const auto alone = session.getPool().loadFile (file, kRate, error);
    CHECK (alone != nullptr && alone->buffer.getMagnitude (0, 20000) < 0.001f);   // no bass in the kick's
    CHECK (desk.allocated == 0);
}

void testVcas (const juce::File& folder)
{
    Desk desk (folder, "Vcas");
    auto& session = *desk.session;
    const int a = desk.add (steady (1.0, 0.1f)), b = desk.add (steady (1.0, 0.2f)), c = desk.add (steady (1.0, 0.4f));
    const auto now = [&] { return (double) desk.playFrom (0.0, 20000)[0].back(); };
    int vca = 0, echo = 0;
    session.edit ([&] (Project& p) { vca = p.addVca ("Drums").id; p.findTrack (a)->vca = p.findTrack (b)->vca = vca; p.findVca (vca)->gainDb = -6.0206f; });
    CHECK (near (now(), 0.05 + 0.1 + 0.4, 1.0e-3));
    session.adjust ([&] (Project& p) { p.findVca (vca)->mute = true; });
    CHECK (near (now(), 0.4, 1.0e-3));
    session.adjust ([&] (Project& p) { p.findVca (vca)->mute = false; p.findVca (vca)->solo = true; });
    CHECK (near (now(), 0.15, 1.0e-3));

    // Solo-safe: an echo return carries on for whatever is on solo, and for nothing else.
    session.edit ([&] (Project& p)
    {
        echo = p.addGroup ("Echoes").id;
        p.findTrack (a)->sends.push_back ({ echo, 0.0f, false });
        p.findTrack (c)->sends.push_back ({ echo, 0.0f, false });
        p.findTrack (echo)->soloSafe = true;
    });
    CHECK (near (now(), 0.05 + 0.1 + 0.05, 1.0e-3));
    session.setSwitch (c, [] (Track& t) { t.soloSafe = true; });
    CHECK (near (now(), 0.2 + 0.8, 1.0e-3));

    Project back;
    CHECK (Project::fromJson (session.getProject().toJson (folder), folder, back).wasOk());
    CHECK (back.vcas.size() == 1 && back.vcas[0].name == "Drums" && back.vcas[0].solo && back.tracks[1].vca == back.vcas[0].id && back.tracks[2].vca == 0);
    CHECK (back.tracks[2].soloSafe && ! back.tracks[1].soloSafe && near (back.getVcaGain (back.tracks[0]), 0.5, 1.0e-4));
    back.vcas.clear();
    back.tidy();
    CHECK (back.tracks[0].vca == 0);
}

void testDirectOuts (const juce::File& folder)
{
    Desk desk (folder, "Outs");
    auto& session = *desk.session;
    const int a = desk.add (clickAt (20000)), b = desk.add (clickAt (20000));
    session.edit ([&] (Project& p)
    {
        CHECK (p.canRoute (a, DirectOut::to (2)) && ! p.canRoute (a, DirectOut::to (63)) && p.canRoute (a, 0));
        p.findTrack (a)->output = DirectOut::to (2);
        p.findTrack (b)->sends.push_back ({ DirectOut::to (4), -6.0206f, false });
    });
    auto out = desk.playFrom (0.0, 24000);
    CHECK (near (level (out[0]), 0.5, 1e-3) && near (level (out[2]), 0.5, 1e-3) && near (level (out[3]), 0.5, 1e-3) && near (level (out[4]), 0.25, 1e-3) && level (out[6]) < 1e-6f);
    CHECK (loudest (out[0]) == 20000 && loudest (out[2]) == 20000 && loudest (out[4]) == 20000);

    // With slow machines on the Mix Bus, or on the way there, everything still leaves together.
    session.edit ([&] (Project& p) { makeLate (p, Project::kMaster); });
    const int late = session.getDeviceLatency (session.getProject().masterDevices[0].id);
    CHECK (late > 100);
    out = desk.playFrom (0.0, 24000);
    CHECK (loudest (out[0]) == 20000 + late && loudest (out[2]) == 20000 + late && loudest (out[4]) == 20000 + late);
    session.edit ([&] (Project& p) { makeLate (p, b); });
    out = desk.playFrom (0.1, 24000);
    CHECK (loudest (out[0]) == 15200 + late && loudest (out[2]) == 15200 + late && loudest (out[4]) == 15200 + late);

    // The metronome waits for the Mix Bus as well.
    session.edit ([&] (Project& p) { p.findTrack (a)->mute = p.findTrack (b)->mute = true; });
    desk.engine.metronome = true;
    out = desk.playFrom (0.0, 48000);
    int first = 0;
    while (first < 48000 && std::abs (out[0][(size_t) first]) < 1.0e-4f)
        ++first;
    CHECK (first >= late && first < late + 4);
    desk.engine.metronome = false;

    desk.engine.mainOutput = 6;
    session.edit ([&] (Project& p) { p.findTrack (b)->mute = false; });
    out = desk.playFrom (0.0, 24000);
    CHECK (level (out[0]) < 1e-6f && near (level (out[6]), 0.5, 0.01));

    Project back;
    CHECK (Project::fromJson (session.getProject().toJson (folder), folder, back).wasOk());
    CHECK (back.tracks[0].output == DirectOut::to (2) && back.tracks[1].sends.size() == 1 && back.tracks[1].sends[0].target == DirectOut::to (4));
    CHECK (Project::fromJson (R"({"format":"root-project","version":5,"tracks":[{"directOut":63,"sends":[{"directOut":-4},{"directOut":5000}]}]})", folder, back).wasOk());
    CHECK (back.tracks[0].output == 0 && back.tracks[0].sends.empty());
    CHECK (desk.allocated == 0);
}

void testLowLatency (const juce::File& folder)
{
    Desk desk (folder, "Tracking", 128, 300);
    auto& session = *desk.session;
    const int vocal = session.getProject().tracks[0].id;
    int group = 0, other = 0;
    session.edit ([&] (Project& p)
    {
        group = p.addGroup().id;
        other = p.addTrack().id;
        p.findTrack (vocal)->output = group;
        makeLate (p, vocal);
        makeLate (p, group);
        makeLate (p, other);
        makeLate (p, Project::kMaster);
        p.addDevice (vocal, "echo.channel");
    });
    const auto& p = session.getProject();
    const auto id = [&] (int track, size_t index = 0) { return (*p.findChain (track))[index].id; };
    const int late = session.getDeviceLatency (id (group));
    CHECK (late > 128);
    CHECK (session.getLatency (vocal).input == 150 && session.getLatency (vocal).output == 150 && session.getLatency (vocal).inserts == 3 * late + session.getDeviceLatency (id (vocal, 1)));
    CHECK (near (session.getLatency().milliseconds(), (300 + late) / 48.0, 1e-6));

    session.setLowLatencyMode (true);
    CHECK (! session.isSuspended (id (vocal)) && ! session.isSuspended (id (Project::kMaster)));   // nobody's recording
    session.setSwitch (vocal, [] (Track& t) { t.armed = true; });
    CHECK (session.isSuspended (id (vocal)) && session.isSuspended (id (group)) && session.isSuspended (id (Project::kMaster)) && ! session.isSuspended (id (other)));
    CHECK (! session.isSuspended (id (vocal, 1)) && session.getLatency (vocal).inserts == session.getDeviceLatency (id (vocal, 1)));
    session.setLowLatencyLimit (late);
    CHECK (! session.isSuspended (id (vocal)));
    session.setLowLatencyLimit (128);

    // What's monitored comes straight through, and an export has everything in it as before.
    session.setSwitch (vocal, [] (Track& t) { t.monitor = true; });
    CHECK (buildMix (p, session.getPool(), kRate).master.latency() == late);
    session.setLowLatencyMode (false);
    CHECK (! session.isSuspended (id (vocal)) && session.getLatency (vocal).inserts > 3 * late - 1);
}

void testLatePlaying (const juce::File& folder)
{
    // The singer hears the song after the Mix Bus's inserts, and sings to that. The take still has to land in time.
    Desk desk (folder, "Late playing", 256, 700);
    auto& session = *desk.session;
    desk.cable = true;
    desk.add (clickAt (20000));
    int vox = 0, print = 0;
    session.edit ([&] (Project& p) { makeLate (p, Project::kMaster); vox = p.addTrack ("Vox").id; print = p.addTrack ("Print").id; });
    session.setSwitch (vox, [] (Track& t) { t.armed = true; });
    session.setSwitch (print, [] (Track& t) { t.armed = true; t.input = Track::kMixInput; });
    session.recordFloat = true;
    CHECK (session.startRecording (0).wasOk());
    for (int i = 0; i < 40; ++i)
    {
        desk.run (1024);
        juce::Thread::sleep (3);
    }
    session.stopTransport();
    desk.run (1024);
    session.pump();
    for (const int id : { vox, print })
    {
        const auto& track = *session.getProject().findTrack (id);
        CHECK (track.clips.size() == 1);
        if (track.clips.size() != 1)
            continue;
        const auto& clip = track.clips[0];
        const auto audio = session.getAudio (clip.file);
        std::vector<float> sound (audio->buffer.getReadPointer (0), audio->buffer.getReadPointer (0) + audio->buffer.getNumSamples());
        CHECK (loudest (sound) - (int) std::lround (clip.offset * kRate) == 20000 && near (level (sound), 0.5, 0.01));
        juce::AudioFormatManager formats;
        formats.registerBasicFormats();
        const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (clip.file));
        CHECK (reader != nullptr && reader->bitsPerSample == 32 && reader->usesFloatingPointData && (int) reader->numChannels == (id == print ? 2 : 1));
    }
}

void testHardwareInsert (const juce::File& folder)
{
    // Gear on channels 3 and 4 that halves the sound, on a pretend interface that takes 500 samples to go round.
    Desk desk (folder, "Hardware", 128, 500);
    auto& session = *desk.session;
    desk.cable = true;
    desk.cableGain = 0.5f;
    const int straight = desk.add (clickAt (20000)), through = desk.add (clickAt (20000));
    session.edit ([&] (Project& p) { p.findTrack (straight)->output = DirectOut::to (6); });
    const int insert = desk.addDevice (through, kHardwareInsert);
    session.edit ([&] (Project& p)
    {
        auto& state = *p.findDeviceState (insert);
        setInsertChannels (state, 2, 2);
        int out = 0, in = 0;
        CHECK (getInsertChannels (state, out, in) && out == 2 && in == 2);
        setInsertChannels (state, Outside::kBridge + 4, 2);
        CHECK (getInsertChannels (state, out, in) && out == Outside::kBridge + 4);
        setInsertChannels (state, 2, 2);
    });
    int measured = 0;
    session.measureInsert (insert, [&] (int samples) { measured = samples; });
    for (int i = 0; i < 40 && measured == 0; ++i)
    {
        desk.run (1024);
        session.pump();
    }
    CHECK (measured == 500 && getInsertDelay (*session.getProject().findDeviceState (insert)) == 500 && session.getDeviceLatency (insert) == 500);

    // In time from the first sample, with playback starting that much later to let the gear answer.
    for (const double start : { 0.0, 19990 / kRate, 0.3 })
    {
        const auto out = desk.playFrom (start, 24064);
        const int at = 20000 - (int) std::lround (start * kRate) + 500;
        CHECK (loudest (out[0]) == at && loudest (out[6]) == at && near (level (out[0]), 0.25, 1e-3));
    }
    // With a count-in, that moment comes out of it, and the song starts when it should.
    session.stopTransport();
    desk.run (4096);
    desk.engine.seek (0);
    desk.engine.setCountIn (12000);
    desk.engine.play();
    const auto out = desk.run (36096);
    CHECK (std::abs (out[0][32000]) > 0.24f && near (out[6][32000], 0.5, 1e-3));

    // Nothing on the end of the cable.
    desk.cable = false;
    measured = 0;
    session.measureInsert (insert, [&] (int samples) { measured = samples; });
    for (int i = 0; i < 40 && measured == 0; ++i)
    {
        desk.run (1024);
        session.pump();
    }
    CHECK (measured == -1 && usesHardware (session.getProject()));

    // A file made without the hardware has the sound as it was, in time.
    juce::String error;
    const auto file = folder.getChildFile ("no hardware.wav");
    CHECK (exportMix (buildMix (session.getProject(), session.getPool(), kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
    const auto mix = session.getPool().loadFile (file, kRate, error);
    CHECK (mix != nullptr && near (mix->buffer.getSample (0, 20000), 0.5, 1e-3) && mix->buffer.getMagnitude (0, 19999) < 1e-3f);
    CHECK (desk.allocated == 0);
}

void testPrinting (const juce::File& folder)
{
    Desk desk (folder, "Prints");
    auto& session = *desk.session;
    const int a = desk.add (steady (1.0, 0.1f)), b = desk.add (steady (1.0, 0.2f)), c = desk.add (steady (1.0, 0.4f));
    int drums = 0, all = 0;
    session.edit ([&] (Project& p)
    {
        drums = p.addGroup ("Drums").id;
        all = p.addGroup ("All").id;
        p.findTrack (a)->output = p.findTrack (b)->output = drums;
        p.findTrack (drums)->output = p.findTrack (c)->output = all;
        p.findTrack (all)->gainDb = -6.0206f;
        p.masterDb = -6.0206f;
    });
    CHECK (getStemGroups (session.getProject()) == std::vector<int> ({ drums, all }));
    const auto printed = [&] (int id)
    {
        const auto before = session.getProject().tracks.size();
        session.print (id, 0.0, 1.0);
        waitForSession (session);
        CHECK (session.getProject().tracks.size() == before + 1);
        const auto& track = session.getProject().tracks.back();
        const auto sound = track.clips.empty() ? nullptr : session.getAudio (track.clips[0].file);
        CHECK (sound != nullptr && sound->buffer.getNumSamples() == 48000 && track.mute == (id == Project::kMaster));
        const float result = sound != nullptr ? sound->buffer.getSample (0, 24000) : 0.0f;
        CHECK (session.undo());
        return (double) result;
    };
    CHECK (near (printed (drums), 0.15, 1e-3) && near (printed (c), 0.2, 1e-3) && near (printed (a), 0.05, 1e-3) && near (printed (all), 0.35, 1e-3));
    CHECK (near (printed (Project::kMaster), 0.175, 1e-3));
    juce::String error;
    const auto file = folder.getChildFile ("through.wav");
    CHECK (exportMix (buildMix (isolateTrack (session.getProject(), drums, true), session.getPool(), kRate), kRate, { file, 0.0, 1.0 }, [] (double) { return true; }).result.wasOk());
    CHECK (near (session.getPool().loadFile (file, kRate, error)->buffer.getSample (0, 24000), 0.075, 1e-3));

    // Dither: something under the last bit survives with it, and is lost without it.
    for (const int bits : { 16, 24 })
    {
        const float step = bits == 16 ? 1.0f / 32768.0f : 1.0f / 8388608.0f;
        for (const bool dither : { false, true })
        {
            Project p;
            AudioPool pool;
            auto data = std::make_shared<AudioData>();
            data->file = folder.getChildFile ("quiet.wav");
            data->buffer = steady (1.0, step * 0.3f);
            data->sampleRate = kRate;
            pool.put (data);
            Clip clip;
            clip.file = data->file;
            clip.length = 1.0;
            p.placeClip (p.addTrack(), clip);
            ExportSettings settings { file, 0.0, 1.0, bits };
            settings.dither = dither;
            CHECK (exportMix (buildMix (p, pool, kRate), kRate, settings, [] (double) { return true; }).result.wasOk());
            const auto sound = pool.loadFile (file, kRate, error);
            double sum = 0.0;
            for (int n = 0; n < 48000; ++n)
                sum += sound->buffer.getSample (0, n) / step;
            const float peak = sound->buffer.getMagnitude (0, 48000) / step;
            CHECK (dither ? near (sum / 48000.0, 0.3, 0.05) && peak > 0.9f && peak < 2.1f : peak < 0.01f || near (sum / 48000.0, 0.0, 1e-3));
        }
    }
    // Pulled down for video: a thousandth longer, and that much lower.
    ExportSettings settings { file, 0.0, 1.0 };
    settings.speed = ExportSettings::kPullDown;
    CHECK (exportMix (buildMix (session.getProject(), session.getPool(), kRate), kRate, settings, [] (double) { return true; }).result.wasOk());
    CHECK (near (session.getPool().loadFile (file, kRate, error)->buffer.getNumSamples(), 48048, 2));

    // A template that keeps nothing has the desk and none of the music.
    const auto saved = Templates::getFileFor (folder.getChildFile ("Desks"), "Desk");
    CHECK (session.saveTemplate (folder.getChildFile ("Desks"), "Desk", {}).wasOk());
    Engine engine;
    engine.prepare (kRate, 0);
    Session other (engine);
    CHECK (other.createProject (folder, "From a template", saved).wasOk());
    const auto& p = other.getProject();
    CHECK (p.name == "From a template" && p.tracks.size() == 5 && p.tracks[0].clips.empty() && p.tracks[0].output == p.tracks[3].id && near (p.tracks[4].gainDb, -6.0206, 1e-4));
    CHECK (other.createProject (folder, "Bad", folder.getChildFile ("through.wav")).failed());
}

void testMeters (const juce::File& folder)
{
    Desk desk (folder, "Meters");
    auto& session = *desk.session;
    const auto tone = sine (440.0, kRate, 2.0, 0.5f);
    const int track = desk.add (tone);
    session.edit ([&] (Project& p) { p.findTrack (track)->gainDb = -6.0206f; p.masterDb = -6.0206f; });
    desk.playFrom (0.0, 72000);
    session.pump();
    desk.run (4800);
    session.pump();
    const auto one = session.getLevels (track), master = session.getMasterLevels();
    CHECK (near (one.beforeLeft, 0.5, 0.005) && near (one.left, 0.25, 0.005) && near (one.rmsLeft, 0.25 / std::sqrt (2.0), 0.005));
    CHECK (near (master.beforeLeft, 0.25, 0.005) && near (master.left, 0.125, 0.005) && near (master.rmsRight, 0.125 / std::sqrt (2.0), 0.005));
}

/** Everything the audio thread can run, with small and large blocks at every rate, without once asking for memory. */
void testRealTime (const juce::File& folder)
{
    int allocated = 0;
    const std::tuple<double, int> setups[] = { { 44100.0, 32 }, { 48000.0, 64 }, { 88200.0, 333 }, { 96000.0, 512 }, { 176400.0, 1024 }, { 192000.0, 2048 } };
    const auto& catalogue = deviceCatalogue();
    size_t next = 0;
    for (const auto& [rate, block] : setups)
    {
        Project p;
        AudioPool pool;
        auto data = std::make_shared<AudioData>();
        data->file = folder.getChildFile ("made up.wav");
        data->buffer = sine (220.0, rate, 1.0, 0.3f);
        data->sampleRate = rate;
        pool.put (data);
        const int group = p.addGroup().id;
        // Every machine there is gets a turn, spread over the six setups.
        for (size_t i = 0; i < catalogue.size() / 6 + 1; ++i, ++next)
        {
            const auto& info = catalogue[next % catalogue.size()];
            auto& track = p.addTrack();
            const int id = track.id;
            if (info.kind == DeviceKind::effect)
            {
                Clip clip;
                clip.file = data->file;
                clip.length = 1.0;
                p.placeClip (track, clip);
            }
            else
                p.findClip (p.addNoteClip (id, 0.0, 1.0))->notes.push_back ({ 0.0, 1.0, 60, 0.8f });
            p.addDevice (id, info.id);
            p.addDevice (id, kDucker);
            p.findTrack (id)->output = i % 2 ? group : 0;
            p.findTrack (id)->sends.push_back ({ i % 3 ? group : DirectOut::to (2), -12.0f, false });
        }
        p.setSidechain (p.addDevice (Project::kMaster, kDucker), p.tracks[1].id);

        Engine engine;
        engine.prepare (rate, 0);
        engine.openBridge();
        auto mix = buildMix (p, pool, rate);
        auto state = std::make_unique<RenderState>();
        state->tracks = std::move (mix.tracks);
        state->master = std::move (mix.master);
        engine.setState (std::move (state));
        engine.metronome = true;
        engine.play();
        juce::AudioBuffer<float> in (4, block), out (4, block);
        in.clear();
        bool sound = false, sane = true;
        for (int done = 0; done < (int) (rate * 0.3); done += block)
        {
            allocations = 0;
            watching = true;
            engine.process (in.getArrayOfReadPointers(), 4, out.getArrayOfWritePointers(), 4, block);
            watching = false;
            allocated += allocations;
            const float peak = out.getMagnitude (0, block);
            sound = sound || peak > 0.01f;
            sane = sane && peak <= 1.0f;
        }
        CHECK (sound && sane);
    }
    CHECK (allocated == 0);
    if (allocated != 0)
        std::cout << "    " << allocated << " allocations on the audio thread\n";
}
