#include "Project.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace root
{

static constexpr std::array<juce::uint32, 8> kTrackColours {
    0xffe5534b, 0xffee8a35, 0xffe2b93b, 0xff57b560, 0xff4a8fe0, 0xff9367d6, 0xffdc6aa0, 0xff3fa7a3
};

Track* Project::findTrack (int trackId)
{
    for (auto& track : tracks)
        if (track.id == trackId)
            return &track;
    return nullptr;
}

const Track* Project::findTrack (int trackId) const
{
    return const_cast<Project*> (this)->findTrack (trackId);
}

Clip* Project::findClip (int clipId, Track** owner)
{
    for (auto& track : tracks)
        for (auto& clip : track.clips)
            if (clip.id == clipId)
            {
                if (owner != nullptr)
                    *owner = &track;
                return &clip;
            }
    return nullptr;
}

const Clip* Project::findClip (int clipId) const
{
    return const_cast<Project*> (this)->findClip (clipId);
}

bool Track::hasInstrument() const
{
    return std::any_of (devices.begin(), devices.end(), [] (const DeviceState& device)
    {
        const auto* info = findDevice (device.type);
        return info != nullptr && info->kind == DeviceKind::instrument;
    });
}

std::vector<DeviceState>* Project::findChain (int trackId)
{
    if (trackId == kMaster)
        return &masterDevices;
    auto* track = findTrack (trackId);
    return track != nullptr ? &track->devices : nullptr;
}

const std::vector<DeviceState>* Project::findChain (int trackId) const
{
    return const_cast<Project*> (this)->findChain (trackId);
}

DeviceState* Project::findDeviceState (int deviceId, std::vector<DeviceState>** owner)
{
    const auto search = [&] (std::vector<DeviceState>& chain) -> DeviceState*
    {
        for (auto& device : chain)
            if (device.id == deviceId)
            {
                if (owner != nullptr)
                    *owner = &chain;
                return &device;
            }
        return nullptr;
    };
    if (auto* found = search (masterDevices))
        return found;
    for (auto& track : tracks)
        if (auto* found = search (track.devices))
            return found;
    return nullptr;
}

const DeviceState* Project::findDeviceState (int deviceId) const
{
    return const_cast<Project*> (this)->findDeviceState (deviceId);
}

int Project::addDevice (int trackId, const juce::String& type, int index)
{
    auto* chain = findChain (trackId);
    const auto* info = findDevice (type);
    if (chain == nullptr || info == nullptr || (int) chain->size() >= kMaxDevices)
        return 0;
    if (trackId == kMaster && info->kind != DeviceKind::effect)
        return 0;   // no notes reach the master
    if (index >= (int) chain->size())
    {
        // Added without saying where: notes, then instruments, then effects, so it makes sense straight away.
        const auto order = [] (DeviceKind kind) { return kind == DeviceKind::notes ? 0 : kind == DeviceKind::instrument ? 1 : 2; };
        for (index = (int) chain->size(); index > 0; --index)
            if (const auto* before = findDevice ((*chain)[(size_t) index - 1].type); before == nullptr || order (before->kind) <= order (info->kind))
                break;
    }
    auto device = makeDeviceState (*info);
    device.id = nextId++;
    if (info->module == "echo")   // starts in the song's key
        for (const auto& [param, value, last] : { std::tuple ("key", key, 11), std::tuple ("scale", scale, 4) })
            if (const int knob = info->findParam (param); knob >= 0)
                device.values[(size_t) knob] = (float) value / (float) last;
    const int id = device.id;
    chain->insert (chain->begin() + juce::jlimit (0, (int) chain->size(), index), std::move (device));
    return id;
}

Track& Project::addTrack (const juce::String& trackName)
{
    Track track;
    track.id = nextId++;
    track.name = trackName.isNotEmpty() ? trackName : "Track " + juce::String (tracks.size() + 1);
    track.colour = kTrackColours[tracks.size() % kTrackColours.size()];
    tracks.push_back (std::move (track));
    return tracks.back();
}

void Project::placeClip (Track& track, Clip clip)
{
    clip.start = juce::jmax (0.0, clip.start);
    if (clip.id == 0)
        clip.id = nextId++;

    std::vector<Clip> kept;
    for (auto& other : track.clips)
    {
        if (other.id == clip.id)
            continue;
        if (other.end() <= clip.start || other.start >= clip.end())
        {
            kept.push_back (other);
            continue;
        }

        if (clip.start - other.start >= kMinClip)
        {
            auto before = other;
            before.length = clip.start - other.start;
            before.fadeIn = juce::jmin (before.fadeIn, before.length);
            before.fadeOut = 0.0;
            kept.push_back (before);
        }
        if (other.end() - clip.end() >= kMinClip)
        {
            auto after = other;
            if (clip.start - other.start >= kMinClip)
                after.id = nextId++;
            after.offset += clip.end() - other.start;
            after.length = other.end() - clip.end();
            after.start  = clip.end();
            after.fadeIn = 0.0;
            after.fadeOut = juce::jmin (after.fadeOut, after.length);
            kept.push_back (after);
        }
    }
    kept.push_back (std::move (clip));
    std::sort (kept.begin(), kept.end(), [] (const Clip& a, const Clip& b) { return a.start < b.start; });
    track.clips = std::move (kept);
}

bool Project::removeClip (int clipId)
{
    for (auto& track : tracks)
    {
        const auto before = track.clips.size();
        std::erase_if (track.clips, [clipId] (const Clip& clip) { return clip.id == clipId; });
        if (track.clips.size() != before)
            return true;
    }
    return false;
}

int Project::splitClip (int clipId, double time)
{
    Track* track = nullptr;
    auto* clip = findClip (clipId, &track);
    if (clip == nullptr || time - clip->start < kMinClip || clip->end() - time < kMinClip)
        return 0;

    auto right = *clip;
    right.id = nextId++;
    right.start = time;
    right.offset += time - clip->start;
    right.length = clip->end() - time;
    right.fadeIn = 0.0;
    right.fadeOut = juce::jmin (right.fadeOut, right.length);

    clip->length = time - clip->start;
    clip->fadeOut = 0.0;
    clip->fadeIn = juce::jmin (clip->fadeIn, clip->length);

    const int newId = right.id;
    placeClip (*track, std::move (right));
    return newId;
}

int Project::useTake (int trackId, int takeId, double from, double to)
{
    auto* track = findTrack (trackId);
    if (track == nullptr)
        return 0;
    const auto take = std::find_if (track->takes.begin(), track->takes.end(), [takeId] (const Clip& t) { return t.id == takeId; });
    if (take == track->takes.end())
        return 0;
    auto clip = *take;
    from = juce::jmax (from, take->start);
    to = juce::jmin (to, take->end());
    if (to - from < kMinClip)
        return 0;
    // If that take is already in use here, whatever was done to it, such as tuning, comes along.
    for (const auto& used : track->clips)
        if (! clip.isNotes && used.file == clip.file && std::abs ((used.start - used.offset) - (clip.start - clip.offset)) < 1.0e-4 && used.end() > from && used.start < to)
        {
            clip.tuning = used.tuning;
            clip.gainDb = used.gainDb;
            break;
        }
    clip.offset += from - clip.start;
    clip.start = from;
    clip.length = to - from;

    // Next to more of the same take, it becomes one clip again, so trying things out doesn't leave a trail of cuts.
    const auto carriesOn = [&] (const Clip& used)
    {
        return used.isNotes == clip.isNotes && used.file == clip.file && used.name == clip.name && used.notes == clip.notes && used.tuning == clip.tuning
                && std::abs (used.gainDb - clip.gainDb) < 1.0e-4f && std::abs ((used.start - used.offset) - (clip.start - clip.offset)) < 1.0e-6
                && used.end() > clip.start - 1.0e-6 && used.start < clip.end() + 1.0e-6;
    };
    for (bool grew = true; std::exchange (grew, false);)
        for (const auto& used : track->clips)
            if (carriesOn (used) && (used.start < clip.start - 1.0e-9 || used.end() > clip.end() + 1.0e-9))
            {
                const double start = juce::jmin (clip.start, used.start), end = juce::jmax (clip.end(), used.end());
                if (used.start <= start)
                    clip.fadeIn = used.fadeIn;
                if (used.end() >= end)
                    clip.fadeOut = used.fadeOut;
                clip.offset -= clip.start - start;
                clip.start = start;
                clip.length = end - start;
                clip.id = used.id;
                grew = true;
            }
    if (clip.id == takeId)
        clip.id = nextId++;
    const int id = clip.id;
    placeClip (*track, std::move (clip));
    return id;
}

void Project::setTempo (double newBpm)
{
    const double stretch = bpm / newBpm;
    bpm = newBpm;
    loopStart *= stretch;   // the loop keeps to its bars too
    loopEnd *= stretch;
    for (auto& track : tracks)
    {
        for (auto& take : track.takes)
            if (take.isNotes)
                for (double* time : { &take.start, &take.offset, &take.length })
                    *time *= stretch;
        std::vector<Clip> moved;
        for (auto& clip : track.clips)
            if (clip.isNotes)
            {
                for (double* time : { &clip.start, &clip.offset, &clip.length })
                    *time *= stretch;
                moved.push_back (clip);
            }
        if (moved.size() == track.clips.size())
            track.clips = std::move (moved);
        else
            for (auto& clip : moved)   // moving past recorded audio on the same track must not leave an overlap
                placeClip (track, std::move (clip));
    }
}

int Project::addNoteClip (int trackId, double start, double length)
{
    auto* track = findTrack (trackId);
    if (track == nullptr)
        return 0;
    Clip clip;
    clip.id = nextId++;
    clip.name = track->name;
    clip.isNotes = true;
    clip.start = start;
    clip.length = length;
    const int id = clip.id;
    placeClip (*track, std::move (clip));
    return id;
}

double Project::getLength() const
{
    double length = 0.0;
    for (const auto& track : tracks)
        for (const auto& clip : track.clips)
            length = juce::jmax (length, clip.end());
    return length;
}

//==============================================================================
static juce::var devicesToVar (const std::vector<DeviceState>& devices)
{
    juce::Array<juce::var> list;
    for (const auto& device : devices)
    {
        const auto* info = findDevice (device.type);
        if (info == nullptr)
            continue;
        auto* d = new juce::DynamicObject();
        d->setProperty ("type", device.type);
        auto* values = new juce::DynamicObject();
        for (size_t i = 0; i < info->params.size() && i < device.values.size(); ++i)
            values->setProperty (info->params[i].id, device.values[i]);
        d->setProperty ("values", juce::var (values));
        if (! device.steps.empty())
        {
            juce::Array<juce::var> steps;
            for (const int step : device.steps)
                steps.add (step);
            d->setProperty ("steps", steps);
        }
        d->setProperty ("trimDb", device.trimDb);
        d->setProperty ("bypass", device.bypass);
        list.add (juce::var (d));
    }
    return list;
}

static juce::var clipsToVar (const std::vector<Clip>& clips, const juce::File& folder)
{
    juce::Array<juce::var> list;
    for (const auto& clip : clips)
    {
        auto* c = new juce::DynamicObject();
        c->setProperty ("name", clip.name);
        if (! clip.isNotes)
            c->setProperty ("file", clip.file.isAChildOf (folder)
                                   ? clip.file.getRelativePathFrom (folder).replaceCharacter ('\\', '/')
                                   : clip.file.getFullPathName());
        c->setProperty ("start", clip.start);
        c->setProperty ("offset", clip.offset);
        c->setProperty ("length", clip.length);
        c->setProperty ("fadeIn", clip.fadeIn);
        c->setProperty ("fadeOut", clip.fadeOut);
        c->setProperty ("gainDb", clip.gainDb);
        if (clip.isNotes)
        {
            juce::Array<juce::var> notes;
            for (const auto& note : clip.notes)
                notes.add (juce::Array<juce::var> { note.start, note.length, note.pitch, note.velocity });
            c->setProperty ("notes", notes);
        }
        if (! clip.tuning.empty())
        {
            juce::Array<juce::var> tuning;
            for (const auto& note : clip.tuning)
                tuning.add (juce::Array<juce::var> { note.start, note.length, note.sung, note.target, note.wobble, note.formant });
            c->setProperty ("tuning", tuning);
        }
        list.add (juce::var (c));
    }
    return list;
}

juce::String Project::toJson (const juce::File& folder) const
{
    auto* top = new juce::DynamicObject();
    const juce::var document (top);
    top->setProperty ("format", "root-project");
    top->setProperty ("version", 3);
    top->setProperty ("name", name);
    top->setProperty ("bpm", bpm);
    top->setProperty ("key", key);
    top->setProperty ("scale", scale);
    top->setProperty ("beatsPerBar", beatsPerBar);
    top->setProperty ("beatUnit", beatUnit);
    top->setProperty ("loopOn", loopOn);
    top->setProperty ("loopStart", loopStart);
    top->setProperty ("loopEnd", loopEnd);
    top->setProperty ("masterDb", masterDb);

    juce::Array<juce::var> trackList;
    for (const auto& track : tracks)
    {
        auto* t = new juce::DynamicObject();
        t->setProperty ("name", track.name);
        t->setProperty ("colour", juce::String::toHexString ((int) track.colour));
        t->setProperty ("gainDb", track.gainDb);
        t->setProperty ("pan", track.pan);
        t->setProperty ("mute", track.mute);
        t->setProperty ("solo", track.solo);
        t->setProperty ("input", track.input);
        t->setProperty ("stereoInput", track.stereoInput);
        // Arm and monitor are left out on purpose: a project never opens ready to record or feed back.

        t->setProperty ("clips", clipsToVar (track.clips, folder));
        if (! track.takes.empty())
            t->setProperty ("takes", clipsToVar (track.takes, folder));
        t->setProperty ("devices", devicesToVar (track.devices));
        trackList.add (juce::var (t));
    }
    top->setProperty ("tracks", trackList);
    top->setProperty ("masterDevices", devicesToVar (masterDevices));
    return juce::JSON::toString (document);
}

static double readNumber (const juce::var& object, const char* key, double fallback, double low, double high)
{
    const auto value = object[key];
    if (! (value.isDouble() || value.isInt() || value.isInt64()) || ! std::isfinite ((double) value))
        return fallback;
    return juce::jlimit (low, high, (double) value);
}

static void readDevices (Project& project, const juce::var& list, int trackId)
{
    for (int i = 0; i < list.size(); ++i)
    {
        const auto& d = list[i];
        const auto* info = findDevice (d["type"].toString());
        auto* device = info != nullptr ? project.findDeviceState (project.addDevice (trackId, info->id)) : nullptr;
        if (device == nullptr)
            continue;
        for (size_t p = 0; p < info->params.size(); ++p)
            device->values[p] = (float) readNumber (d["values"], info->params[p].id.toRawUTF8(), info->params[p].initial, 0.0, 1.0);
        for (int s = 0; s < juce::jmin ((int) device->steps.size(), d["steps"].size()); ++s)
            device->steps[(size_t) s] = juce::jlimit (0, info->stepNames.size(), (int) d["steps"][s]);
        device->trimDb = (float) readNumber (d, "trimDb", 0.0, -24.0, 24.0);
        device->bypass = d["bypass"];
    }
}

static constexpr double longest = 24.0 * 3600.0;

static std::vector<Clip> readClips (Project& project, const juce::var& list, const juce::File& folder)
{
    std::vector<Clip> clips;
    for (int i = 0; i < list.size(); ++i)
    {
        const auto& c = list[i];
        Clip clip;
        clip.id      = project.nextId++;
        clip.name    = c["name"].toString();
        clip.file    = folder.getChildFile (c["file"].toString());   // an absolute path stays absolute
        clip.start   = readNumber (c, "start", 0.0, 0.0, longest);
        clip.offset  = readNumber (c, "offset", 0.0, 0.0, longest);
        clip.length  = readNumber (c, "length", 0.0, 0.0, longest);
        clip.fadeIn  = readNumber (c, "fadeIn", 0.0, 0.0, clip.length);
        clip.fadeOut = readNumber (c, "fadeOut", 0.0, 0.0, clip.length);
        clip.gainDb  = (float) readNumber (c, "gainDb", 0.0, -100.0, 24.0);
        if (const auto* notes = c["notes"].getArray())
        {
            clip.isNotes = true;
            clip.file = juce::File();
            for (const auto& n : *notes)
                if (n.size() == 4)
                    clip.notes.push_back ({ juce::jlimit (0.0, 1.0e6, (double) n[0]), juce::jlimit (0.001, 1.0e6, (double) n[1]),
                                            juce::jlimit (0, 127, (int) n[2]), juce::jlimit (0.01f, 1.0f, (float) n[3]) });
        }
        if (const auto* tuning = c["tuning"].getArray(); tuning != nullptr && ! clip.isNotes)
        {
            double last = 0.0;
            for (const auto& n : *tuning)
            {
                if (n.size() != 6)
                    continue;
                TunedNote note { (double) n[0], (double) n[1], (float) n[2], (float) n[3], (float) n[4], (float) n[5] };
                // In order, without overlaps: written so that anything that isn't a number fails too.
                if (! (note.start >= last - 1.0e-6 && note.length > 0.0 && note.end() < longest)
                     || ! (note.sung > 0.0f && note.sung < 128.0f && note.target > 0.0f && note.target < 128.0f && note.wobble >= 0.0f && note.wobble <= 2.0f && std::abs (note.formant) <= 12.0f))
                    continue;
                clip.tuning.push_back (note);
                last = note.end();
            }
        }
        if (clip.length > 0.0 && (clip.isNotes || c["file"].toString().isNotEmpty()))
            clips.push_back (std::move (clip));
    }
    return clips;
}

juce::Result Project::fromJson (const juce::String& text, const juce::File& folder, Project& result)
{
    juce::var document;
    if (juce::JSON::parse (text, document).failed() || document["format"].toString() != "root-project")
        return juce::Result::fail ("This is not a Root project, or the file is damaged.");
    if ((int) document["version"] > 3)
        return juce::Result::fail ("This project was saved by a newer version of Root.");

    Project project;
    project.name        = document["name"].toString();
    project.bpm         = readNumber (document, "bpm", 120.0, 20.0, 400.0);
    project.key         = (int) readNumber (document, "key", 0, 0, 11);
    project.scale       = (int) readNumber (document, "scale", 0, 0, 4);
    project.beatsPerBar = (int) readNumber (document, "beatsPerBar", 4, 1, 32);
    project.beatUnit    = juce::nextPowerOfTwo ((int) readNumber (document, "beatUnit", 4, 1, 32));
    project.loopOn      = document["loopOn"];
    project.loopStart   = readNumber (document, "loopStart", 0.0, 0.0, longest);
    project.loopEnd     = readNumber (document, "loopEnd", 8.0, 0.0, longest);
    project.masterDb    = (float) readNumber (document, "masterDb", 0.0, -100.0, 12.0);

    if (const auto* trackList = document["tracks"].getArray())
    {
        for (const auto& t : *trackList)
        {
            auto& track = project.addTrack (t["name"].toString());
            if (t["colour"].toString().isNotEmpty())
                track.colour = (juce::uint32) t["colour"].toString().getHexValue32() | 0xff000000;
            track.gainDb = (float) readNumber (t, "gainDb", 0.0, -100.0, 12.0);
            track.pan    = (float) readNumber (t, "pan", 0.0, -1.0, 1.0);
            track.mute   = t["mute"];
            track.solo   = t["solo"];
            track.input  = (int) readNumber (t, "input", 0, 0, 255);
            track.stereoInput = t["stereoInput"];

            track.clips = readClips (project, t["clips"], folder);
            track.takes = readClips (project, t["takes"], folder);
            readDevices (project, t["devices"], track.id);
        }
    }

    readDevices (project, document["masterDevices"], kMaster);

    result = std::move (project);
    return juce::Result::ok();
}

} // namespace root
