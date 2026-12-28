#include "Testing.h"
#include "engine/AutoMix.h"
#include "engine/Templates.h"
#include <mutex>

using namespace root;

namespace
{
constexpr double kRate = 48000.0;

/** Two bars into the first section a part plays in, for at most eight bars. */
juce::Range<double> findPlace (const Project& project, const std::vector<int>& tracks)
{
    double best = 0.0, start = 0.0;
    for (const int id : tracks)
        for (const auto& clip : project.findTrack (id)->clips)
            if (clip.name.contains ("hook") || best <= 0.0)
            {
                best = clip.length;
                start = clip.start;
                if (clip.name.contains ("hook"))
                    return { start, start + juce::jmin (best, 8.0 * project.secondsPerBar()) };
            }
    if (tracks.size() == 1)               // a riser that waits for the second half: from its first note on
        for (const auto& clip : project.findTrack (tracks[0])->clips)
            if (juce::exactlyEqual (clip.start, start) && ! clip.notes.empty())
            {
                double first = 1.0e9;
                for (const auto& note : clip.notes)
                    first = juce::jmin (first, note.start * project.secondsPerBeat());
                if (first > 8.0 * project.secondsPerBar() - 1.0)
                    return { start + first, start + juce::jmin (best, first + 8.0 * project.secondsPerBar()) };
            }
    return { start, start + juce::jmin (best, 8.0 * project.secondsPerBar()) };
}

ExportResult render (const Project& project, juce::Range<double> place, const juce::File& file)
{
    AudioPool pool;
    ExportSettings settings { file, place.getStart(), place.getEnd() };
    return exportMix (buildMix (project, pool, kRate), kRate, settings, [] (double) { return true; });
}

Project withOnly (Project project, int track)
{
    for (auto& t : project.tracks)
        if (t.id != track)
            t.clips.clear();
    return project;
}
} // namespace

/** Writes the hook of every template to a folder, and says how loud each part of it is. For setting the levels in templates.json. */
void measureTemplates (const juce::File& folder, const juce::String& only)
{
    folder.createDirectory();
    std::atomic<int> next { 0 };
    std::mutex talking;
    std::vector<std::thread> threads;
    for (int i = 0; i < juce::SystemStats::getNumCpus(); ++i)
        threads.emplace_back ([&]
        {
            for (int at; (at = next++) < (int) Templates::getBuiltIn().size();)
            {
                const auto& info = Templates::getBuiltIn()[(size_t) at];
                if (only.isNotEmpty() && ! info.name.containsIgnoreCase (only))
                    continue;
                const auto project = Templates::makeBuiltIn (at);
                juce::String said;
                const auto say = [&] (const juce::String& part, const ExportResult& r)
                {
                    said << "LEVEL|" << info.name << "|" << part << "|" << juce::String (r.loudness, 2) << "|" << juce::String (r.truePeakDb, 2) << (r.result.failed() ? "|" + r.result.getErrorMessage() : juce::String()) << "\n";
                };
                std::vector<int> all;
                for (const auto& track : project.tracks)
                    if (! track.clips.empty())
                    {
                        all.push_back (track.id);
                        const auto file = folder.getChildFile (info.name + " - " + track.name + ".wav");
                        say (track.name, render (withOnly (project, track.id), findPlace (project, { track.id }), file));
                    }
                const auto started = juce::Time::getMillisecondCounterHiRes();
                const auto place = findPlace (project, all);
                say ("*", render (project, place, folder.getChildFile (info.name + ".wav")));
                said << "SPEED|" << info.name << "|" << juce::String (place.getLength() * 1000.0 / (juce::Time::getMillisecondCounterHiRes() - started), 1) << "\n";
                const std::lock_guard lock (talking);
                std::cout << said << std::flush;
            }
        });
    for (auto& thread : threads)
        thread.join();
}

void testTemplates (const juce::File& folder)
{
    //==== The ones that come with Root ========================================
    const auto& all = Templates::getBuiltIn();
    CHECK (all.size() == 50);
    std::set<juce::String> names;
    for (const auto& info : all)
    {
        const auto project = Templates::makeBuiltIn (info.number);
        const int before = failures;
        CHECK (names.insert (info.name.toLowerCase()).second && info.genre.isNotEmpty() && info.blurb.isNotEmpty());
        CHECK (near (project.bpm, info.bpm, 1e-9) && project.key == info.key && project.scale == info.scale && project.markers.size() > 2 && project.getLength() > 60.0);
        int music = 0, empty = 0;
        for (const auto& track : project.tracks)
        {
            (track.clips.empty() ? empty : music) += track.isGroup ? 0 : 1;
            for (const auto& clip : track.clips)
                CHECK (clip.isNotes && ! clip.notes.empty() && clip.length > 0.0);
            CHECK (track.clips.empty() || track.hasInstrument());
        }
        CHECK (music >= 4 && empty >= 1);      // beats, and somewhere to sing
        Project again;
        CHECK (Project::fromJson (project.toJson (folder), folder, again).wasOk() && again.toJson (folder) == project.toJson (folder));
        if (failures != before)
            std::cout << "    in " << info.name << "\n";
    }

    //==== One's own ===========================================================
    const auto templates = folder.getChildFile ("Templates"), songs = folder.getChildFile ("Songs"), loose = folder.getChildFile ("loose");
    loose.createDirectory();
    songs.createDirectory();
    writeWav (loose.getChildFile ("loop.wav"), sine (220.0, kRate, 2.0), kRate);
    writeWav (loose.getChildFile ("voice.wav"), sine (440.0, kRate, 2.0), kRate);
    Engine engine;
    engine.prepare (kRate, 0, 0);
    int drums = 0, loop = 0, voice = 0;
    {
        Session session (engine);
        CHECK (session.createProject (songs, "First song").wasOk());
        session.edit ([&] (Project& p)
        {
            p.setTempo (90.0);
            p.key = 9;
            p.scale = 1;
            drums = p.tracks[0].id;
            p.tracks[0].name = "Beat";
            p.tracks[0].gainDb = -7.0f;
            p.tracks[0].mute = true;
            p.addDevice (drums, "stomp.drums");
            p.findClip (p.addNoteClip (drums, 0.0, 4.0))->notes = { { 0.0, 1.0, 36, 0.8f }, { 1.0, 1.0, 38, 0.7f } };
            loop = p.addTrack ("Loop").id;
            voice = p.addTrack ("Vocal").id;
            p.addDevice (voice, "echo.channel");
        });
        session.importFiles ({ loose.getChildFile ("loop.wav") }, loop, 1.0);
        session.importFiles ({ loose.getChildFile ("voice.wav") }, voice, 0.0);
        waitForSession (session);
        session.edit ([&] (Project& p) { auto& t = *p.findTrack (voice); t.takes = t.clips; });     // as if it had been recorded
        CHECK (Templates::suggestKept (session.getProject()) == (std::set<int> { drums, loop }));
        CHECK (session.saveTemplate (templates, "  ", { drums }).failed());
        CHECK (session.saveTemplate (templates, "My beat", { drums, loop }).wasOk());
        CHECK (! session.isTemplate() && session.getProject().findTrack (voice)->clips.size() == 1 && session.getProject().findTrack (drums)->mute);    // the song itself stays as it was
    }
    CHECK (songs.getChildFile ("First song").deleteRecursively() && loose.deleteRecursively());        // the template lives on without it

    auto list = Templates::getAll (templates);
    CHECK (list.size() == 51 && list[0].name == "My beat" && list[0].isOwn() && ! list[0].isChanged() && near (list[0].bpm, 90.0, 1e-9) && list[0].key == 9);
    for (const char* name : { "Second song", "Third song" })
    {
        Project start;
        CHECK (Templates::read (list[0], start).wasOk());
        Session session (engine);
        CHECK (session.createProject (songs, name, std::move (start)).wasOk());
        waitForSession (session);
        const auto& p = session.getProject();
        const auto& beat = p.tracks[0];
        CHECK (p.name == name && ! session.isTemplate() && ! beat.mute && near (beat.gainDb, -7.0, 1e-6) && beat.devices.size() == 1);
        CHECK (beat.clips.size() == 1 && beat.clips[0].notes.size() == 2 && beat.clips[0].notes[1].pitch == 38);
        const auto& audio = p.tracks[1];
        CHECK (audio.clips.size() == 1 && near (audio.clips[0].start, 1.0, 1e-9) && audio.clips[0].file.isAChildOf (session.getAudioFolder()) && ! session.isMissing (audio.clips[0].file));
        CHECK (p.tracks[2].clips.empty() && p.tracks[2].takes.empty() && p.tracks[2].devices.size() == 1);
        engine.seek ((juce::int64) kRate);
        engine.play();
        CHECK (FakeDevice (engine, 512).run (40).getMagnitude (10000, 8000) > 0.05f);
        engine.stop();

        // Changing the song leaves the template alone.
        session.edit ([&] (Project& project) { project.tracks[0].clips.clear(); });
        CHECK (session.save().wasOk());
    }

    //==== Changing one, renaming, and one with a name that's taken ============
    {
        Session session (engine);
        CHECK (session.openProject (list[0].file).wasOk());
        CHECK (session.isTemplate());
        session.edit ([&] (Project& p) { p.findClip (p.tracks[0].clips[0].id)->notes.push_back ({ 2.0, 1.0, 42, 0.5f }); });
        CHECK (session.save().wasOk());
        CHECK (session.createProject (songs, "Elsewhere").wasOk());
        CHECK (session.saveTemplate (templates, "My beat", {}).wasOk());                               // takes the place of the old one
        Project read;
        CHECK (Templates::read (Templates::getAll (templates)[0], read).wasOk() && read.tracks.size() == 1);
        CHECK (session.saveTemplate (templates, "Other", {}).wasOk());
        CHECK (Session::renameTemplate (templates.getChildFile ("Other/Other.root"), "My beat").failed());
        CHECK (Session::renameTemplate (templates.getChildFile ("Other/Other.root"), "Renamed").wasOk() && templates.getChildFile ("Renamed/Renamed.root").existsAsFile() && ! templates.getChildFile ("Other").exists());
        CHECK (Session::removeTemplate (templates.getChildFile ("Renamed/Renamed.root")) && Templates::getAll (templates).size() == 51);

        // An own one with the name of one that comes with Root hides it, until it's removed.
        CHECK (session.saveTemplate (templates, all[3].name, {}).wasOk());
        list = Templates::getAll (templates);
        const auto found = std::find_if (list.begin(), list.end(), [&] (const TemplateInfo& t) { return t.name == all[3].name; });
        CHECK (list.size() == 51 && found != list.end() && found->isChanged());
        CHECK (Session::removeTemplate (found->file) && Templates::getAll (templates).size() == 51);

        // One from before 0.8.4 is only a file.
        Project old;
        old.addTrack ("Old one");
        templates.getChildFile ("From before.roottemplate").replaceWithText (old.toJson (templates));
        list = Templates::getAll (templates);
        CHECK (list.size() == 52 && list[0].name == "From before");
        CHECK (Templates::read (list[0], read).wasOk() && read.tracks[0].name == "Old one");
        templates.getChildFile ("Broken.roottemplate").replaceWithText ("{ not a song");
        CHECK (Templates::getAll (templates).size() == 52);

        //==== Mixing and matching =============================================
        const auto find = [&] (const juce::String& name) { return Templates::makeBuiltIn ((int) std::distance (all.begin(), std::find_if (all.begin(), all.end(), [&] (const TemplateInfo& t) { return t.name == name; }))); };
        const auto first = find (all[0].name), second = find (all[1].name);
        const auto partsOf = [] (const Project& p) { std::vector<juce::String> result; for (const auto& part : Templates::getParts (p)) if (part.hasMusic) result.push_back (part.name); return result; };
        CHECK (session.createProject (songs, "Mixed").wasOk());
        int at = 0;
        CHECK (session.addParts (first, partsOf (first), false, &at).wasOk() && at != 0);
        const auto& p = session.getProject();
        CHECK (near (p.bpm, first.bpm, 1e-9) && p.key == first.key && p.scale == first.scale && ! p.markers.empty());    // nothing was there to fit in with
        const auto tracks = p.tracks.size();
        const auto countKind = [&] (const juce::String& name) { return std::count_if (p.tracks.begin(), p.tracks.end(), [&] (const Track& t) { return t.name == name; }); };
        const auto shared = [&] { for (const auto& a : partsOf (first)) for (const auto& b : partsOf (second)) if (a == b) return a; return juce::String(); }();
        CHECK (shared.isNotEmpty());
        CHECK (session.addParts (second, { shared }, false).wasOk() && p.tracks.size() > tracks && near (p.bpm, first.bpm, 1e-9));
        std::set<int> ids;
        for (const auto& t : p.tracks)
        {
            CHECK (ids.insert (t.id).second && (t.output == 0 || p.findTrack (t.output) != nullptr));
            for (const auto& c : t.clips)      CHECK (ids.insert (c.id).second);
            for (const auto& d : t.devices)    CHECK (ids.insert (d.id).second);
        }
        CHECK (countKind ("Drums") <= 1);                                                              // the same group isn't made twice
        CHECK (session.undo() && p.tracks.size() == tracks);
        CHECK (session.addParts (second, { shared }, true).wasOk());
        const auto now = Templates::getParts (p);
        CHECK (std::count_if (now.begin(), now.end(), [&] (const SongPart& part) { return part.name == shared; }) == 1);
        CHECK (session.undo() && p.tracks.size() == tracks);

        // Tunes move into the song's key, drums stay on their keys.
        Project from, to;
        const int tune = from.addTrack ("Tune").id, kit = from.addTrack ("Kit").id;
        from.addDevice (kit, "stomp.drums");
        from.setTempo (100.0);
        from.findClip (from.addNoteClip (tune, 0.0, 4.0))->notes = { { 0.0, 1.0, 60, 0.8f } };
        from.findClip (from.addNoteClip (kit, 0.0, 4.0))->notes = { { 0.0, 1.0, 36, 0.8f } };
        to.setTempo (50.0);
        to.key = 2;
        to.findClip (to.addNoteClip (to.addTrack ("Mine").id, 0.0, 4.0))->notes = { { 0.0, 1.0, 62, 0.8f } };
        const auto came = Templates::addParts (to, from, { "Tune", "Kit" }, false);
        CHECK (came.size() == 2 && to.findTrack (came[0])->clips[0].notes[0].pitch == 62 && to.findTrack (came[1])->clips[0].notes[0].pitch == 36);
        CHECK (near (to.findTrack (came[0])->clips[0].length, 8.0, 1e-6) && near (to.bpm, 50.0, 1e-9));
        // What somebody recorded never makes way.
        to.findTrack (came[0])->takes.push_back (to.findTrack (came[0])->clips[0]);
        Templates::addParts (to, from, { "Tune", "Kit" }, true);
        CHECK (to.findTrack (came[0]) != nullptr && to.findTrack (came[1]) == nullptr);
    }

    //==== Listening to one before it's chosen =================================
    auto sound = std::make_shared<AudioData>();
    sound->buffer = sine (300.0, kRate, 1.0, 0.5f, 2);
    sound->sampleRate = kRate;
    engine.playPreview (sound);
    FakeDevice device (engine, 512);
    CHECK (engine.isPreviewing() && device.run (20).getMagnitude (4000, 4000) > 0.3f && ! engine.isPlaying());
    device.run (100);
    CHECK (! engine.isPreviewing() && device.run (4).getMagnitude (0, 2048) < 1.0e-6f);
    engine.playPreview (sound);
    device.run (10);
    engine.playPreview (nullptr);
    device.run (10);
    CHECK (device.run (4).getMagnitude (0, 2048) < 1.0e-6f);
}

void testAutoMix (const juce::File& folder)
{
    using AutoMix::Role;
    const auto build = [] (const Project& p) -> std::optional<RenderMix> { AudioPool pool; return buildMix (p, pool, kRate); };
    const auto go = [] (double) { return true; };

    // By name first, then by what plays.
    Project named;
    const auto role = [&] (const char* name, const char* device = nullptr)
    {
        const int id = named.addTrack (name).id;
        if (device != nullptr)
            named.addDevice (id, device);
        return AutoMix::findRole (named, *named.findTrack (id));
    };
    CHECK (role ("Lead vocal") == Role::voice && role ("Vocal double") == Role::backing && role ("Ad libs") == Role::backing && role ("808") == Role::bass);
    CHECK (role ("Kick") == Role::kick && role ("Snare 2") == Role::snare && role ("Hi-hats") == Role::hats && role ("Guitar left") == Role::guitar && role ("Strings") == Role::pad);
    CHECK (role ("Track 7", "stomp.drums") == Role::kit);
    CHECK (role ("Track 8", "echo.tune") == Role::voice);
    CHECK (role ("Track 9") == Role::other);

    // A real song: everything at the same, wrong level.
    Engine engine;
    engine.prepare (kRate, 0, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Mixed by itself", Templates::makeBuiltIn (0)).wasOk());
    int muted = 0, automated = 0, moved = 0;
    session.edit ([&] (Project& p)
    {
        for (auto& t : p.tracks)
            if (! t.isGroup)
            {
                t.gainDb = 0.0f;
                t.pan = 0.0f;
                if (! t.clips.empty())
                    (muted == 0 ? muted : automated == 0 ? automated : moved) = t.id;
            }
        p.findTrack (muted)->mute = true;
        p.findTrack (automated)->automation = { { Control::volume(), true, { { 0.0, -9.0f } } } };
        p.findTrack (moved)->pan = 0.6f;
    });
    const auto before = session.getProject().toJson (folder);
    double last = 0.0;
    const auto advice = AutoMix::listen (session.getProject(), kRate, build, [&] (double at) { CHECK (at >= last); last = at; return true; });
    CHECK (! advice.empty() && near (last, 1.0, 1e-9));
    CHECK (std::none_of (advice.begin(), advice.end(), [&] (const auto& a) { return a.track == muted; }));
    session.edit ([&] (Project& p) { AutoMix::apply (p, advice); });
    const auto& p = session.getProject();
    CHECK (near (p.findTrack (automated)->gainDb, 0.0, 1e-9) && near (p.findTrack (moved)->pan, 0.6, 1e-6) && near (p.findTrack (muted)->gainDb, 0.0, 1e-9) && p.findTrack (moved)->gainDb < -3.0f);

    auto whole = p;
    whole.masterDevices.clear();
    std::vector<int> playing;
    for (const auto& a : advice)
        playing.push_back (a.track);
    const auto result = render (whole, findPlace (whole, playing), folder.getChildFile ("mixed.wav"));
    std::cout << "    mixed: " << result.loudness << " LUFS, peaks at " << result.truePeakDb << " dB\n";
    CHECK (result.loudness > -26.0f && result.loudness < -12.0f && result.truePeakDb < -0.5f);

    // A second time it only makes small changes, and adds nothing.
    const auto again = AutoMix::listen (p, kRate, build, go);
    CHECK (again.size() == advice.size());
    for (const auto& a : again)
        CHECK (! a.strip.has_value() && (! a.gainDb.has_value() || near (*a.gainDb, p.findTrack (a.track)->gainDb, 2.0)));

    CHECK (session.undo() && p.toJson (folder) == before);                                            // one step back
    CHECK (AutoMix::listen (p, kRate, build, [] (double) { return false; }).empty());                 // Cancel
    CHECK (AutoMix::listen (Project(), kRate, build, go).empty());

    // The singer comes out in front of a guitar that was recorded much louder.
    Project duo;
    const int singer = duo.addTrack ("Vocal").id, guitar = duo.addTrack ("Guitar").id;
    const auto put = [&] (int id, const char* name, double hz, float level)
    {
        const auto file = folder.getChildFile (name);
        writeWav (file, sine (hz, kRate, 6.0, level), kRate);
        Clip clip;
        clip.id = duo.nextId++;
        clip.file = file;
        clip.length = 6.0;
        duo.findTrack (id)->clips = { clip };
    };
    put (singer, "singer.wav", 500.0, 0.03f);
    put (guitar, "guitar.wav", 330.0, 0.7f);
    const auto loading = [] (const Project& project) -> std::optional<RenderMix>
    {
        AudioPool pool;
        for (const auto& track : project.tracks)
            for (const auto& clip : track.clips)
                if (juce::String error; const auto data = pool.loadFile (clip.file, kRate, error))
                    pool.put (data);
        return buildMix (project, pool, kRate);
    };
    const auto two = AutoMix::listen (duo, kRate, loading, go);
    CHECK (two.size() == 2);
    AutoMix::apply (duo, two);
    const auto level = [&] (int id)
    {
        auto one = isolateTrack (duo, id);
        ExportSettings settings { folder.getChildFile ("one.wav"), 0.0, 6.0 };
        return exportMix (*loading (one), kRate, settings, go).loudness;
    };
    const auto voice = level (singer), strings = level (guitar);
    std::cout << "    singer " << voice << ", guitar " << strings << " LUFS\n";
    CHECK (voice > strings + 3.0f && voice < strings + 9.0f && near (duo.findTrack (singer)->pan, 0.0, 1e-6) && std::abs (duo.findTrack (guitar)->pan) > 0.1f);
}

/** Plays C from the second octave to the sixth, a second and a half each, on every instrument, and writes them to a folder. For checking tuning. */
void playSounds (const juce::File& folder)
{
    folder.createDirectory();
    eachDevice ([] (const DeviceInfo& info) { return info.kind == DeviceKind::instrument; }, [&] (const DeviceInfo& info)
    {
        Project one;
        const int id = one.addTrack().id;
        one.addDevice (id, info.id);
        auto& device = one.findTrack (id)->devices.front();
        std::fill (device.steps.begin(), device.steps.end(), 0);
        const int clip = one.addNoteClip (id, 0.0, 10.0);
        for (int octave = 0; octave < 5; ++octave)
            one.findClip (clip)->notes.push_back ({ octave * 4.0, 3.0, 36 + 12 * octave, 0.8f });
        render (one, { 0.0, 10.0 }, folder.getChildFile (info.id + ".wav"));
    });
}
