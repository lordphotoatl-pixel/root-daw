#include "Project.h"
#include "devices/Plugins.h"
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
    if (const auto* track = findTrack (trackId); (track == nullptr || track->isGroup) && info->kind != DeviceKind::effect)
        return 0;   // no notes reach the master or a group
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

Track& Project::addGroup (const juce::String& groupName)
{
    const auto groups = std::count_if (tracks.begin(), tracks.end(), [] (const Track& t) { return t.isGroup; });
    auto& group = addTrack (groupName.isNotEmpty() ? groupName : "Group " + juce::String ((int) groups + 1));
    group.isGroup = true;
    return group;
}

int Project::duplicateTrack (int trackId)
{
    const auto found = std::find_if (tracks.begin(), tracks.end(), [trackId] (const Track& t) { return t.id == trackId; });
    if (found == tracks.end())
        return 0;
    auto copy = *found;
    copy.id = nextId++;
    copy.name += " copy";
    copy.armed = copy.monitor = false;
    for (auto* list : { &copy.clips, &copy.takes })
        for (auto& clip : *list)
            clip.id = nextId++;
    for (auto& device : copy.devices)
    {
        const int old = std::exchange (device.id, nextId++);
        for (auto& lane : copy.automation)
            if (lane.control.kind == Control::Kind::device && lane.control.id == old)
                lane.control.id = device.id;
    }
    const int id = copy.id;
    tracks.insert (found + 1, std::move (copy));
    return id;
}

Vca& Project::addVca (const juce::String& vcaName)
{
    vcas.push_back ({ nextId++, vcaName.isNotEmpty() ? vcaName : "VCA " + juce::String (vcas.size() + 1) });
    return vcas.back();
}

Vca* Project::findVca (int vcaId)
{
    const auto found = std::find_if (vcas.begin(), vcas.end(), [vcaId] (const Vca& v) { return v.id == vcaId; });
    return found != vcas.end() ? &*found : nullptr;
}

const Vca* Project::findVca (int vcaId) const    { return const_cast<Project*> (this)->findVca (vcaId); }

float Project::getVcaGain (const Track& track) const
{
    const auto* vca = findVca (track.vca);
    return vca != nullptr ? Control::gainOf (vca->gainDb) : 1.0f;
}

//==============================================================================
AudioGraph Project::makeGraph (const std::function<int (const DeviceState&)>& latencyOf) const
{
    AudioGraph graph;
    const auto latencies = [&] (const std::vector<DeviceState>& chain)
    {
        std::vector<int> list;
        for (const auto& device : chain)
            list.push_back (latencyOf ? latencyOf (device) : 0);
        return list;
    };
    for (const auto& track : tracks)
        graph.addChannel (track.id, latencies (track.devices));
    graph.setMixBusInserts (latencies (masterDevices));
    const auto listen = [&] (const std::vector<DeviceState>& chain, int to)
    {
        for (size_t i = 0; i < chain.size(); ++i)
            if (chain[i].sidechain != 0)
                graph.connect ({ chain[i].sidechain, to, (int) i });
    };
    for (const auto& track : tracks)
    {
        if (track.output >= 0)
            graph.connect ({ track.id, track.output });
        for (const auto& send : track.sends)
            if (send.target > 0)
                graph.connect ({ track.id, send.target });
        listen (track.devices, track.id);
    }
    listen (masterDevices, AudioGraph::kMixBus);
    return graph;
}

bool Project::canRoute (int from, int to) const
{
    if (to == 0 || DirectOut::is (to))
        return findTrack (from) != nullptr;
    const auto* target = findTrack (to);
    return target != nullptr && target->isGroup && makeGraph().canConnect (from, to);
}

bool Project::canListen (int trackId, int to) const
{
    return to == kMaster ? findTrack (trackId) != nullptr : makeGraph().canConnect (trackId, to);
}

int Project::findOwner (int deviceId) const
{
    const auto holds = [deviceId] (const std::vector<DeviceState>& chain) { return std::any_of (chain.begin(), chain.end(), [deviceId] (const DeviceState& d) { return d.id == deviceId; }); };
    for (const auto& track : tracks)
        if (holds (track.devices))
            return track.id;
    return holds (masterDevices) ? kMaster : 0;
}

bool Project::setSidechain (int deviceId, int trackId)
{
    auto* device = findDeviceState (deviceId);
    if (device == nullptr)
        return false;
    const int before = std::exchange (device->sidechain, 0);   // what it listens to now mustn't stand in the way
    if (trackId != 0 && ! canListen (trackId, findOwner (deviceId)))
    {
        device->sidechain = before;
        return false;
    }
    device->sidechain = trackId;
    return true;
}

std::vector<int> Project::getMixOrder() const    { return makeGraph().compile().order; }

//==============================================================================
void AutoLane::simplify (double from, double to, bool steps)
{
    const float tolerance = control.getRange().getLength() * 0.004f;
    const auto first = std::lower_bound (points.begin(), points.end(), from, [] (const AutoPoint& p, double t) { return p.time < t; }) - points.begin();
    const auto last = std::upper_bound (points.begin(), points.end(), to, [] (double t, const AutoPoint& p) { return t < p.time; }) - points.begin() - 1;
    if (last - first < 2)
        return;
    std::vector<bool> keep (points.size(), true);
    if (steps)
        for (auto i = first + 1; i < last; ++i)
            keep[(size_t) i] = std::abs (points[(size_t) i].value - points[(size_t) i - 1].value) > tolerance;
    else
    {
        // Keep the point furthest from a straight line, then look at the two halves the same way.
        std::fill (keep.begin() + first + 1, keep.begin() + last, false);
        std::vector<std::pair<std::ptrdiff_t, std::ptrdiff_t>> spans { { first, last } };
        while (! spans.empty())
        {
            const auto [a, b] = spans.back();
            spans.pop_back();
            float worst = tolerance;
            auto at = a;
            for (auto i = a + 1; i < b; ++i)
            {
                const auto &p = points[(size_t) a], &q = points[(size_t) b], &x = points[(size_t) i];
                const float line = p.value + (q.value - p.value) * (float) ((x.time - p.time) / juce::jmax (1.0e-9, q.time - p.time));
                if (std::abs (x.value - line) > worst)
                {
                    worst = std::abs (x.value - line);
                    at = i;
                }
            }
            if (at != a)
            {
                keep[(size_t) at] = true;
                spans.push_back ({ a, at });
                spans.push_back ({ at, b });
            }
        }
    }
    std::vector<AutoPoint> kept;
    for (size_t i = 0; i < points.size(); ++i)
        if (keep[i])
            kept.push_back (points[i]);
    points = std::move (kept);
}

std::vector<AutoLane>* Project::findAutomation (int trackId)
{
    if (trackId == kMaster)
        return &masterAutomation;
    auto* track = findTrack (trackId);
    return track != nullptr ? &track->automation : nullptr;
}

const std::vector<AutoLane>* Project::findAutomation (int trackId) const
{
    return const_cast<Project*> (this)->findAutomation (trackId);
}

AutoLane* Project::findLane (int trackId, const Control& control)
{
    if (auto* lanes = findAutomation (trackId))
        for (auto& lane : *lanes)
            if (lane.control == control)
                return &lane;
    return nullptr;
}

const AutoLane* Project::findLane (int trackId, const Control& control) const
{
    return const_cast<Project*> (this)->findLane (trackId, control);
}

AutoLane* Project::addLane (int trackId, const Control& control)
{
    if (auto* lane = findLane (trackId, control))
        return lane;
    auto* lanes = findAutomation (trackId);
    if (lanes == nullptr)
        return nullptr;
    lanes->push_back ({ control, true, { { 0.0, control.getRange().clipValue (getValue (trackId, control)) } } });
    return &lanes->back();
}

float Project::getValue (int trackId, const Control& control) const
{
    const auto* track = findTrack (trackId);
    switch (control.kind)
    {
        case Control::Kind::volume: return track != nullptr ? track->gainDb : masterDb;
        case Control::Kind::pan:    return track != nullptr ? track->pan : 0.0f;
        case Control::Kind::send:
        {
            const auto* send = track != nullptr ? track->findSend (control.id) : nullptr;
            return send != nullptr ? send->gainDb : -100.0f;
        }
        case Control::Kind::device:
        {
            const auto* device = findDeviceState (control.id);
            return device != nullptr && juce::isPositiveAndBelow (control.index, (int) device->values.size()) ? device->values[(size_t) control.index] : 0.0f;
        }
    }
    return 0.0f;
}

void Project::setValue (int trackId, const Control& control, float value)
{
    auto* track = findTrack (trackId);
    if (control.isVolume() && value <= Control::kSilentDb)
        value = -100.0f;
    switch (control.kind)
    {
        case Control::Kind::volume: (track != nullptr ? track->gainDb : masterDb) = value; break;
        case Control::Kind::pan:    if (track != nullptr) track->pan = value; break;
        case Control::Kind::send:   if (auto* send = track != nullptr ? track->findSend (control.id) : nullptr) send->gainDb = value; break;
        case Control::Kind::device:
            if (auto* device = findDeviceState (control.id); device != nullptr && juce::isPositiveAndBelow (control.index, (int) device->values.size()))
                device->values[(size_t) control.index] = value;
            break;
    }
}

float Project::getValueAt (int trackId, const Control& control, double time) const
{
    const auto* lane = findLane (trackId, control);
    return lane != nullptr && lane->isActive() ? lane->at (time, isStepped (control)) : getValue (trackId, control);
}

bool Project::isStepped (const Control& control) const
{
    if (control.kind != Control::Kind::device)
        return false;
    const auto* device = findDeviceState (control.id);
    const auto* info = device != nullptr ? findDevice (device->type) : nullptr;
    return info != nullptr && juce::isPositiveAndBelow (control.index, (int) info->params.size()) && info->params[(size_t) control.index].choices > 1;
}

juce::String Project::getControlName (int, const Control& control) const
{
    switch (control.kind)
    {
        case Control::Kind::volume: return "Volume";
        case Control::Kind::pan:    return "Pan";
        case Control::Kind::send:
        {
            const auto* group = findTrack (control.id);
            if (DirectOut::is (control.id))
            {
                const int channel = DirectOut::channelOf (control.id), first = channel >= Outside::kBridge ? channel - Outside::kBridge : channel;
                return (channel >= Outside::kBridge ? "Send to bridge " : "Send to outputs ") + juce::String (first + 1) + "-" + juce::String (first + 2);
            }
            return "Send to " + (group != nullptr ? group->name : juce::String ("nothing"));
        }
        case Control::Kind::device: break;
    }
    const auto* device = findDeviceState (control.id);
    const auto* info = device != nullptr ? findDevice (device->type) : nullptr;
    if (info == nullptr || ! juce::isPositiveAndBelow (control.index, (int) info->params.size()))
        return info != nullptr ? info->name : juce::String ("Knob");
    return info->name + ": " + info->params[(size_t) control.index].label;
}

juce::String Project::getControlText (const Control& control, float value) const
{
    if (control.isVolume())
        return value <= Control::kSilentDb ? "Off" : (value > 0.0f ? "+" : "") + juce::String (value, 1) + " dB";
    if (control.kind == Control::Kind::pan)
    {
        const int amount = juce::roundToInt (std::abs (value) * 100.0f);
        return amount == 0 ? juce::String ("Centre") : juce::String (amount) + (value < 0.0f ? " left" : " right");
    }
    const auto* device = findDeviceState (control.id);
    const auto* info = device != nullptr ? findDevice (device->type) : nullptr;
    if (info != nullptr && juce::isPositiveAndBelow (control.index, (int) info->params.size()) && info->params[(size_t) control.index].text)
        return info->params[(size_t) control.index].text (value);
    return juce::String (juce::roundToInt (value * 100.0f)) + "%";
}

//==============================================================================
int Project::addMarker (double time, const juce::String& markerName)
{
    const int id = nextId++;
    markers.push_back ({ id, juce::jmax (0.0, time), markerName.isNotEmpty() ? markerName : "Marker " + juce::String (markers.size() + 1) });
    sortMarkers();
    return id;
}

void Project::sortMarkers()
{
    std::stable_sort (markers.begin(), markers.end(), [] (const Marker& a, const Marker& b) { return a.time < b.time; });
}

void Project::tidy()
{
    for (auto& track : tracks)
    {
        const auto isGroup = [&] (int id) { const auto* t = findTrack (id); return t != nullptr && t->isGroup && t != &track; };
        if (track.output != 0 && ! isGroup (track.output) && ! DirectOut::is (track.output))
            track.output = 0;
        std::erase_if (track.sends, [&] (const Send& send) { return ! isGroup (send.target) && ! DirectOut::is (send.target); });
        if (track.vca != 0 && findVca (track.vca) == nullptr)
            track.vca = 0;
    }
    // A device can't listen to a track that's gone, or to one that has since been routed through it.
    std::vector<int> listeners;
    const auto collect = [&] (const std::vector<DeviceState>& chain) { for (const auto& d : chain) if (d.sidechain != 0) listeners.push_back (d.id); };
    for (const auto& track : tracks)
        collect (track.devices);
    collect (masterDevices);
    for (const int id : listeners)
        if (! setSidechain (id, findDeviceState (id)->sidechain))
            findDeviceState (id)->sidechain = 0;

    const auto clear = [this] (const Track* track, const std::vector<DeviceState>& chain, std::vector<AutoLane>& lanes)
    {
        std::erase_if (lanes, [&] (const AutoLane& lane)
        {
            if (lane.control.kind == Control::Kind::send)
                return track == nullptr || track->findSend (lane.control.id) == nullptr;
            return lane.control.kind == Control::Kind::device && std::none_of (chain.begin(), chain.end(), [&] (const DeviceState& d) { return d.id == lane.control.id; });
        });
    };
    for (auto& track : tracks)
        if (! track.automation.empty())
            clear (&track, track.devices, track.automation);
    clear (nullptr, masterDevices, masterAutomation);
}

//==============================================================================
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
    for (auto& marker : markers)
        marker.time *= stretch;
    for (auto& track : tracks)
    {
        if (track.hasInstrument())   // its moves belong to its notes. On recordings they stay with the recording.
            for (auto& lane : track.automation)
                for (auto& point : lane.points)
                    point.time *= stretch;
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
    if (track == nullptr || track->isGroup)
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
juce::var devicesToVar (const std::vector<DeviceState>& devices)
{
    juce::Array<juce::var> list;
    for (const auto& device : devices)
    {
        const auto* info = findDevice (device.type);
        if (info == nullptr)
            continue;
        auto* d = new juce::DynamicObject();
        d->setProperty ("type", device.type);
        if (info->plugin)
        {
            d->setProperty ("plugin", device.plugin);
            d->setProperty ("instrument", info->kind == DeviceKind::instrument);
            d->setProperty ("state", device.pluginState);
            d->setProperty ("separate", device.separate);
        }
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
        if (std::abs (device.inDb) > 1.0e-6f)            d->setProperty ("inDb", device.inDb);
        if (std::abs (device.blend - 1.0f) > 1.0e-6f)    d->setProperty ("blend", device.blend);
        if (std::abs (device.width - 1.0f) > 1.0e-6f)    d->setProperty ("width", device.width);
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

static juce::var lanesToVar (const Project& project, const std::vector<AutoLane>& lanes, const std::vector<DeviceState>& chain)
{
    // Ids are given out afresh when a project opens, so tracks and devices are named by their place.
    juce::Array<juce::var> list;
    for (const auto& lane : lanes)
    {
        auto* l = new juce::DynamicObject();
        const juce::var item (l);
        const auto& control = lane.control;
        if (control.kind == Control::Kind::device)
        {
            // Machines that can't be saved are left out, so count only the others.
            int place = 0;
            const DeviceInfo* info = nullptr;
            for (const auto& device : chain)
            {
                info = findDevice (device.type);
                if (device.id == control.id)
                    break;
                place += info != nullptr ? 1 : 0;
            }
            const bool known = info != nullptr && juce::isPositiveAndBelow (control.index, (int) info->params.size());
            if (info == nullptr || ! (known || info->plugin))
                continue;
            l->setProperty ("device", place);
            if (known)
                l->setProperty ("param", info->params[(size_t) control.index].id);
            if (info->plugin)
                l->setProperty ("index", control.index);   // for when the plugin isn't here to ask
        }
        else if (control.kind == Control::Kind::send)
        {
            const auto group = std::find_if (project.tracks.begin(), project.tracks.end(), [&] (const Track& t) { return t.id == control.id; });
            if (DirectOut::is (control.id))
                l->setProperty ("sendOut", DirectOut::channelOf (control.id));
            else
                l->setProperty ("send", (int) (group - project.tracks.begin()));
        }
        else
            l->setProperty ("control", control.kind == Control::Kind::pan ? "pan" : "volume");
        l->setProperty ("on", lane.on);
        juce::Array<juce::var> points;
        for (const auto& point : lane.points)
            points.add (juce::Array<juce::var> { point.time, point.value });
        l->setProperty ("points", points);
        list.add (item);
    }
    return list;
}

/** Which device listens to which track, both by their place. */
static juce::var sidechainsToVar (const Project& project, const std::vector<DeviceState>& chain)
{
    juce::Array<juce::var> list;
    int place = 0;
    for (const auto& device : chain)
    {
        if (findDevice (device.type) == nullptr)
            continue;   // it isn't saved either
        for (size_t i = 0; i < project.tracks.size() && device.sidechain != 0; ++i)
            if (project.tracks[i].id == device.sidechain)
            {
                auto* s = new juce::DynamicObject();
                s->setProperty ("device", place);
                s->setProperty ("from", (int) i);
                list.add (juce::var (s));
            }
        ++place;
    }
    return list;
}

juce::String Project::toJson (const juce::File& folder) const
{
    auto* top = new juce::DynamicObject();
    const juce::var document (top);
    top->setProperty ("format", "root-project");
    top->setProperty ("version", kVersion);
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
    if (reference != juce::File())
        top->setProperty ("reference", reference.isAChildOf (folder) ? reference.getRelativePathFrom (folder).replaceCharacter ('\\', '/') : reference.getFullPathName());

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
        t->setProperty ("soloSafe", track.soloSafe);
        for (size_t i = 0; i < vcas.size(); ++i)
            if (vcas[i].id == track.vca)
                t->setProperty ("vca", (int) i);
        t->setProperty ("input", track.input);
        t->setProperty ("stereoInput", track.stereoInput);
        // Arm and monitor are left out on purpose: a project never opens ready to record or feed back.

        t->setProperty ("clips", clipsToVar (track.clips, folder));
        if (! track.takes.empty())
            t->setProperty ("takes", clipsToVar (track.takes, folder));
        t->setProperty ("devices", devicesToVar (track.devices));
        const auto placeOf = [this] (int id)
        {
            for (size_t i = 0; i < tracks.size(); ++i)
                if (tracks[i].id == id)
                    return (int) i;
            return -1;
        };
        if (track.isGroup)
            t->setProperty ("group", true);
        if (const int output = placeOf (track.output); output >= 0)
            t->setProperty ("output", output);
        else if (DirectOut::is (track.output))
            t->setProperty ("directOut", DirectOut::channelOf (track.output));
        if (const auto keys = sidechainsToVar (*this, track.devices); keys.size() > 0)
            t->setProperty ("sidechains", keys);
        if (! track.sends.empty())
        {
            juce::Array<juce::var> sends;
            for (const auto& send : track.sends)
                if (const int target = placeOf (send.target); target >= 0 || DirectOut::is (send.target))
                {
                    auto* s = new juce::DynamicObject();
                    if (target >= 0)
                        s->setProperty ("to", target);
                    else
                        s->setProperty ("directOut", DirectOut::channelOf (send.target));
                    s->setProperty ("gainDb", send.gainDb);
                    s->setProperty ("beforeFader", send.beforeFader);
                    sends.add (juce::var (s));
                }
            t->setProperty ("sends", sends);
        }
        if (! track.automation.empty())
            t->setProperty ("automation", lanesToVar (*this, track.automation, track.devices));
        trackList.add (juce::var (t));
    }
    top->setProperty ("tracks", trackList);
    top->setProperty ("masterDevices", devicesToVar (masterDevices));
    if (const auto keys = sidechainsToVar (*this, masterDevices); keys.size() > 0)
        top->setProperty ("masterSidechains", keys);
    if (! vcas.empty())
    {
        juce::Array<juce::var> list;
        for (const auto& vca : vcas)
        {
            auto* v = new juce::DynamicObject();
            v->setProperty ("name", vca.name);
            v->setProperty ("gainDb", vca.gainDb);
            v->setProperty ("mute", vca.mute);
            v->setProperty ("solo", vca.solo);
            list.add (juce::var (v));
        }
        top->setProperty ("vcas", list);
    }
    if (! masterAutomation.empty())
        top->setProperty ("masterAutomation", lanesToVar (*this, masterAutomation, masterDevices));
    if (! markers.empty())
    {
        juce::Array<juce::var> list;
        for (const auto& marker : markers)
        {
            auto* m = new juce::DynamicObject();
            m->setProperty ("time", marker.time);
            m->setProperty ("name", marker.name);
            list.add (juce::var (m));
        }
        top->setProperty ("markers", list);
    }
    return juce::JSON::toString (document);
}

static double readNumber (const juce::var& object, const char* key, double fallback, double low, double high)
{
    const auto value = object[key];
    if (! (value.isDouble() || value.isInt() || value.isInt64()) || ! std::isfinite ((double) value))
        return fallback;
    return juce::jlimit (low, high, (double) value);
}

std::optional<DeviceState> deviceFromVar (const juce::var& d)
{
    const auto type = d["type"].toString();
    const auto* info = findDevice (type);
    if (info == nullptr)
        info = PluginStore::get().expect (type, d["plugin"].toString(), d["instrument"]);   // null for anything but a plugin
    if (info == nullptr)
        return {};
    auto device = makeDeviceState (*info);
    for (size_t p = 0; p < info->params.size() && p < device.values.size(); ++p)
        device.values[p] = (float) readNumber (d["values"], info->params[p].id.toRawUTF8(), info->params[p].initial, 0.0, 1.0);
    for (int s = 0; s < juce::jmin ((int) device.steps.size(), d["steps"].size()); ++s)
        device.steps[(size_t) s] = juce::jlimit (0, info->stepNames.size(), (int) d["steps"][s]);
    device.trimDb = (float) readNumber (d, "trimDb", 0.0, -24.0, 24.0);
    device.inDb = (float) readNumber (d, "inDb", 0.0, -24.0, 24.0);
    device.blend = (float) readNumber (d, "blend", 1.0, 0.0, 1.0);
    device.width = (float) readNumber (d, "width", 1.0, 0.0, 2.0);
    device.bypass = d["bypass"];
    device.pluginState = d["state"].toString();
    device.separate = ! d.hasProperty ("separate") || (bool) d["separate"];
    return device;
}

/** Returns the ids of the chain as it was in the file, with 0 where a machine couldn't be read. */
static std::vector<int> readDevices (Project& project, const juce::var& list, int trackId)
{
    std::vector<int> ids;
    auto& chain = *project.findChain (trackId);
    const auto* track = project.findTrack (trackId);
    for (int i = 0; i < list.size(); ++i)
    {
        ids.push_back (0);
        auto device = deviceFromVar (list[i]);
        if (! device.has_value() || (int) chain.size() >= Project::kMaxDevices
             || (findDevice (device->type)->kind != DeviceKind::effect && (track == nullptr || track->isGroup)))
            continue;
        ids.back() = device->id = project.nextId++;
        chain.push_back (std::move (*device));   // exactly where it was saved, whatever the order
    }
    return ids;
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

static void readLanes (Project& project, const juce::var& list, int trackId, const std::vector<int>& deviceIds)
{
    for (int i = 0; i < list.size(); ++i)
    {
        const auto& l = list[i];
        Control control;
        if (l.hasProperty ("device"))
        {
            const int place = l["device"];
            const auto* device = juce::isPositiveAndBelow (place, (int) deviceIds.size()) ? project.findDeviceState (deviceIds[(size_t) place]) : nullptr;
            const auto* info = device != nullptr ? findDevice (device->type) : nullptr;
            int index = info != nullptr ? info->findParam (l["param"].toString()) : -1;
            if (index < 0 && info != nullptr && info->plugin && info->params.empty())
                index = juce::jlimit (-1, 100000, l.hasProperty ("index") ? (int) l["index"] : -1);
            if (index < 0)
                continue;
            control = Control::device (device->id, index);
        }
        else if (l.hasProperty ("send"))
        {
            const int place = l["send"];
            if (! juce::isPositiveAndBelow (place, (int) project.tracks.size()))
                continue;
            control = Control::send (project.tracks[(size_t) place].id);
        }
        else if (l.hasProperty ("sendOut"))
            control = Control::send (DirectOut::to ((int) l["sendOut"]));
        else if (l["control"].toString() == "pan" && trackId != Project::kMaster)
            control = Control::pan();
        else if (l["control"].toString() != "volume")
            continue;

        AutoLane lane { control, ! l.hasProperty ("on") || (bool) l["on"], {} };
        const auto range = control.getRange();
        double last = -1.0;
        for (int k = 0; k < l["points"].size(); ++k)
        {
            const auto& p = l["points"][k];
            const double time = p[0];
            const float value = p[1];
            if (p.size() != 2 || ! (time > last && time < longest) || ! std::isfinite (value))
                continue;
            lane.points.push_back ({ juce::jmax (0.0, time), range.clipValue (value) });
            last = time;
        }
        if (auto* lanes = project.findAutomation (trackId); lanes != nullptr && project.findLane (trackId, control) == nullptr)
            lanes->push_back (std::move (lane));
    }
}

juce::Result Project::fromJson (const juce::String& text, const juce::File& folder, Project& result)
{
    juce::var document;
    if (juce::JSON::parse (text, document).failed() || document["format"].toString() != "root-project")
        return juce::Result::fail ("This is not a Root project, or the file is damaged.");
    if ((int) document["version"] > kVersion)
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
    if (const auto path = document["reference"].toString(); path.isNotEmpty())
        project.reference = folder.getChildFile (path);

    for (int i = 0; i < document["vcas"].size(); ++i)
    {
        const auto& v = document["vcas"][i];
        auto& vca = project.addVca (v["name"].toString());
        vca.gainDb = (float) readNumber (v, "gainDb", 0.0, -100.0, 12.0);
        vca.mute = v["mute"];
        vca.solo = v["solo"];
    }

    const auto readSidechains = [&project] (const juce::var& list, const std::vector<int>& deviceIds)
    {
        for (int i = 0; i < list.size(); ++i)
            if (const int device = list[i]["device"], from = list[i]["from"];
                juce::isPositiveAndBelow (device, (int) deviceIds.size()) && juce::isPositiveAndBelow (from, (int) project.tracks.size()))
                project.setSidechain (deviceIds[(size_t) device], project.tracks[(size_t) from].id);
    };

    std::vector<std::vector<int>> chains;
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
            track.input  = (int) readNumber (t, "input", 0, 0, Track::kMixInput);
            track.soloSafe = t["soloSafe"];
            if (const int vca = (int) readNumber (t, "vca", -1, -1, 1.0e6); juce::isPositiveAndBelow (vca, (int) project.vcas.size()))
                track.vca = project.vcas[(size_t) vca].id;
            track.stereoInput = t["stereoInput"];

            track.clips = readClips (project, t["clips"], folder);
            track.takes = readClips (project, t["takes"], folder);
            track.isGroup = t["group"];
            chains.push_back (readDevices (project, t["devices"], track.id));
        }

        // Once every track is there, connect them. canRoute keeps a damaged file from making a circle.
        for (int i = 0; i < trackList->size(); ++i)
        {
            const auto& t = trackList->getReference (i);
            auto& track = project.tracks[(size_t) i];
            const auto idAt = [&] (const juce::var& place) { return place.isInt() && juce::isPositiveAndBelow ((int) place, (int) project.tracks.size()) ? project.tracks[(size_t) (int) place].id : 0; };
            if (const int output = idAt (t["output"]); output != 0 && project.canRoute (track.id, output))
                track.output = output;
            else if (const int direct = DirectOut::to ((int) readNumber (t, "directOut", -1, -1, 1.0e6)); DirectOut::is (direct))
                track.output = direct;
            for (int s = 0; s < t["sends"].size(); ++s)
            {
                const auto& send = t["sends"][s];
                if (const int target = send.hasProperty ("directOut") ? DirectOut::to ((int) readNumber (send, "directOut", -1, -1, 1.0e6)) : idAt (send["to"]); target != 0 && track.findSend (target) == nullptr && project.canRoute (track.id, target))
                    track.sends.push_back ({ target, (float) readNumber (send, "gainDb", -12.0, -100.0, 12.0), send["beforeFader"] });
            }
            readLanes (project, t["automation"], track.id, chains[(size_t) i]);
        }
        for (int i = 0; i < trackList->size(); ++i)
            readSidechains (trackList->getReference (i)["sidechains"], chains[(size_t) i]);
    }

    const auto masterIds = readDevices (project, document["masterDevices"], kMaster);
    readLanes (project, document["masterAutomation"], kMaster, masterIds);
    readSidechains (document["masterSidechains"], masterIds);
    for (int i = 0; i < document["markers"].size(); ++i)
    {
        const auto& marker = document["markers"][i];
        project.addMarker (readNumber (marker, "time", 0.0, 0.0, longest), marker["name"].toString());
    }
    project.tidy();

    result = std::move (project);
    return juce::Result::ok();
}

} // namespace root
