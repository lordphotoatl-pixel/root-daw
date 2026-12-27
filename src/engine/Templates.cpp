#include "Templates.h"
#include "RootData.h"
#include "Session.h"
#include "devices/Scales.h"

namespace root::Templates
{

//==============================================================================
// The ones that come with Root are written down in assets/data/templates.json, the way a drummer would: a character per step for
// rhythms, and steps of the scale for tunes. This turns them into songs.

static const juce::var& getBook()
{
    static const juce::var book = juce::JSON::parse (juce::String::fromUTF8 (RootData::templates_json, RootData::templates_jsonSize));
    return book;
}

const std::vector<TemplateInfo>& getBuiltIn()
{
    static const auto all = []
    {
        std::vector<TemplateInfo> list;
        const auto& songs = getBook()["songs"];
        for (int i = 0; i < songs.size(); ++i)
        {
            const auto& song = songs[i];
            list.push_back ({ song["name"].toString(), song["genre"].toString(), song["blurb"].toString(), song["bpm"], song["key"], song["scale"], i, {} });
        }
        return list;
    }();
    return all;
}

namespace
{
/** A song's sections, a letter and a number of bars each. */
struct Section { juce::juce_wchar kind = 'V'; int bar = 0, bars = 0; };

std::vector<Section> readSections (const juce::String& text)
{
    std::vector<Section> sections;
    int bar = 0;
    for (const auto& word : juce::StringArray::fromTokens (text, false))
    {
        sections.push_back ({ word[0], bar, word.substring (1).getIntValue() });
        bar += sections.back().bars;
    }
    return sections;
}

const char* nameSection (juce::juce_wchar kind)
{
    return kind == 'I' ? "Intro" : kind == 'V' ? "Verse" : kind == 'H' ? "Hook" : kind == 'B' ? "Bridge" : "Outro";
}

/** A run of steps, looped for as long as it's needed. Times are in steps. */
struct Hit { double start = 0.0, length = 1.0; float velocity = 0.8f; std::vector<int> pitches; };
struct Pattern { std::vector<Hit> hits; double steps = 0.0; };

/** X x o , from loud to soft, 2 3 4 for that many quick ones in a step, a dash to hold on, anything else a rest. */
Pattern readRhythm (const juce::String& text)
{
    Pattern pattern;
    for (auto c : text)
    {
        if (c == ' ' || c == '|')
            continue;
        const float loud = c == 'X' ? 1.0f : c == 'x' ? 0.8f : c == 'o' ? 0.6f : c == ',' ? 0.36f : 0.0f;
        if (loud > 0.0f)
            pattern.hits.push_back ({ pattern.steps, 1.0, loud, {} });
        else if (c >= '2' && c <= '6')
            for (int n = 0, count = (int) (c - '0'); n < count; ++n)
                pattern.hits.push_back ({ pattern.steps + (double) n / count, 1.0 / count, 0.5f + 0.25f * (float) n / (float) count, {} });
        else if (c == '-' && ! pattern.hits.empty())
            pattern.hits.back().length += 1.0;
        pattern.steps += 1.0;
    }
    return pattern;
}

/** Where a key of the piano a step of the scale is: 1 is the key itself, # and b move it, ' and _ go an octave up and down. */
int readDegree (juce::String::CharPointerType& p, int root, int scale)
{
    static constexpr int kMajor[] = { 0, 2, 4, 5, 7, 9, 11 }, kMinor[] = { 0, 2, 3, 5, 7, 8, 10 };
    int shift = 0, degree = 0;
    for (; *p == '#' || *p == 'b'; ++p)
        shift += *p == '#' ? 1 : -1;
    for (; *p >= '0' && *p <= '9'; ++p)
        degree = degree * 10 + (int) (*p - '0');
    for (; *p == '\'' || *p == '_'; ++p)
        shift += *p == '_' ? -12 : 12;
    degree = juce::jmax (1, degree) - 1;
    return juce::jlimit (0, 127, root + shift + 12 * (degree / 7) + (scale == 0 ? kMajor : kMinor)[degree % 7]);
}

std::vector<int> readChord (juce::String::CharPointerType& p, int root, int scale)
{
    std::vector<int> pitches { readDegree (p, root, scale) };
    while (*p == '+')
        pitches.push_back (readDegree (++p, root, scale));
    return pitches;
}

/** Words such as 5:2 (the fifth, two steps long), 1+3+5:8 (a chord) or .:4 (a rest). ! is loud and ? is soft. */
Pattern readTune (const juce::String& text, int root, int scale)
{
    Pattern pattern;
    for (const auto& word : juce::StringArray::fromTokens (text.removeCharacters ("|"), false))
    {
        if (word.isEmpty())
            continue;
        auto p = word.getCharPointer();
        Hit hit { pattern.steps, 1.0, 0.75f, {} };
        if (*p == '.')
            ++p;
        else
            hit.pitches = readChord (p, root, scale);
        for (; *p == '!' || *p == '?'; ++p)
            hit.velocity = *p == '!' ? 0.95f : 0.5f;
        if (*p == ':')
            hit.length = juce::jmax (0.25, juce::String (p + 1).getDoubleValue());
        pattern.steps += hit.length;
        if (! hit.pitches.empty())
            pattern.hits.push_back (std::move (hit));
    }
    return pattern;
}

/** Chords, one a bar unless "bars" says otherwise, each played in a rhythm or note by note. */
Pattern readChords (const juce::var& part, const juce::String& chordText, int root, int scale, int div)
{
    std::vector<std::vector<int>> chords;
    for (const auto& word : juce::StringArray::fromTokens (chordText.replaceCharacter ('|', ' '), false))
        if (word.isNotEmpty())
        {
            auto p = word.getCharPointer();
            chords.push_back (readChord (p, root, scale));
        }
    const double each = (double) part.getProperty ("bars", 1.0) * div;
    Pattern pattern;
    pattern.steps = each * (double) chords.size();
    const auto rhythm = readRhythm (part["rhythm"].toString());
    const auto order = juce::StringArray::fromTokens (part["arp"].toString(), false);
    int turn = 0;
    if (rhythm.steps <= 0.0)
    {
        for (size_t i = 0; i < chords.size(); ++i)
            pattern.hits.push_back ({ each * (double) i, each, 0.7f, chords[i] });
        return pattern;
    }
    for (double from = 0.0; from < pattern.steps; from += rhythm.steps)
        for (auto hit : rhythm.hits)
        {
            hit.start += from;
            if (hit.start >= pattern.steps)
                break;
            const auto& chord = chords[(size_t) (hit.start / each)];
            if (order.isEmpty())
                hit.pitches = chord;
            else
            {
                const int at = order[turn++ % order.size()].getIntValue();
                hit.pitches = { juce::jlimit (0, 127, chord[(size_t) at % chord.size()] + 12 * (at / (int) chord.size())) };
            }
            hit.length = juce::jmin (hit.length, each * (std::floor (hit.start / each) + 1.0) - hit.start);
            pattern.hits.push_back (std::move (hit));
        }
    return pattern;
}

void setValues (DeviceState& device, const juce::var& wanted)
{
    const auto* info = findDevice (device.type);
    if (const auto* object = wanted.getDynamicObject())
        for (const auto& [id, value] : object->getProperties())
            if (id.toString() == "blend")
                device.blend = (float) value;
            else if (const int at = info->findParam (id.toString()); at >= 0)
                device.values[(size_t) at] = juce::jlimit (0.0f, 1.0f, (float) value);
            else
                jassertfalse;
}

void addDevice (Project& project, int track, const juce::String& type, const juce::var& values = {})
{
    if (const int id = project.addDevice (track, type); id != 0)
    {
        auto& device = *project.findDeviceState (id);
        setValues (device, values);
        std::fill (device.steps.begin(), device.steps.end(), 0);    // the notes do the playing, also where there are none
    }
    else
        jassertfalse;
}

/** A little less even than a machine, and the same every time. */
float wander (int n)    { return (float) ((unsigned) (n * 7919 + 13) * 2654435761u >> 20) / 4096.0f - 0.5f; }

struct Writer
{
    Project& project;
    const juce::var& song;
    const std::vector<Section>& sections;
    int div = 16;
    double swing = 0.0;

    /** One pattern from a rhythm, a tune, chords, or several drums at once. */
    Pattern read (const juce::var& part, const juce::var& what, int root) const
    {
        if (const auto* lanes = what.getDynamicObject())    // a whole kit: a rhythm for each key
        {
            std::vector<std::pair<int, Pattern>> all;
            Pattern together;
            for (const auto& [key, rhythm] : lanes->getProperties())
            {
                all.emplace_back (key.toString().getTrailingIntValue(), readRhythm (rhythm.toString()));
                together.steps = juce::jmax (together.steps, all.back().second.steps);
            }
            for (const auto& [pitch, lane] : all)
                for (double from = 0.0; lane.steps > 0.0 && from < together.steps; from += lane.steps)
                    for (auto hit : lane.hits)
                    {
                        hit.start += from;
                        hit.pitches = { pitch };
                        together.hits.push_back (std::move (hit));
                    }
            std::stable_sort (together.hits.begin(), together.hits.end(), [] (const Hit& a, const Hit& b) { return a.start < b.start; });
            return together;
        }
        const auto text = what.toString();
        if (part.hasProperty ("chords"))
            return readChords (part, text, root, project.scale, div);
        if (part.hasProperty ("tune"))
            return readTune (text, root, project.scale);
        auto pattern = readRhythm (text);
        for (auto& hit : pattern.hits)
            hit.pitches = { root };
        return pattern;
    }

    void write (Track& track, const juce::var& part)
    {
        const char* kind = part.hasProperty ("chords") ? "chords" : part.hasProperty ("tune") ? "tune" : "beat";
        const auto* info = track.devices.empty() ? nullptr : findDevice (track.devices.front().type);
        const int octave = part.getProperty ("octave", info != nullptr ? info->octave : 4);
        const bool pitched = kind[0] != 'b';
        const int root = part.hasProperty ("note") ? (int) part["note"] : 12 * (octave + 1) + (pitched ? project.key - (project.key > 6 ? 12 : 0) : 0);
        const auto main = read (part, part[kind], root), hook = part.hasProperty ("hook") ? read (part, part["hook"], root) : main;
        const auto fill = part.hasProperty ("fill") ? read (part, part["fill"], root) : Pattern();
        const auto plays = part.getProperty ("in", "VH").toString();
        const int late = part.getProperty ("late", 0);
        const double quarter = 4.0 / div, length = part.getProperty ("hold", pitched ? 0.97 : 0.8), barSeconds = project.secondsPerBar();
        int count = 0;
        for (const auto& section : sections)
        {
            if (! plays.containsChar (section.kind))
                continue;
            const int from = section.kind == 'V' ? juce::jmin (late, section.bars) : 0, bars = section.bars - from;
            const auto& pattern = section.kind == 'H' ? hook : main;
            if (bars <= 0 || pattern.steps <= 0.0)
                continue;
            Clip clip;
            clip.id = project.nextId++;
            clip.name = track.name + ", " + juce::String (nameSection (section.kind)).toLowerCase();
            clip.isNotes = true;
            clip.start = (section.bar + from) * barSeconds;
            clip.length = bars * barSeconds;
            const double end = bars * div, fillFrom = fill.steps > 0.0 && bars >= 4 ? end - fill.steps : end;
            const auto put = [&] (const Pattern& source, double at, double until)
            {
                for (const auto& hit : source.hits)
                {
                    double start = at + hit.start;
                    if (start >= until)
                        break;
                    const double stays = juce::jmin (hit.length * length, end - start);
                    if (std::abs (std::fmod (start, 2.0) - 1.0) < 0.01)
                        start += swing;
                    for (const int pitch : hit.pitches)
                        clip.notes.push_back ({ start * quarter, juce::jmax (0.02, juce::jmin (stays, end - start) * quarter), pitch,
                                                juce::jlimit (0.05f, 1.0f, hit.velocity * (1.0f + 0.14f * wander (++count))) });
                }
            };
            for (double at = 0.0; at < fillFrom; at += pattern.steps)
                put (pattern, at, fillFrom);
            if (fillFrom < end)
                put (fill, fillFrom, end);
            track.clips.push_back (std::move (clip));
        }
    }
};

/** Three tracks for the singer, tuned to the song's key and ready to record. */
void addVocals (Project& project, const juce::String& style, int room)
{
    const auto& looks = getBook()["vocals"][style.toRawUTF8()];
    const int group = project.addGroup ("Vocals").id;
    project.findTrack (group)->colour = 0xff3fa7a3;
    for (int i = 0; i < looks.size(); ++i)
    {
        const auto& look = looks[i];
        auto& track = project.addTrack (look["name"].toString());
        const int id = track.id;
        track.colour = 0xff3fa7a3;
        track.gainDb = (float) (double) look["db"];
        track.pan = (float) (double) look["pan"];
        track.output = group;
        if (look.hasProperty ("send"))
            track.sends.push_back ({ room, (float) (double) look["send"], false });
        for (int d = 0; d < look["chain"].size(); ++d)
            addDevice (project, id, look["chain"][d][0].toString(), look["chain"][d][1]);
    }
}

/** Machines that keep a singer in tune have to know the key. */
void setTuning (Project& project, std::vector<DeviceState>& chain)
{
    for (auto& device : chain)
        if (device.type == "echo.tune" || device.type == "echo.harmony")
            if (const auto* info = findDevice (device.type))
                for (const auto& [id, value] : { std::pair<const char*, float> { "key", (float) project.key / 11.0f }, { "scale", (float) project.scale / 4.0f } })
                    if (const int at = info->findParam (id); at >= 0)
                        device.values[(size_t) at] = value;
}
} // namespace

Project makeBuiltIn (int number)
{
    const auto& song = getBook()["songs"][number];
    Project project;
    project.name = song["name"].toString();
    project.bpm = song["bpm"];
    project.key = song["key"];
    project.scale = song["scale"];
    const auto sections = readSections (song.getProperty ("form", "I4 V16 H8 V16 H8 O4").toString());
    for (const auto& section : sections)
        project.addMarker (section.bar * project.secondsPerBar(), nameSection (section.kind));
    for (const auto& section : sections)
        if (section.kind == 'H')
        {
            project.loopStart = section.bar * project.secondsPerBar();
            project.loopEnd = (section.bar + section.bars) * project.secondsPerBar();
            break;
        }

    // The groups go in first so everything can be sent to them, and are moved below their tracks at the end.
    const int drums = project.addGroup ("Drums").id, room = project.addGroup ("Room").id;
    project.findTrack (drums)->colour = 0xffee8a35;
    project.findTrack (room)->colour = 0xff9367d6;
    const auto& hall = song.hasProperty ("room") ? song["room"] : getBook()["room"];
    addDevice (project, room, hall[0].toString(), hall[1]);
    for (int i = 0; i < song["drumChain"].size(); ++i)
        addDevice (project, drums, song["drumChain"][i][0].toString(), song["drumChain"][i][1]);

    static constexpr juce::uint32 kPartColours[] { 0xffe5534b, 0xffe2b93b, 0xff57b560, 0xff4a8fe0, 0xffdc6aa0, 0xff9367d6 };
    int music = 0;
    const auto& parts = song["parts"];
    for (int i = 0; i < parts.size(); ++i)
    {
        const auto& part = parts[i];
        const auto& sound = part["sound"].isString() ? getBook()["sounds"][part["sound"].toString().toRawUTF8()] : part["sound"];
        const bool isDrum = part["drums"];
        const int id = project.addTrack (part["name"].toString()).id;
        for (int d = 0; d < sound.size(); ++d)
            addDevice (project, id, sound[d][0].toString(), sound[d][1]);
        auto& track = *project.findTrack (id);
        track.colour = isDrum ? 0xffee8a35 : kPartColours[(size_t) music++ % std::size (kPartColours)];
        track.gainDb = (float) (double) part["db"];
        track.pan = (float) (double) part["pan"];
        if (isDrum)
            track.output = drums;
        if (part.hasProperty ("send"))
            track.sends.push_back ({ room, (float) (double) part["send"], false });
        Writer writer { project, song, sections, part.getProperty ("div", song.getProperty ("div", 16)), song.getProperty ("swing", 0.0) };
        writer.write (track, part);
    }
    addVocals (project, song.getProperty ("vocal", "rap").toString(), room);

    std::stable_sort (project.tracks.begin(), project.tracks.end(), [&] (const Track& a, const Track& b)
    {
        const auto place = [&] (const Track& t) { return t.isGroup ? (t.id == drums ? 1 : t.id == room ? 5 : 4) : t.output == drums ? 0 : t.output == 0 ? 2 : 3; };
        return place (a) < place (b);
    });
    for (auto& track : project.tracks)
        setTuning (project, track.devices);
    return project;
}

//==============================================================================
juce::File getFileFor (const juce::File& folder, const juce::String& name)
{
    const auto safe = juce::File::createLegalFileName (name.trim());
    return folder.getChildFile (safe).getChildFile (safe + ".root");
}

std::vector<TemplateInfo> getAll (const juce::File& folder)
{
    std::vector<TemplateInfo> own;
    const auto add = [&] (const juce::File& file)
    {
        // Only the few lines about the song itself are needed, but they're in among the rest.
        const auto song = juce::JSON::parse (file.loadFileAsString());
        if (! song.isObject())
            return;
        TemplateInfo info { file.getFileNameWithoutExtension(), "Yours", {}, song.getProperty ("bpm", 120.0), juce::jlimit (0, 11, (int) song["key"]), juce::jlimit (0, 4, (int) song["scale"]), -1, file };
        for (const auto& builtIn : getBuiltIn())
            if (builtIn.name.equalsIgnoreCase (info.name))
            {
                info.number = builtIn.number;
                info.blurb = builtIn.blurb;
            }
        own.push_back (std::move (info));
    };
    for (const auto& entry : juce::RangedDirectoryIterator (folder, false, "*", juce::File::findDirectories))
        if (const auto file = entry.getFile().getChildFile (entry.getFile().getFileName() + ".root"); file.existsAsFile())
            add (file);
    for (const auto& entry : juce::RangedDirectoryIterator (folder, false, "*" + juce::String (Session::kTemplateSuffix), juce::File::findFiles))
        if (std::none_of (own.begin(), own.end(), [&] (const TemplateInfo& t) { return t.name.equalsIgnoreCase (entry.getFile().getFileNameWithoutExtension()); }))
            add (entry.getFile());
    std::sort (own.begin(), own.end(), [] (const TemplateInfo& a, const TemplateInfo& b) { return a.name.compareNatural (b.name) < 0; });
    for (const auto& builtIn : getBuiltIn())
        if (std::none_of (own.begin(), own.end(), [&] (const TemplateInfo& t) { return t.number == builtIn.number; }))
            own.push_back (builtIn);
    return own;
}

juce::Result read (const TemplateInfo& info, Project& result)
{
    if (! info.isOwn())
    {
        result = makeBuiltIn (info.number);
        return juce::Result::ok();
    }
    if (! info.file.existsAsFile())
        return juce::Result::fail ("The template " + info.name + " isn't there any more.");
    return Project::fromJson (info.file.loadFileAsString(), info.file.getParentDirectory(), result);
}

//==============================================================================
std::vector<SongPart> getParts (const Project& project)
{
    std::vector<SongPart> parts;
    for (const auto& track : project.tracks)
    {
        if (track.isGroup)
            continue;
        const auto* group = project.findTrack (track.output);
        const auto& face = group != nullptr ? *group : track;
        auto part = group == nullptr ? parts.end() : std::find_if (parts.begin(), parts.end(), [&] (const SongPart& p) { return p.group == group->id; });
        if (part == parts.end())
            part = parts.insert (parts.end(), { face.name, face.colour, {}, group != nullptr ? group->id : 0, false });
        part->tracks.push_back (track.id);
        part->hasMusic = part->hasMusic || ! track.clips.empty();
    }
    return parts;
}

bool playsDrums (const Project& project, const Track& track)
{
    if (const auto* group = project.findTrack (track.output); group != nullptr && group->name.equalsIgnoreCase ("Drums"))
        return true;
    for (const auto& device : track.devices)
        if (const auto* info = findDevice (device.type); info != nullptr && info->kind == DeviceKind::instrument)
            return info->surface == "pads" || info->section == "Drums" || info->section == "Percussion"
                     || info->id == "kiln.clubkick909" || info->id == "kiln.clapstacker" || info->id == "kiln.snapclappop" || info->id == "kiln.percpocket";
    return false;
}

std::set<int> suggestKept (const Project& project)
{
    std::set<int> kept;
    for (const auto& track : project.tracks)
        if (! track.isGroup && ! track.clips.empty() && (track.hasInstrument() || track.takes.empty()))
            kept.insert (track.id);
    return kept;
}

void strip (Project& project, const std::set<int>& kept)
{
    project.reference = juce::File();
    bool any = false;
    for (auto& track : project.tracks)
    {
        track.takes.clear();
        track.mute = track.solo = track.armed = track.monitor = false;
        if (track.isGroup)
            continue;
        if (! kept.contains (track.id))
        {
            track.clips.clear();
            track.automation.clear();
        }
        any = any || ! track.clips.empty();
    }
    if (any)
        return;
    project.markers.clear();
    project.masterAutomation.clear();
    project.loopOn = false;
    for (auto& track : project.tracks)
        track.automation.clear();
}

//==============================================================================
/** How far notes move so that they sit in another key. A minor song fits the major key a minor third above it. */
static int getShift (const Project& from, const Project& to)
{
    if (from.scale == 4 || to.scale == 4)
        return 0;
    const auto home = [] (const Project& p) { return p.key + (p.scale == 0 ? 0 : 3); };
    return ((home (to) - home (from)) % 12 + 18) % 12 - 6;
}

std::vector<int> addParts (Project& to, Project from, const std::vector<juce::String>& names, bool replace)
{
    if (to.getLength() <= 0.0)    // nothing to fit in with yet
    {
        to.setTempo (from.bpm);
        to.key = from.key;
        to.scale = from.scale;
        to.beatsPerBar = from.beatsPerBar;
        to.beatUnit = from.beatUnit;
        to.loopStart = from.loopStart;
        to.loopEnd = from.loopEnd;
        if (to.markers.empty())
            for (const auto& marker : from.markers)
                to.addMarker (marker.time, marker.name);
    }
    from.setTempo (to.bpm);
    const int shift = getShift (from, to);

    std::vector<int> wanted;
    const auto parts = getParts (from);
    for (const auto& part : parts)
        if (std::find (names.begin(), names.end(), part.name) != names.end())
            wanted.insert (wanted.end(), part.tracks.begin(), part.tracks.end());

    size_t place = to.tracks.size();
    if (replace)
        for (const auto& part : getParts (to))
            if (std::find (names.begin(), names.end(), part.name) != names.end())
                for (const int id : part.tracks)
                    if (const auto* track = to.findTrack (id); track->takes.empty())
                    {
                        const auto at = (size_t) (track - to.tracks.data());
                        place = juce::jmin (place, at);
                        to.tracks.erase (to.tracks.begin() + (std::ptrdiff_t) at);
                    }

    // Groups they go through come along, unless the song already has one with that name.
    std::map<int, int> ids { { 0, 0 } };
    std::vector<int> groups;
    const auto need = [&] (int id)
    {
        if (id > 0 && from.findTrack (id) != nullptr && std::find (groups.begin(), groups.end(), id) == groups.end())
            groups.push_back (id);
    };
    for (const int id : wanted)
    {
        const auto& track = *from.findTrack (id);
        need (track.output);
        for (const auto& send : track.sends)
            need (send.target);
    }
    for (size_t i = 0; i < groups.size(); ++i)    // the list grows as groups lead to more groups
    {
        const auto& group = *from.findTrack (groups[i]);
        need (group.output);
        for (const auto& send : group.sends)
            need (send.target);
    }

    std::vector<Track> arriving;
    std::vector<int> added;
    std::map<int, int> machines;
    const auto bring = [&] (int id)
    {
        auto track = *from.findTrack (id);
        track.id = ids[id] = to.nextId++;
        track.vca = 0;
        track.takes.clear();
        track.armed = track.monitor = track.solo = false;
        for (auto& device : track.devices)
            device.id = machines[device.id] = to.nextId++;
        const bool moves = shift != 0 && ! track.isGroup && ! playsDrums (from, track);
        for (auto& clip : track.clips)
        {
            clip.id = to.nextId++;
            if (moves)
                for (auto& note : clip.notes)
                    note.pitch = juce::jlimit (0, 127, note.pitch + shift);
        }
        arriving.push_back (std::move (track));
    };
    for (const int id : wanted)
    {
        bring (id);
        added.push_back (ids[id]);
    }
    const auto loose = arriving.size();
    for (const int id : groups)
    {
        const auto& name = from.findTrack (id)->name;
        const auto same = std::find_if (to.tracks.begin(), to.tracks.end(), [&] (const Track& t) { return t.isGroup && t.name.equalsIgnoreCase (name); });
        if (same != to.tracks.end())
            ids[id] = same->id;
        else
            bring (id);
    }

    const auto mapped = [] (const std::map<int, int>& map, int id) { const auto found = map.find (id); return found != map.end() ? found->second : 0; };
    for (auto& track : arriving)
    {
        if (! DirectOut::is (track.output))
            track.output = mapped (ids, track.output);
        for (auto& send : track.sends)
            if (! DirectOut::is (send.target))
                send.target = mapped (ids, send.target);
        for (auto& device : track.devices)
            device.sidechain = mapped (ids, device.sidechain);
        for (auto& lane : track.automation)
            lane.control.id = lane.control.kind == Control::Kind::device ? mapped (machines, lane.control.id)
                            : lane.control.kind == Control::Kind::send && ! DirectOut::is (lane.control.id) ? mapped (ids, lane.control.id) : lane.control.id;
        setTuning (to, track.devices);
    }
    // Tracks go where the old ones were, or above the first group. New groups go to the bottom.
    if (place == to.tracks.size() || ! replace)
        place = (size_t) (std::find_if (to.tracks.begin(), to.tracks.end(), [] (const Track& t) { return t.isGroup; }) - to.tracks.begin());
    to.tracks.insert (to.tracks.begin() + (std::ptrdiff_t) place, std::make_move_iterator (arriving.begin()), std::make_move_iterator (arriving.begin() + (std::ptrdiff_t) loose));
    to.tracks.insert (to.tracks.end(), std::make_move_iterator (arriving.begin() + (std::ptrdiff_t) loose), std::make_move_iterator (arriving.end()));
    to.tidy();
    return added;
}

} // namespace root::Templates
