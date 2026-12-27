#include "Export.h"
#include "Templates.h"
#include "devices/Plugins.h"
#include "devices/RootMachines.h"
#include <cmath>

namespace root
{

static juce::int64 toSamples (double seconds, double rate)    { return (juce::int64) std::llround (seconds * rate); }

static void applySettings (const Project& project, const Track& track, TrackChannel& channel)
{
    const auto* vca = project.findVca (track.vca);
    channel.gain        = juce::Decibels::decibelsToGain (track.gainDb, -99.0f);
    channel.pan         = track.pan;
    channel.vcaGain     = project.getVcaGain (track);
    channel.mute        = track.mute || (vca != nullptr && vca->mute);
    channel.solo        = track.solo || (vca != nullptr && vca->solo);
    channel.soloSafe    = track.soloSafe;
    channel.armed       = track.armed;
    channel.monitor     = track.monitor;
    channel.input       = track.input;
    channel.stereoInput = track.stereoInput;
}

std::shared_ptr<TrackChannel> makeChannel (const Project& project, const Track& track, double rate)
{
    auto channel = std::make_shared<TrackChannel>();
    channel->rms.prepare (rate);
    applySettings (project, track, *channel);
    if (track.isGroup)
        channel->bus = std::make_unique<TrackChannel::Bus>();
    return channel;
}

DeviceNodePtr makeDevice (const DeviceState& state, double sampleRate, bool offline)
{
    const auto* info = findDevice (state.type);
    if (info == nullptr)
        return nullptr;
    auto node = std::make_shared<DeviceNode> (*info, sampleRate, offline, state.separate);
    node->apply (state);
    return node;
}

/** The nodes of a chain, and where each device of the project ended up in it. */
static std::vector<DeviceNodePtr> buildDevices (const std::vector<DeviceState>& chain, const RenderParts& parts, std::map<int, int>& places)
{
    std::vector<DeviceNodePtr> nodes;
    for (const auto& state : chain)
        if (auto node = parts.deviceFor (state))
        {
            places[state.id] = (int) nodes.size();
            nodes.push_back (std::move (node));
        }
    return nodes;
}

/** Fills in the moves of a track or of the master. sendLane is told about each send that moves. */
static void buildLanes (const Project& project, const std::vector<AutoLane>& lanes, double rate, const std::map<int, int>& places,
                        RenderLane& volume, RenderLane* pan, std::vector<RenderLane>& knobs, const std::function<void (int group, RenderLane)>& sendLane)
{
    for (const auto& lane : lanes)
    {
        if (! lane.isActive())
            continue;
        RenderLane out;
        out.steps = project.isStepped (lane.control);
        for (const auto& point : lane.points)
            out.points.push_back ({ toSamples (point.time, rate), point.value });
        switch (lane.control.kind)
        {
            case Control::Kind::volume: volume = std::move (out); break;
            case Control::Kind::pan:    if (pan != nullptr) *pan = std::move (out); break;
            case Control::Kind::send:   if (sendLane) sendLane (lane.control.id, std::move (out)); break;
            case Control::Kind::device:
                if (const auto place = places.find (lane.control.id); place != places.end())
                {
                    out.device = place->second;
                    out.knob = lane.control.index;
                    knobs.push_back (std::move (out));
                }
                break;
        }
    }
}

RenderMaster buildMaster (const Project& project, double rate, const RenderParts& parts)
{
    RenderMaster master;
    std::map<int, int> places;
    master.devices = buildDevices (project.masterDevices, parts, places);
    buildLanes (project, project.masterAutomation, rate, places, master.volume, nullptr, master.knobs, {});
    return master;
}

RenderMix buildMix (const Project& project, const AudioPool& pool, double rate)
{
    const RenderParts parts { [&] (const Track& track) { return makeChannel (project, track, rate); }, [rate] (const DeviceState& state) { return makeDevice (state, rate, true); },
                              [] (int, int) { return std::make_shared<RouteState>(); } };
    auto master = buildMaster (project, rate, parts);
    auto tracks = buildTracks (project, pool, rate, parts, master);
    return { std::move (tracks), std::move (master),
             juce::Decibels::decibelsToGain (project.masterDb, -99.0f), project.bpm, project.beatsPerBar, project.beatUnit };
}

std::vector<RenderTrack> buildTracks (const Project& project, const AudioPool& pool, double rate, const RenderParts& parts, RenderMaster& master)
{
    std::vector<RenderTrack> result;
    const auto order = project.getMixOrder();
    std::map<int, int> placeOf;
    for (size_t i = 0; i < order.size(); ++i)
        placeOf[order[i]] = (int) i;
    for (const int trackId : order)
    {
        const auto& track = *project.findTrack (trackId);
        RenderTrack renderTrack;
        renderTrack.channel = parts.channelFor (track);
        std::map<int, int> places;
        renderTrack.devices = buildDevices (track.devices, parts, places);

        const auto addRoute = [&] (int target, float gain, bool beforeFader)
        {
            RenderRoute route;
            route.target = DirectOut::is (target) ? RenderRoute::kOutside - Outside::slotOf (DirectOut::channelOf (target)) : target != 0 ? placeOf[target] : RenderRoute::kMaster;
            route.state = parts.routeFor (track.id, target);
            route.state->gain = gain;
            route.state->beforeFader = beforeFader;
            renderTrack.routes.push_back (std::move (route));
        };
        addRoute (track.output, 1.0f, false);
        for (const auto& send : track.sends)
            if (send.target != track.output)
                addRoute (send.target, Control::gainOf (send.gainDb), send.beforeFader);
        buildLanes (project, track.automation, rate, places, renderTrack.volume, &renderTrack.pan, renderTrack.knobs, [&] (int group, RenderLane lane)
        {
            for (size_t i = 0, r = 1; i < track.sends.size(); ++i)
                if (track.sends[i].target != track.output)
                    if (auto& route = renderTrack.routes[r++]; track.sends[i].target == group)
                        route.gain = std::move (lane);
        });

        // True where one clip carries straight on from another, as after a split. No fade is needed there.
        const auto continues = [&] (const Clip& first, const Clip& second)
        {
            return first.file == second.file
                    && std::abs (first.end() - second.start) < 1.0e-6
                    && std::abs (first.offset + first.length - second.offset) < 1.0e-6;
        };

        renderTrack.usesNotes = std::any_of (renderTrack.devices.begin(), renderTrack.devices.end(), [] (const auto& node) { return node->kind != DeviceKind::effect; });

        for (size_t i = 0; i < track.clips.size(); ++i)
        {
            const auto& clip = track.clips[i];
            if (clip.isNotes)
            {
                const double beat = 60.0 / project.bpm, origin = clip.start - clip.offset;
                for (const auto& note : clip.notes)
                {
                    const double start = origin + note.start * beat, end = juce::jmin (clip.end(), start + note.length * beat);
                    if (start >= clip.start - 1.0e-6 && start < clip.end() - 1.0e-6)
                        renderTrack.notes.push_back ({ toSamples (start, rate), juce::jmax (toSamples (start, rate) + 1, toSamples (end, rate)), note.pitch, note.velocity });
                }
                continue;
            }
            auto data = clip.isTuned() ? pool.getTuned (clip.id) : nullptr;
            if (data == nullptr || data->file != clip.file)
                data = pool.get (clip.file);
            if (data == nullptr || std::abs (data->sampleRate - rate) > 0.01)
                continue;

            RenderClip out;
            out.data    = data;
            out.start   = toSamples (clip.start, rate);
            out.length  = toSamples (clip.end(), rate) - out.start;
            out.offset  = toSamples (clip.offset, rate);
            out.gain    = juce::Decibels::decibelsToGain (clip.gainDb, -99.0f);
            out.fadeIn  = toSamples (clip.fadeIn, rate);
            out.fadeOut = toSamples (clip.fadeOut, rate);

            // A 2 ms fade hides the click where a clip was cut in the middle of a sound.
            const auto declick = juce::jmin (toSamples (0.002, rate), out.length / 2);
            const bool joinsPrevious = i > 0 && continues (track.clips[i - 1], clip);
            const bool joinsNext = i + 1 < track.clips.size() && continues (clip, track.clips[i + 1]);
            const bool cutStart = out.offset > 0;
            const bool cutEnd = out.offset + out.length < data->buffer.getNumSamples() - 1;
            if (cutStart && ! joinsPrevious)  out.fadeIn  = juce::jmax (out.fadeIn, declick);
            if (cutEnd && ! joinsNext)        out.fadeOut = juce::jmax (out.fadeOut, declick);
            // Where two different recordings meet, they cross over for 10 ms instead of dipping to silence.
            if (! renderTrack.clips.empty() && clip.fadeIn <= 0.0 && ! joinsPrevious && i > 0 && track.clips[i - 1].fadeOut <= 0.0
                 && std::abs (track.clips[i - 1].end() - clip.start) < 1.0e-6 && ! track.clips[i - 1].isNotes)
            {
                // Each lends what it has beyond the cut. One that has nothing there leaves it to the other.
                auto& last = renderTrack.clips.back();
                const auto room = juce::jmin (last.length, out.length) / 2;
                const auto most = juce::jmin (toSamples (0.005, rate), room);
                auto tail = juce::jmin (most, last.data->buffer.getNumSamples() - last.offset - last.length), lead = juce::jmin (most, out.offset);
                if (lead <= 0)
                    tail = juce::jmin (most * 2, room, last.data->buffer.getNumSamples() - last.offset - last.length);
                else if (tail <= 0)
                    lead = juce::jmin (most * 2, room, out.offset);
                if (tail > 0)
                {
                    last.length += tail;
                    last.fadeOut = tail + juce::jmax ((juce::int64) 0, lead);
                }
                else if (lead > 0)
                    last.fadeOut = juce::jmax (last.fadeOut, declick);    // it may end in the middle of a sound, with the next already there to cover it
                if (lead > 0)
                {
                    out.start -= lead;
                    out.offset -= lead;
                    out.length += lead;
                    out.fadeIn = lead + juce::jmax ((juce::int64) 0, tail);
                }
            }
            renderTrack.clips.push_back (std::move (out));
        }
        std::sort (renderTrack.notes.begin(), renderTrack.notes.end(), [] (const RenderNote& a, const RenderNote& b)
                   { return a.start != b.start ? a.start < b.start : a.pitch < b.pitch; });
        result.push_back (std::move (renderTrack));
    }

    // Sidechains: one more way out of the track that's listened to, which only the device hears.
    const auto listen = [&] (const std::vector<DeviceState>& chain, int target, std::vector<DeviceNodePtr>& nodes, std::vector<std::shared_ptr<RouteState>>& keys)
    {
        int place = 0;
        for (const auto& device : chain)
        {
            if (findDevice (device.type) == nullptr)
                continue;
            if (const auto source = placeOf.find (device.sidechain); device.sidechain != 0 && source != placeOf.end())
            {
                RenderRoute route;
                route.target = target;
                route.insert = place;
                route.state = parts.routeFor (device.sidechain, device.id);
                route.state->beforeFader = true;   // turning a track down in the mix doesn't change what it sets off
                keys.resize (nodes.size());
                result[(size_t) source->second].routes.push_back (std::move (route));
            }
            ++place;
        }
    };
    for (size_t i = 0; i < result.size(); ++i)
        listen (project.findTrack (order[i])->devices, (int) i, result[i].devices, result[i].keys);
    listen (project.masterDevices, RenderRoute::kMaster, master.devices, master.keys);

    // Where one way out can take longer than another, the shorter one has to be able to wait. Switching things off
    // changes who waits for whom, so there's room for the longest wait there could be.
    const auto fullLatency = [] (const std::vector<DeviceNodePtr>& nodes) { int total = 0; for (const auto& node : nodes) total += node->fullLatency(); return total; };
    std::vector<int> lead (result.size(), 0);
    for (size_t i = result.size(); i-- > 0;)
    {
        for (const auto& route : result[i].routes)
            lead[i] = juce::jmax (lead[i], route.target >= 0 ? lead[(size_t) route.target] : 0);
        const bool pastMaster = std::any_of (result[i].routes.begin(), result[i].routes.end(), [] (const auto& route) { return route.target < 0 && (route.insert >= 0 || route.target <= RenderRoute::kOutside); });
        const int wait = lead[i] + (pastMaster ? fullLatency (master.devices) : 0);
        const auto size = wait > 0 && result[i].routes.size() > 1 ? (size_t) juce::nextPowerOfTwo (wait + 1) : 0;
        for (auto& route : result[i].routes)
            if (route.state->lateL.size() < size)
            {
                // The one that's playing can't be changed, so this one starts afresh.
                auto fresh = parts.routeFor (0, 0);
                fresh->gain = route.state->gain.load();
                fresh->beforeFader = route.state->beforeFader.load();
                fresh->lateL.assign (size, 0.0f);
                fresh->lateR.assign (size, 0.0f);
                route.state = std::move (fresh);
            }
        lead[i] += fullLatency (result[i].devices);
    }
    // Some of those states were made afresh, so the listeners are told last.
    for (const auto& track : result)
        for (const auto& route : track.routes)
            if (route.insert >= 0)
                (route.target >= 0 ? result[(size_t) route.target].keys : master.keys)[(size_t) route.insert] = route.state;
    return result;
}

//==============================================================================
Session::Session (Engine& e) : engine (e)
{
    diskThread.startThread (juce::Thread::Priority::high);
    juce::WeakReference<Session> weak (this);
    engine.onSampleRateChanged = [weak]
    {
        if (auto* self = weak.get())
        {
            self->pool.clear();
            self->tuned.clear();
            self->voices.clear();
            ++self->voiceGeneration;
            self->loadProjectAudio();
            self->rebuild();
            self->sendChangeMessage();
        }
    };
    PluginStore::get().addChangeListener (this);
    startTimerHz (30);
}

Session::~Session()
{
    stopTimer();
    PluginStore::get().removeChangeListener (this);
    engine.onSampleRateChanged = nullptr;
    loader.removeAllJobs (true, 20000);
    if (activePass != nullptr)
        activePass->active = false;
    engine.setState (std::make_unique<RenderState>());
    engine.collectGarbage();
}

//==============================================================================
void Session::resetFor (Project newProject, const juce::File& file)
{
    ++generation;
    ++voiceGeneration;
    engine.stop();
    engine.seek (0);
    project = std::move (newProject);
    projectFile = file;
    undoStack.clear();
    redoStack.clear();
    channels.clear();
    devices.clear();
    routes.clear();
    levels.clear();
    liveWaveforms.clear();
    missing.clear();
    tuned.clear();
    voices.clear();
    pool.clear();
    dirty = false;
    touch = {};
    recoverySlot = std::make_shared<RecoverySlot>();
    recoveredRevision = revision;
    recordingNoted = false;
    loadProjectAudio();
    rebuild();
    sendChangeMessage();
}

/** Copies every recording a song uses into a folder, once each, and points the song at the copies. */
static juce::Result gatherAudio (Project& project, const juce::File& audio)
{
    std::map<juce::String, juce::File> copied;
    const auto bring = [&] (juce::File& file) -> juce::Result
    {
        if (file == juce::File() || ! file.existsAsFile() || file.isAChildOf (audio))
            return juce::Result::ok();
        auto& target = copied[file.getFullPathName()];
        if (target == juce::File())
        {
            target = audio.getNonexistentChildFile (file.getFileNameWithoutExtension(), file.getFileExtension(), false);
            if (! file.copyFileTo (target))
                return juce::Result::fail (file.getFileName() + " couldn't be copied. The disk may be full.");
        }
        file = target;
        return juce::Result::ok();
    };
    for (auto& track : project.tracks)
        for (auto* list : { &track.clips, &track.takes })
            for (auto& clip : *list)
                if (! clip.isNotes)
                    if (const auto result = bring (clip.file); result.failed())
                        return result;
    return bring (project.reference);
}

juce::Result Session::createProject (const juce::File& parentFolder, const juce::String& name, const juce::File& fromTemplate)
{
    Project fresh;
    if (fromTemplate == juce::File())
        fresh.addTrack();
    else if (const auto read = Project::fromJson (fromTemplate.loadFileAsString(), fromTemplate.getParentDirectory(), fresh); read.failed())
        return juce::Result::fail ("That template can't be used. " + read.getErrorMessage());
    return createProject (parentFolder, name, std::move (fresh));
}

juce::Result Session::createProject (const juce::File& parentFolder, const juce::String& name, Project start)
{
    const auto safeName = juce::File::createLegalFileName (name.trim());
    if (safeName.isEmpty())
        return juce::Result::fail ("Give the project a name first.");
    const auto folder = parentFolder.getChildFile (safeName), audio = folder.getChildFile ("Audio");
    if (folder.exists())
        return juce::Result::fail ("There is already a folder called \"" + safeName + "\" there. Choose another name.");
    if (const auto made = audio.createDirectory(); made.failed())
        return juce::Result::fail ("Root can't create a folder there. " + made.getErrorMessage());
    if (const auto gathered = gatherAudio (start, audio); gathered.failed())
    {
        folder.deleteRecursively();    // made a moment ago, with nothing in it but copies
        return gathered;
    }

    start.name = name.trim();
    resetFor (std::move (start), folder.getChildFile (safeName + ".root"));
    return save();
}

static bool writeSafely (const juce::File& file, const juce::String& text);

juce::Result Session::saveTemplate (const juce::File& templates, const juce::String& name, const std::set<int>& kept)
{
    const auto file = Templates::getFileFor (templates, name);
    const auto folder = file.getParentDirectory();
    if (juce::File::createLegalFileName (name.trim()).isEmpty())
        return juce::Result::fail ("Give the template a name first.");
    if (file == projectFile)
        return save();    // it's the template itself that's open

    capturePlugins();
    auto copy = project;
    copy.name = name.trim();
    Templates::strip (copy, kept);

    // Finished next to the old one before that goes, so there's always one that works.
    const auto fresh = templates.getNonexistentChildFile (folder.getFileName() + " (saving)", {}, true);
    if (const auto made = fresh.getChildFile ("Audio").createDirectory(); made.failed())
        return juce::Result::fail ("Root can't create a folder there. " + made.getErrorMessage());
    auto result = gatherAudio (copy, fresh.getChildFile ("Audio"));
    if (result.wasOk() && ! writeSafely (fresh.getChildFile (file.getFileName()), copy.toJson (fresh)))
        result = juce::Result::fail ("The template couldn't be saved there. The disk may be full.");
    if (result.wasOk() && ! removeTemplate (file))
        result = juce::Result::fail ("The template that's already there couldn't be replaced. Something may be using it.");
    if (result.wasOk() && ! fresh.moveFileTo (folder))
        result = juce::Result::fail ("The template couldn't be saved there.");
    if (result.failed())
        fresh.deleteRecursively();
    return result;
}

bool Session::removeTemplate (const juce::File& file)
{
    const bool isFolder = file.hasFileExtension ("root");
    const auto name = file.getFileNameWithoutExtension();
    const auto templates = isFolder ? file.getParentDirectory().getParentDirectory() : file.getParentDirectory();
    for (const auto& gone : { isFolder ? file.getParentDirectory() : file, templates.getChildFile (name + kTemplateSuffix) })    // there may be one from before 0.8.4 too
    {
        if (! gone.exists() || gone.moveToTrash())
            continue;
        const auto aside = templates.getChildFile ("Replaced");    // no bin on this disk
        if (aside.createDirectory().failed() || ! gone.moveFileTo (aside.getNonexistentChildFile (name, gone.isDirectory() ? "" : kTemplateSuffix, true)))
            return false;
    }
    return true;
}

juce::Result Session::renameTemplate (const juce::File& file, const juce::String& name)
{
    const bool isFolder = file.hasFileExtension ("root");
    const auto templates = isFolder ? file.getParentDirectory().getParentDirectory() : file.getParentDirectory();
    const auto to = Templates::getFileFor (templates, name);
    if (juce::File::createLegalFileName (name.trim()).isEmpty())
        return juce::Result::fail ("Give the template a name first.");
    if (to.getParentDirectory() == file.getParentDirectory())
        return juce::Result::ok();
    if (to.getParentDirectory().exists())
        return juce::Result::fail ("There is already a template with that name.");
    if (! isFolder)
        return file.moveFileTo (templates.getChildFile (to.getFileNameWithoutExtension() + kTemplateSuffix)) ? juce::Result::ok() : juce::Result::fail ("It couldn't be renamed.");
    const auto folder = file.getParentDirectory();
    if (! folder.moveFileTo (to.getParentDirectory()))
        return juce::Result::fail ("It couldn't be renamed. Something may be using it.");
    if (! to.getSiblingFile (file.getFileName()).moveFileTo (to))
    {
        to.getParentDirectory().moveFileTo (folder);
        return juce::Result::fail ("It couldn't be renamed. Something may be using it.");
    }
    return juce::Result::ok();
}

juce::Result Session::addParts (Project from, const std::vector<juce::String>& names, bool replace, int* firstTrack)
{
    for (const auto& part : Templates::getParts (from))
        if (std::find (names.begin(), names.end(), part.name) == names.end())
            for (const int id : part.tracks)
                from.findTrack (id)->clips.clear();    // nothing of these is copied
    for (auto& track : from.tracks)
        track.takes.clear();
    from.reference = juce::File();
    if (const auto gathered = gatherAudio (from, getAudioFolder()); gathered.failed())
        return gathered;

    std::vector<int> added;
    edit ([&] (Project& p) { added = Templates::addParts (p, std::move (from), names, replace); });
    loadProjectAudio();
    if (firstTrack != nullptr)
        *firstTrack = added.empty() ? 0 : added.front();
    return juce::Result::ok();
}

juce::Result Session::addTracks (Project from, double at, int* firstTrack)
{
    if (const auto gathered = gatherAudio (from, getAudioFolder()); gathered.failed())
        return gathered;
    int first = 0;
    edit ([&] (Project& p)
    {
        const double faster = p.bpm / from.bpm;    // notes are counted in beats
        for (auto& other : from.tracks)
        {
            auto& track = p.addTrack (other.name);
            first = first != 0 ? first : track.id;
            track.devices = std::move (other.devices);
            for (auto& device : track.devices)
            {
                device.id = p.nextId++;
                device.sidechain = 0;
            }
            for (auto& clip : other.clips)
            {
                clip.id = p.nextId++;
                clip.start += at;
                for (auto& note : clip.notes)
                {
                    note.start *= faster;
                    note.length *= faster;
                }
                p.placeClip (track, std::move (clip));
            }
        }
    });
    loadProjectAudio();
    if (firstTrack != nullptr)
        *firstTrack = first;
    return juce::Result::ok();
}

/** Clips for recordings that were still running when Root closed. Their files are complete to within a second. */
static void addInterruptedTakes (Project& project, const juce::var& list, const juce::File& folder)
{
    juce::WavAudioFormat wav;
    for (int i = 0; i < list.size(); ++i)
    {
        const auto file = folder.getChildFile (list[i]["file"].toString());
        const int index = list[i]["track"];
        if (! file.existsAsFile() || ! juce::isPositiveAndBelow (index, (int) project.tracks.size()))
            continue;
        const std::unique_ptr<juce::AudioFormatReader> reader (wav.createReaderFor (file.createInputStream().release(), true));
        if (reader == nullptr || reader->sampleRate <= 0.0)
            continue;
        auto& track = project.tracks[(size_t) index];
        Clip clip;
        clip.name = file.getFileNameWithoutExtension();
        clip.file = file;
        clip.start = juce::jmax (0.0, (double) list[i]["start"]);
        clip.offset = juce::jmax (0.0, (double) list[i]["offset"]);
        clip.length = (double) reader->lengthInSamples / reader->sampleRate - clip.offset;
        if (clip.length < Project::kMinClip)
            continue;
        auto take = clip;
        take.id = project.nextId++;
        track.takes.push_back (take);
        project.placeClip (track, clip);
    }
}

juce::Result Session::openProject (const juce::File& file, bool recover)
{
    if (! file.existsAsFile())
        return juce::Result::fail (file.getFileName() + " could not be found. It may have been moved or deleted.");

    Project loaded;
    const auto folder = file.getParentDirectory();
    const auto text = (recover ? getRecoveryFile (file) : file).loadFileAsString();
    if (const auto result = Project::fromJson (text, folder, loaded); result.failed())
        return result;
    if (recover)
        addInterruptedTakes (loaded, juce::JSON::parse (text)["interrupted"], folder);
    else if (const auto declined = getRecoveryFile (file); declined.existsAsFile())
    {
        // Not wanted, so it's not asked about again. It stays among the earlier versions in case that was a mistake.
        const auto when = declined.getLastModificationTime();
        const auto aside = declined.getSiblingFile (file.getFileNameWithoutExtension() + " " + when.formatted ("%Y-%m-%d %H.%M.%S") + ".root").getNonexistentSibling (false);
        if (declined.moveFileTo (aside))
            aside.setLastModificationTime (when);
    }

    resetFor (std::move (loaded), file);
    if (recover)
    {
        dirty = true;   // it's still not saved, so the copy stays until it is
        sendChangeMessage();
    }
    return juce::Result::ok();
}

/** Writes next to the real file and swaps it in, so a crash can't leave half a project behind. */
static bool writeSafely (const juce::File& file, const juce::String& text)
{
    juce::TemporaryFile temp (file);
    return temp.getFile().replaceWithText (text) && temp.overwriteTargetFileWithTemporary();
}

juce::Result Session::save()
{
    capturePlugins();
    // Put the last saved version aside first, unless there's a very recent one.
    const auto backups = getBackups();
    if (projectFile.existsAsFile() && (backups.empty() || juce::Time::getCurrentTime() - backups.front().getLastModificationTime() > juce::RelativeTime::minutes (5)))
    {
        const auto folder = projectFile.getSiblingFile ("Backups");
        const auto aside = folder.getChildFile (projectFile.getFileNameWithoutExtension() + " " + juce::Time::getCurrentTime().formatted ("%Y-%m-%d %H.%M.%S") + ".root");
        if (folder.createDirectory() && projectFile.copyFileTo (aside))
            aside.setLastModificationTime (juce::Time::getCurrentTime());
        for (size_t i = 19; i < backups.size(); ++i)
            backups[i].deleteFile();
    }
    if (! writeSafely (projectFile, project.toJson (projectFile.getParentDirectory())))
        return juce::Result::fail ("The project couldn't be saved. Check that the disk isn't full or read-only.");

    dirty = false;
    discardRecovery();
    sendChangeMessage();
    return juce::Result::ok();
}

juce::Result Session::saveCopy (const juce::File& parentFolder, const juce::String& name)
{
    const auto safeName = juce::File::createLegalFileName (name.trim());
    const auto folder = parentFolder.getChildFile (safeName), audio = folder.getChildFile ("Audio");
    if (safeName.isEmpty() || folder.exists())
        return juce::Result::fail (safeName.isEmpty() ? juce::String ("Give the copy a name first.") : "There is already a folder called \"" + safeName + "\" there. Choose another name.");
    if (const auto made = audio.createDirectory(); made.failed())
        return juce::Result::fail ("Root can't create a folder there. " + made.getErrorMessage());

    capturePlugins();
    auto copy = project;
    copy.name = name.trim();
    if (const auto gathered = gatherAudio (copy, audio); gathered.failed())
        return gathered;
    return writeSafely (folder.getChildFile (safeName + ".root"), copy.toJson (folder)) ? juce::Result::ok()
                                                                                         : juce::Result::fail ("The copy couldn't be saved. The disk may be full.");
}

//==============================================================================
juce::File Session::getRecoveryFile (const juce::File& file)
{
    return file.getSiblingFile ("Backups").getChildFile (file.getFileNameWithoutExtension() + " (not saved).root");
}

std::vector<juce::File> Session::getBackups() const
{
    std::vector<juce::File> found;
    for (const auto& file : projectFile.getSiblingFile ("Backups").findChildFiles (juce::File::findFiles, false, projectFile.getFileNameWithoutExtension() + " *.root"))
        if (file != getRecoveryFile (projectFile))
            found.push_back (file);
    std::sort (found.begin(), found.end(), [] (const juce::File& a, const juce::File& b) { return a.getFileName() > b.getFileName(); });
    return found;
}

juce::Result Session::restoreBackup (const juce::File& backup)
{
    if (isRecording())
        return juce::Result::fail ("Stop recording first.");
    Project older;
    if (const auto result = Project::fromJson (backup.loadFileAsString(), projectFile.getParentDirectory(), older); result.failed())
        return result;
    pushUndo();
    older.nextId = juce::jmax (older.nextId, project.nextId);
    project = std::move (older);
    loadProjectAudio();
    changed();
    return juce::Result::ok();
}

void Session::discardRecovery()
{
    {
        const juce::ScopedLock lock (recoverySlot->lock);
        recoverySlot->closed = true;
        getRecoveryFile (projectFile).deleteFile();
    }
    recoverySlot = std::make_shared<RecoverySlot>();
    recoveredRevision = revision;
}

void Session::writeRecovery()
{
    if (! isOpen())
        return;

    // A recording that's under way is noted down, so it can be put back in its place.
    juce::Array<juce::var> interrupted;
    if (activePass != nullptr && activePass->startSample >= 0)
        for (const auto& take : activePass->takes)
            for (size_t i = 0; i < project.tracks.size(); ++i)
                if (project.tracks[i].id == take.trackId)
                {
                    auto* note = new juce::DynamicObject();
                    note->setProperty ("track", (int) i);
                    note->setProperty ("file", take.file.getRelativePathFrom (projectFile.getParentDirectory()).replaceCharacter ('\\', '/'));
                    note->setProperty ("start", (double) activePass->startSample / engine.getSampleRate());
                    note->setProperty ("offset", (double) take.latency / engine.getSampleRate());
                    interrupted.add (juce::var (note));
                }

    recoveredRevision = revision;
    lastRecovery = juce::Time::getMillisecondCounter();
    loader.addJob ([slot = recoverySlot, copy = project, folder = projectFile.getParentDirectory(), file = getRecoveryFile (projectFile), interrupted]
    {
        auto text = copy.toJson (folder);
        if (! interrupted.isEmpty())
        {
            auto document = juce::JSON::parse (text);
            document.getDynamicObject()->setProperty ("interrupted", interrupted);
            text = juce::JSON::toString (document);
        }
        const juce::ScopedLock lock (slot->lock);
        if (! slot->closed && file.getParentDirectory().createDirectory())
            writeSafely (file, text);
    });
}

//==============================================================================
void Session::rebuild()
{
    const double rate = engine.getSampleRate();
    tuneVoices();
    engine.bpm         = project.bpm;
    engine.beatsPerBar = project.beatsPerBar;
    engine.beatUnit    = project.beatUnit;
    engine.loopStart   = toSamples (project.loopStart, rate);
    engine.loopEnd     = toSamples (project.loopEnd, rate);
    engine.loopOn      = project.loopOn;
    engine.masterGain  = juce::Decibels::decibelsToGain (project.masterDb, -99.0f);

    auto state = std::make_unique<RenderState>();
    std::map<int, std::shared_ptr<TrackChannel>> kept;
    std::map<int, DeviceNodePtr> keptDevices;
    const auto deviceFor = [&] (const DeviceState& device)
    {
        // A device keeps running, tails and all, while it's edited or moved.
        auto node = devices[device.id];
        const auto* info = findDevice (device.type);
        if (node == nullptr || node->type != device.type || std::abs (node->rate - rate) > 0.01 || (info != nullptr && (node->missing != info->missing || (info->plugin && node->separate != device.separate))))
            node = makeDevice (device, rate);
        else
            node->apply (device);
        if (node != nullptr)
            keptDevices[device.id] = node;
        return node;
    };
    RenderParts parts;
    parts.deviceFor = deviceFor;
    parts.channelFor = [&] (const Track& track)
    {
        auto& channel = channels[track.id];
        if (channel == nullptr)
            channel = makeChannel (project, track, rate);
        else
            applySettings (project, track, *channel);
        channel->rms.prepare (rate);
        channel->keys = track.id == keysTrack || (track.armed && track.hasInstrument());
        return kept[track.id] = channel;
    };
    std::map<std::pair<int, int>, std::shared_ptr<RouteState>> keptRoutes;
    parts.routeFor = [&] (int from, int to)
    {
        if (from == 0)
            return std::make_shared<RouteState>();
        auto route = routes[{ from, to }];
        return keptRoutes[{ from, to }] = route != nullptr ? route : std::make_shared<RouteState>();
    };
    state->master = buildMaster (project, rate, parts);
    state->tracks = buildTracks (project, pool, rate, parts, state->master);
    channels = std::move (kept);
    const auto order = project.getMixOrder();
    for (size_t i = 0; i < order.size(); ++i)   // some may have been replaced by ones that can wait
        for (const auto& route : state->tracks[i].routes)
        {
            int to = route.target >= 0 ? order[(size_t) route.target] : 0;
            if (route.target <= RenderRoute::kOutside)
            {
                const int slot = RenderRoute::kOutside - route.target;
                to = DirectOut::to (slot < Outside::kInterface ? slot : Outside::kBridge + slot - Outside::kInterface);
            }
            if (route.insert < 0)
                keptRoutes[{ order[i], to }] = route.state;
        }
    const auto keepKeys = [&] (const std::vector<DeviceState>& chain, const std::vector<std::shared_ptr<RouteState>>& keys)
    {
        size_t place = 0;
        for (const auto& device : chain)
            if (findDevice (device.type) != nullptr)
                if (const auto at = place++; at < keys.size() && keys[at] != nullptr)
                    keptRoutes[{ device.sidechain, device.id }] = keys[at];
    };
    for (size_t i = 0; i < order.size(); ++i)
        keepKeys (project.findTrack (order[i])->devices, state->tracks[i].keys);
    keepKeys (project.masterDevices, state->master.keys);
    routes = std::move (keptRoutes);
    devices = std::move (keptDevices);
    suspendSlowDevices();
    state->recording = activePass;
    state->reference = getReference();
    engine.setState (std::move (state));
}

/** What can be heard of the armed and monitored tracks mustn't take long to get there. */
void Session::suspendSlowDevices()
{
    std::set<int> live;
    std::vector<int> toFollow;
    const auto reach = [&] (int id) { if (id > 0 && live.insert (id).second) toFollow.push_back (id); };
    for (const auto& track : project.tracks)
        if (lowLatency && (track.armed || track.monitor))
            reach (track.id);
    while (! toFollow.empty())
    {
        const auto* track = project.findTrack (toFollow.back());
        toFollow.pop_back();
        if (track == nullptr)
            continue;
        reach (track->output);
        for (const auto& send : track->sends)
            reach (send.target);
    }
    const auto apply = [&] (const std::vector<DeviceState>& chain, bool isLive)
    {
        for (const auto& state : chain)
            if (const auto node = getDevice (state.id))
                node->suspended = isLive && node->fullLatency() > lowLatencyLimit;
    };
    for (const auto& track : project.tracks)
        apply (track.devices, live.count (track.id) > 0);
    apply (project.masterDevices, ! live.empty());
}

void Session::setLowLatencyMode (bool on)
{
    lowLatency = on;
    rebuild();
    sendChangeMessage();
}

void Session::setLowLatencyLimit (int samples)
{
    lowLatencyLimit = juce::jmax (0, samples);
    rebuild();
    sendChangeMessage();
}

AudioGraph Session::getTimedGraph() const
{
    return project.makeGraph ([this] (const DeviceState& device) { return getDeviceLatency (device.id); });
}

Session::Latency Session::getLatency (int trackId) const
{
    Latency result;
    result.rate = engine.getSampleRate();
    result.output = engine.getOutputLatency();
    result.input = engine.getLatencySamples() - result.output;
    const auto plan = getTimedGraph().compile();
    result.inserts = plan.latency;
    for (size_t i = 0; i < plan.order.size(); ++i)
        if (plan.order[i] == trackId)
            result.inserts += juce::jmax (0, plan.timing[i].lead);
    return result;
}

void Session::measureInsert (int deviceId, std::function<void (int)> done)
{
    const auto* state = project.findDeviceState (deviceId);
    int out = 0, in = 0;
    if (state == nullptr || measuring != 0 || ! getInsertChannels (*state, out, in))
    {
        if (done)
            done (-1);
        return;
    }
    measuring = deviceId;
    measured = std::move (done);
    engine.startPing (Outside::slotOf (out), Outside::slotOf (in));
}

void Session::followMeasurement()
{
    if (measuring == 0)
        return;
    const int samples = engine.getPingResult();
    if (samples == Engine::kPinging)
        return;
    const int id = std::exchange (measuring, 0);
    const auto done = std::exchange (measured, {});
    if (samples >= 0 && project.findDeviceState (id) != nullptr)
        edit ([&] (Project& p) { setInsertDelay (*p.findDeviceState (id), samples); });
    if (done)
        done (samples);
}

//==============================================================================
void Session::print (int trackId, double start, double end)
{
    const bool wholeMix = trackId == Project::kMaster;
    const auto* source = project.findTrack (trackId);
    if (! isOpen() || end <= start || (source == nullptr && ! wholeMix))
        return;
    capturePlugins();
    const auto name = (wholeMix ? project.name + " mix" : source->name) + " print";
    const double rate = engine.getSampleRate();
    auto mix = std::make_shared<RenderMix> (buildMix (wholeMix ? project : isolateTrack (project, trackId), pool, rate));
    ExportSettings settings;
    settings.file = getAudioFolder().getNonexistentChildFile (juce::File::createLegalFileName (name), ".wav");
    settings.start = start;
    settings.end = end;
    settings.bitsPerSample = 32;    // nothing is lost, however loud it is

    ++jobsInFlight;
    sendChangeMessage();
    juce::WeakReference<Session> weak (this);
    loader.addJob ([this, weak, asked = generation, mix, settings, rate, name, wholeMix, trackId]
    {
        const auto outcome = settings.file.getParentDirectory().createDirectory().wasOk()
                               ? exportMix (std::move (*mix), rate, settings, [] (double) { return true; }).result
                               : juce::Result::fail ("Root can't write to the project's Audio folder.");
        juce::String error = outcome.getErrorMessage();
        const auto data = outcome.wasOk() ? pool.loadFile (settings.file, rate, error) : nullptr;
        juce::MessageManager::callAsync ([weak, asked, data, error, settings, name, wholeMix, trackId, rate]
        {
            auto* self = weak.get();
            if (self == nullptr)
                return;
            --self->jobsInFlight;
            if (data == nullptr)
                self->say (error);
            else if (asked == self->generation)
            {
                if (std::abs (rate - self->engine.getSampleRate()) < 0.01)
                    self->pool.put (data);
                self->edit ([&] (Project& p)
                {
                    const auto* from = p.findTrack (trackId);
                    const auto colour = from != nullptr ? from->colour : 0xffb8b8b8;
                    auto& track = p.addTrack (name);
                    track.colour = colour;
                    track.mute = wholeMix;
                    track.stereoInput = true;
                    Clip clip;
                    clip.name = name;
                    clip.file = data->file;
                    clip.start = settings.start;
                    clip.length = data->getLengthSeconds();
                    p.placeClip (track, std::move (clip));
                });
                self->loadProjectAudio();
            }
            self->sendChangeMessage();
        });
    });
}

void Session::setKeysTrack (int trackId)
{
    if (std::exchange (keysTrack, trackId) != trackId)
        for (const auto& track : project.tracks)
            if (const auto found = channels.find (track.id); found != channels.end())
                found->second->keys = track.id == keysTrack || (track.armed && track.hasInstrument());
}

void Session::changed()
{
    project.tidy();
    dirty = true;
    ++revision;
    rebuild();
    sendChangeMessage();
}

void Session::pushUndo()
{
    undoStack.push_back (project);
    if (undoStack.size() > 200)
        undoStack.erase (undoStack.begin());
    redoStack.clear();
}

void Session::edit (const std::function<void (Project&)>& change)
{
    pushUndo();
    change (project);
    changed();
}

void Session::adjust (const std::function<void (Project&)>& change)
{
    change (project);
    changed();
}

void Session::setSwitch (int trackId, const std::function<void (Track&)>& change)
{
    if (auto* track = project.findTrack (trackId))
    {
        change (*track);
        changed();
    }
}

void Session::restore (Project older)
{
    // Undo is for edits. Leave the switches the way they are now.
    for (auto& track : older.tracks)
    {
        if (const auto* now = project.findTrack (track.id))
        {
            track.mute = now->mute;
            track.solo = now->solo;
            track.armed = now->armed;
            track.monitor = now->monitor;
            track.input = now->input;
            track.stereoInput = now->stereoInput;
        }
    }
    older.nextId = juce::jmax (older.nextId, project.nextId);
    project = std::move (older);
    loadProjectAudio();
    changed();
}

//==============================================================================
void Session::beginControl (int trackId, const Control& control, bool newStep)
{
    if (newStep)
        pushUndo();
    touch = { true, false, trackId, control, 0.0f, 0.0, 0.0, {} };
}

void Session::moveControl (int trackId, const Control& control, float value)
{
    if (! touch.open || touch.trackId != trackId || ! (touch.control == control))
    {
        // One turn of the mouse wheel, or a double-click.
        beginControl (trackId, control);
        moveControl (trackId, control, value);
        endControl();
        return;
    }
    const auto* lane = project.findLane (trackId, control);
    const bool rolling = engine.isPlaying() && ! engine.isCountingIn();
    if ((lane != nullptr && lane->isActive()) || (writeAutomation && rolling))
        writePoint (trackId, control, value);
    else
        adjust ([&] (Project& p) { p.setValue (trackId, control, value); });
}

void Session::writePoint (int trackId, const Control& control, float value)
{
    const double now = getPlayheadSeconds();
    const bool rolling = engine.isPlaying() && ! engine.isCountingIn();
    adjust ([&] (Project& p)
    {
        auto* lane = p.addLane (trackId, control);
        if (lane == nullptr)
            return;
        lane->on = true;
        const bool steps = p.isStepped (control);
        value = control.getRange().clipValue (value);
        touch.value = value;
        if (! rolling)
        {
            lane->put (now, value);
            return;
        }
        if (touch.writing && now < touch.last)   // round the loop: what was written stays, and this time goes over it
        {
            lane->simplify (touch.started, touch.last, steps);
            touch.writing = false;
        }
        if (! touch.writing)
        {
            touch.before = *lane;
            touch.writing = true;
            touch.started = touch.last = now;
            if (! steps && now > 0.002)
                lane->put (now - 0.002, touch.before.at (now - 0.002));   // so nothing before this moment changes
        }
        lane->erase (touch.last, now + 0.002);
        lane->put (now, value);
        touch.last = now;
    });
}

void Session::endControl()
{
    if (touch.open && touch.writing)
        if (auto* lane = project.findLane (touch.trackId, touch.control))
        {
            // Carry on as before if there's more to come. Otherwise it stays where it was left.
            const bool steps = project.isStepped (touch.control);
            const double after = touch.last + 0.002;
            const bool more = ! touch.before.points.empty() && touch.before.points.back().time > after;
            const float resumed = touch.before.at (after, steps);
            adjust ([&] (Project&)
            {
                lane->simplify (touch.started, touch.last, steps);
                if (more)
                    lane->put (after, resumed);
            });
        }
    touch = {};
}

/** A fader that's held still while the song plays still writes: it's keeping the old moves away. */
void Session::followTouch()
{
    if (touch.open && touch.writing && engine.isPlaying())
        writePoint (touch.trackId, touch.control, touch.value);
}

bool Session::undo()
{
    if (undoStack.empty() || isRecording())
        return false;
    auto older = std::move (undoStack.back());
    undoStack.pop_back();
    redoStack.push_back (project);
    restore (std::move (older));
    return true;
}

bool Session::redo()
{
    if (redoStack.empty() || isRecording())
        return false;
    auto newer = std::move (redoStack.back());
    redoStack.pop_back();
    undoStack.push_back (project);
    restore (std::move (newer));
    return true;
}

//==============================================================================
static HostedPlugin* pluginOf (const DeviceNodePtr& node)
{
    return node != nullptr ? dynamic_cast<HostedPlugin*> (node->getProcessor()) : nullptr;
}

void Session::changeListenerCallback (juce::ChangeBroadcaster*)
{
    // A plugin a project was waiting for may have turned up.
    if (isOpen() && ! PluginStore::get().isScanning())
        rebuild();
    sendChangeMessage();
}

void Session::capturePlugins()
{
    for (const auto& [id, node] : devices)
        if (auto* plugin = pluginOf (node); plugin != nullptr && plugin->isReady())
            if (auto* state = project.findDeviceState (id))
                state->pluginState = plugin->getState();
}

bool Session::hasCrashed (int deviceId) const
{
    const auto* plugin = pluginOf (getDevice (deviceId));
    return plugin != nullptr && plugin->hasCrashed();
}

void Session::restartPlugin (int deviceId)
{
    if (pluginOf (getDevice (deviceId)) == nullptr)
        return;
    devices.erase (deviceId);
    pluginLatency.erase (deviceId);
    rebuild();
    sendChangeMessage();
}

/** Picks up what was done in the plugins' own windows. */
void Session::followPlugins()
{
    bool late = false, changedAny = false;
    for (const auto& [id, node] : std::map<int, DeviceNodePtr> (devices))
    {
        auto* plugin = pluginOf (node);
        if (plugin == nullptr)
            continue;
        if (const auto problem = plugin->takeProblem(); problem.isNotEmpty())
        {
            say (problem);
            late = true;
        }
        late = std::exchange (pluginLatency[id], plugin->latency()) != plugin->latency() || late;

        int trackId = 0;
        for (const auto& track : project.tracks)
            if (std::any_of (track.devices.begin(), track.devices.end(), [id = id] (const DeviceState& d) { return d.id == id; }))
                trackId = track.id;
        if (trackId == 0)
            trackId = Project::kMaster;
        for (const auto& move : plugin->takeMoves())
        {
            const auto control = Control::device (id, move.index);
            const auto* lane = project.findLane (trackId, control);
            const bool writes = (lane != nullptr && lane->isActive()) || (writeAutomation && engine.isPlaying() && ! engine.isCountingIn());
            if (move.kind == HostedPlugin::Move::begin && writes)
                beginControl (trackId, control);
            else if (move.kind == HostedPlugin::Move::change && writes)
                moveControl (trackId, control, move.value);
            else if (move.kind == HostedPlugin::Move::end && touch.open && touch.control == control)
                endControl();
        }
        if (plugin->takeEdited())
            if (auto* state = project.findDeviceState (id))
                if (const auto now = plugin->getState(); now != state->pluginState)
                {
                    pushUndo();
                    project.findDeviceState (id)->pluginState = now;
                    changedAny = true;
                }
    }
    if (changedAny)
        changed();
    else if (late)
        rebuild();   // so everything else waits for it
}

//==============================================================================
VoiceTracePtr Session::getVoice (const juce::File& file)
{
    const auto path = file.getFullPathName();
    if (const auto found = voices.find (path); found != voices.end())
        return found->second;
    const auto audio = pool.get (file);
    if (audio == nullptr)
        return {};

    voices[path] = nullptr;
    ++jobsInFlight;
    juce::WeakReference<Session> weak (this);
    loader.addJob ([weak, asked = voiceGeneration, audio, path]
    {
        const auto trace = traceVoice (*audio);
        juce::MessageManager::callAsync ([weak, asked, path, trace]
        {
            auto* self = weak.get();
            if (self == nullptr)
                return;
            --self->jobsInFlight;
            if (asked != self->voiceGeneration)
                return;
            self->voices[path] = trace;
            self->rebuild();   // clips may be waiting for this to be tuned
            self->sendChangeMessage();
        });
    });
    return {};
}

/** Starts working out the sound of every clip whose tuning has changed. Until it's ready the last version plays. */
void Session::tuneVoices()
{
    std::map<int, AudioDataPtr> ready;
    std::map<int, Tuned> kept;
    for (const auto& track : project.tracks)
        for (const auto& clip : track.clips)
        {
            if (! clip.isTuned())
                continue;
            auto entry = std::move (tuned[clip.id]);
            if (entry.file != clip.file)
                entry = { {}, {}, clip.file, entry.busy };
            if (entry.sound == nullptr || entry.notes != clip.tuning)
                for (const auto* others : { &tuned, &kept })   // the other half of a split clip sounds the same
                    for (const auto& [id, other] : *others)
                        if (other.sound != nullptr && other.file == clip.file && other.notes == clip.tuning)
                        {
                            entry.sound = other.sound;
                            entry.notes = other.notes;
                        }

            const auto audio = pool.get (clip.file);
            if ((entry.sound == nullptr || entry.notes != clip.tuning) && ! entry.busy && audio != nullptr)
                if (const auto trace = getVoice (clip.file))
                {
                    entry.busy = true;
                    ++jobsInFlight;
                    juce::WeakReference<Session> weak (this);
                    loader.addJob ([weak, asked = voiceGeneration, id = clip.id, audio, trace, notes = clip.tuning, before = entry.sound, notesBefore = entry.notes]
                    {
                        const auto sound = tuneVoice (*audio, *trace, notes, before, notesBefore);
                        juce::MessageManager::callAsync ([weak, asked, id, sound, notes]
                        {
                            auto* self = weak.get();
                            if (self == nullptr)
                                return;
                            --self->jobsInFlight;
                            if (asked == self->voiceGeneration)
                                if (const auto found = self->tuned.find (id); found != self->tuned.end())
                                {
                                    found->second.busy = false;
                                    if (found->second.file == sound->file)
                                    {
                                        found->second.sound = sound;
                                        found->second.notes = notes;
                                    }
                                    self->rebuild();   // starts again if it has changed since
                                }
                            self->sendChangeMessage();
                        });
                    });
                }
            if (entry.sound != nullptr)
                ready[clip.id] = entry.sound;
            kept[clip.id] = std::move (entry);
        }
    tuned = std::move (kept);
    pool.setTuned (std::move (ready));
}

void Session::loadProjectAudio()
{
    std::set<juce::String> wanted;
    for (const auto& track : project.tracks)
        for (const auto* list : { &track.clips, &track.takes })
            for (const auto& clip : *list)
                if (! clip.isNotes && pool.get (clip.file) == nullptr && missing.count (clip.file.getFullPathName()) == 0)
                    wanted.insert (clip.file.getFullPathName());
    if (project.reference != juce::File() && pool.get (project.reference) == nullptr && missing.count (project.reference.getFullPathName()) == 0)
        wanted.insert (project.reference.getFullPathName());

    if (wanted.empty())
        return;

    ++jobsInFlight;
    juce::WeakReference<Session> weak (this);
    const int asked = generation;
    const double rate = engine.getSampleRate();
    loader.addJob ([this, weak, asked, rate, wanted]
    {
        std::vector<AudioDataPtr> loaded;
        juce::StringArray failed, errors;
        for (const auto& path : wanted)
        {
            juce::String error;
            if (auto data = pool.loadFile (juce::File (path), rate, error))
                loaded.push_back (data);
            else
            {
                failed.add (path);
                errors.add (error);
            }
        }
        juce::MessageManager::callAsync ([weak, asked, rate, loaded, failed, errors]
        {
            auto* self = weak.get();
            if (self == nullptr)
                return;
            --self->jobsInFlight;
            if (asked == self->generation && std::abs (rate - self->engine.getSampleRate()) < 0.01)
            {
                for (const auto& data : loaded)
                    self->pool.put (data);
                for (const auto& path : failed)
                    self->missing.insert (path);
                self->rebuild();
                if (! errors.isEmpty())
                    self->say (errors.joinIntoString ("\n"));
            }
            self->sendChangeMessage();
        });
    });
}

/** Decodes a file and puts a copy in the project's folder, so the folder holds everything the song needs. A damaged file goes in repaired. */
static AudioDataPtr bringIn (const AudioPool& pool, const juce::File& source, const juce::File& folder, double rate, juce::StringArray& said)
{
    juce::String error;
    AudioPool::Repair repair;
    auto data = pool.loadFile (source, rate, error, &repair);
    if (data == nullptr)
    {
        said.add (error);
        return {};
    }
    const bool repaired = repair.what.isNotEmpty();
    if (! repaired && source.isAChildOf (folder))
        return data;
    const auto copy = repaired ? folder.getNonexistentChildFile (source.getFileNameWithoutExtension() + " (repaired)", ".wav")
                               : folder.getNonexistentChildFile (source.getFileNameWithoutExtension(), source.getFileExtension());
    if (! folder.createDirectory() || ! (repaired ? repair.save (copy) : source.copyFileTo (copy)))
    {
        said.add (source.getFileName() + " couldn't be copied into the project. The disk may be full.");
        return {};
    }
    if (repaired)
        said.add (source.getFileName() + " was damaged, so Root repaired a copy. " + repair.what);
    auto moved = std::make_shared<AudioData> (*data);
    moved->file = copy;
    return moved;
}

void Session::importFiles (const juce::Array<juce::File>& files, int trackId, double time)
{
    if (files.isEmpty() || ! isOpen())
        return;

    ++jobsInFlight;
    sendChangeMessage();
    juce::WeakReference<Session> weak (this);
    const int asked = generation;
    const double rate = engine.getSampleRate();
    const auto folder = getAudioFolder();

    loader.addJob ([this, weak, asked, rate, folder, files, trackId, time]
    {
        struct Imported { juce::String name; AudioDataPtr data; };
        std::vector<Imported> imported;
        juce::StringArray errors;

        for (const auto& source : files)
        {
            const auto data = bringIn (pool, source, folder, rate, errors);
            if (data == nullptr)
                continue;
            imported.push_back ({ source.getFileNameWithoutExtension(), data });
        }

        juce::MessageManager::callAsync ([weak, asked, rate, imported, errors, trackId, time]
        {
            auto* self = weak.get();
            if (self == nullptr)
                return;
            --self->jobsInFlight;

            if (asked == self->generation && ! imported.empty())
            {
                const bool rateIsSame = std::abs (rate - self->engine.getSampleRate()) < 0.01;
                if (rateIsSame)
                    for (const auto& item : imported)
                        self->pool.put (item.data);

                self->edit ([&] (Project& p)
                {
                    bool first = true;
                    for (const auto& item : imported)
                    {
                        auto* track = first ? p.findTrack (trackId) : nullptr;
                        if (track == nullptr || track->isGroup)
                            track = &p.addTrack (item.name);
                        first = false;

                        Clip clip;
                        clip.name = item.name;
                        clip.file = item.data->file;
                        clip.start = time;
                        clip.length = item.data->getLengthSeconds();
                        p.placeClip (*track, std::move (clip));
                    }
                });
                if (! rateIsSame)
                    self->loadProjectAudio();
            }
            if (! errors.isEmpty())
                self->say (errors.joinIntoString ("\n"));
            self->sendChangeMessage();
        });
    });
}

void Session::setReference (const juce::File& source)
{
    if (! isOpen())
        return;
    const auto put = [this] (const juce::File& file)
    {
        project.reference = file;
        for (auto* stack : { &undoStack, &redoStack })      // so undoing something else doesn't take it away
            for (auto& earlier : *stack)
                earlier.reference = file;
        dirty = true;
        ++revision;
        rebuild();
        sendChangeMessage();
    };
    if (source == juce::File())
        return put ({});
    ++jobsInFlight;
    sendChangeMessage();
    loader.addJob ([this, weak = juce::WeakReference<Session> (this), asked = generation, rate = engine.getSampleRate(), folder = getAudioFolder(), source, put]
    {
        juce::StringArray said;
        const auto data = bringIn (pool, source, folder, rate, said);
        juce::MessageManager::callAsync ([weak, asked, rate, data, said, put]
        {
            auto* self = weak.get();
            if (self == nullptr)
                return;
            --self->jobsInFlight;
            if (asked == self->generation && data != nullptr)
            {
                if (std::abs (rate - self->engine.getSampleRate()) < 0.01)
                    self->pool.put (data);
                put (data->file);
                self->loadProjectAudio();
            }
            if (! said.isEmpty())
                self->say (said.joinIntoString ("\n"));
            self->sendChangeMessage();
        });
    });
}

//==============================================================================
juce::Result Session::startRecording (int countInBars)
{
    if (isRecording() || finishingPass != nullptr)
        return juce::Result::fail ("Root is still finishing the last take.");

    auto pass = std::make_shared<RecordPass>();
    int heardLate = 0;                       // the Mix Bus's inserts: that much later, everything is heard and played to
    for (const auto& device : project.masterDevices)
        heardLate += getDeviceLatency (device.id);
    pass->heardLate = heardLate;
    if (project.loopOn && project.loopEnd - project.loopStart >= 0.5)
    {
        pass->loopFrom = toSamples (project.loopStart, engine.getSampleRate());
        pass->loopTo = toSamples (project.loopEnd, engine.getSampleRate());
    }

    const auto folder = getAudioFolder();
    if (folder.createDirectory().failed())
        return juce::Result::fail ("Root can't write to the project's Audio folder.");

    juce::WavAudioFormat wav;
    for (const auto& track : project.tracks)
    {
        if (! track.armed)
            continue;
        if (track.hasInstrument())
        {
            pass->noteTakes.push_back (std::make_unique<RecordPass::NoteTake>());
            pass->noteTakes.back()->trackId = track.id;
            continue;
        }

        RecordPass::Take take;
        take.trackId  = track.id;
        take.input    = track.input;
        take.fromMix  = track.input == Track::kMixInput;
        take.channels = track.stereoInput || take.fromMix ? 2 : 1;
        take.latency  = (take.fromMix ? 0 : engine.getLatencySamples()) + heardLate;
        for (int number = 1; number == 1 || take.file.existsAsFile(); ++number)
            take.file = folder.getChildFile (juce::File::createLegalFileName (track.name) + " take " + juce::String (number) + ".wav");

        auto fileStream = take.file.createOutputStream();
        if (fileStream == nullptr)
            return juce::Result::fail ("Root can't write to the project's Audio folder.");

        std::unique_ptr<juce::OutputStream> stream (std::move (fileStream));
        auto writer = wav.createWriterFor (stream, juce::AudioFormatWriterOptions{}
                                                       .withSampleRate (engine.getSampleRate())
                                                       .withNumChannels (take.channels)
                                                       .withBitsPerSample (recordFloat ? 32 : 24)
                                                       .withSampleFormat (recordFloat ? juce::AudioFormatWriterOptions::SampleFormat::floatingPoint : juce::AudioFormatWriterOptions::SampleFormat::integral));
        if (writer == nullptr)
            return juce::Result::fail ("Root can't record at this sample rate.");

        const int buffered = (int) (engine.getSampleRate() * 4.0);   // rides out a disk that stalls for 4 seconds
        take.writer = std::make_unique<juce::AudioFormatWriter::ThreadedWriter> (writer.release(), diskThread, buffered);
        take.writer->setFlushInterval ((int) engine.getSampleRate());   // so a crash costs a second at most
        pass->takes.push_back (std::move (take));
    }

    if (pass->takes.empty() && pass->noteTakes.empty())
        return juce::Result::fail ("Arm a track first: press R on the track you want to record.");

    liveWaveforms.clear();
    liveRound = 0;
    activePass = std::move (pass);
    rebuild();
    if (! engine.isPlaying())
        engine.setCountIn (toSamples (countInBars * project.secondsPerBar(), engine.getSampleRate()));
    engine.play();
    sendChangeMessage();
    return juce::Result::ok();
}

void Session::stopTransport()
{
    engine.stop();
    if (activePass != nullptr)
    {
        activePass->active = false;
        finishingPass = std::move (activePass);
        activePass.reset();
        rebuild();           // the audio thread lets go of the pass when it picks up this state
        finishRecording();
    }
    sendChangeMessage();
}

void Session::finishRecording()
{
    engine.collectGarbage();
    if (finishingPass == nullptr || finishingPass.use_count() > 1)
        return;

    const auto pass = std::exchange (finishingPass, nullptr);
    const double rate = engine.getSampleRate();
    const auto start = pass->startSample.load();
    struct Recorded { int trackId; AudioDataPtr data; int latency; };
    std::vector<Recorded> recorded;

    for (auto& take : pass->takes)
    {
        take.writer.reset();   // writes whatever is still buffered and closes the file
        if (start < 0 || pass->samplesWritten <= take.latency)
        {
            take.file.deleteFile();   // stopped before anything was recorded
            continue;
        }
        juce::String error;
        if (auto data = pool.loadFile (take.file, rate, error))
        {
            pool.put (data);
            recorded.push_back ({ take.trackId, data, take.latency });
        }
        else
            say (error);
    }

    std::vector<std::pair<int, Clip>> played;
    const double beat = 60.0 / project.bpm;
    for (const auto& take : pass->noteTakes)
    {
        Clip clip;
        clip.isNotes = true;
        clip.start = juce::jmax (0.0, (double) start / rate);
        clip.length = (double) pass->samplesWritten / rate;
        std::map<int, Note> down;
        const auto finish = [&] (int pitch, double time)
        {
            if (const auto found = down.find (pitch); found != down.end())
            {
                found->second.length = juce::jmax (0.02, time - found->second.start);
                clip.notes.push_back (found->second);
                down.erase (found);
            }
        };
        for (int i = 0; i < take->count; ++i)
        {
            const auto& event = take->events[(size_t) i];
            const double time = juce::jmax (0.0, ((double) event.time / rate - clip.start) / beat);
            if (event.pitch < 0)
                while (! down.empty())
                    finish (down.begin()->first, time);
            else
            {
                finish (event.pitch, time);
                if (event.velocity > 0.0f)
                    down[event.pitch] = { time, 0.1, event.pitch, event.velocity };
            }
        }
        while (! down.empty())
            finish (down.begin()->first, clip.length / beat);
        std::sort (clip.notes.begin(), clip.notes.end(), [] (const Note& a, const Note& b) { return a.start < b.start; });
        if (start >= 0 && ! clip.notes.empty())
            played.emplace_back (take->trackId, std::move (clip));
    }

    if (! recorded.empty() || ! played.empty())
    {
        edit ([&] (Project& p)
        {
            // Every time round is a take. The last one that got at least halfway goes on the track.
            const auto keep = [&] (Track& track, std::vector<Clip> takes)
            {
                size_t best = 0;
                for (size_t i = 0; i < takes.size(); ++i)
                {
                    takes[i].id = p.nextId++;
                    if (i == 0 || takes[i].length >= 0.5 * (double) (pass->loopTo - pass->loopFrom) / rate)
                        best = i;
                    track.takes.push_back (takes[i]);
                }
                for (size_t i = 0; i < takes.size() && i <= best; ++i)    // so what a cut-short one lacks is there from the time before
                    p.useTake (track.id, takes[i].id, takes[i].start, takes[i].end());
            };
            for (const auto& [trackId, data, latency] : recorded)
            {
                auto* track = p.findTrack (trackId);
                if (track == nullptr)
                    continue;
                // Sound arrives late by the device's round trip. Skip that much, so the take lines up.
                std::vector<Clip> takes;
                const auto total = data->buffer.getNumSamples() - (juce::int64) latency;
                const int rounds = pass->roundAt (total - 1) + 1;
                for (int i = 0; i < rounds; ++i)
                {
                    const auto round = pass->goesRound() ? pass->getRound (i) : RecordPass::Round { start, 0, total };
                    const auto length = juce::jmin (round.length, total - round.from);
                    if (i > 0 && (double) length < 0.25 * rate)
                        break;   // Stop came just after the loop went round
                    Clip clip;
                    clip.name   = data->file.getFileNameWithoutExtension() + (rounds > 1 ? "." + juce::String (i + 1) : juce::String());
                    clip.file   = data->file;
                    clip.start  = (double) round.start / rate;
                    clip.offset = (double) (latency + round.from) / rate;
                    clip.length = (double) length / rate;
                    takes.push_back (std::move (clip));
                }
                keep (*track, std::move (takes));
            }
            for (auto& [trackId, whole] : played)
                if (auto* track = p.findTrack (trackId))
                {
                    std::vector<Clip> takes;
                    const int rounds = pass->roundAt (pass->samplesWritten - 1) + 1;
                    for (int i = 0; i < rounds; ++i)
                    {
                        const auto round = pass->goesRound() ? pass->getRound (i) : RecordPass::Round { start, 0, pass->samplesWritten };
                        const auto length = juce::jmin (round.length, pass->samplesWritten - round.from);
                        const double from = (double) round.from / rate / beat, to = (double) (round.from + length) / rate / beat, early = i > 0 ? 0.1 / beat : 0.0;
                        Clip clip;
                        clip.isNotes = true;
                        clip.name = track->name + " take " + juce::String (track->takes.size() + takes.size() + 1);
                        clip.start = (double) round.start / rate;
                        clip.length = (double) length / rate;
                        for (auto note : whole.notes)
                            if (note.start >= from - early && note.start < to - (i + 1 < rounds ? 0.1 / beat : 0.0))
                            {
                                // Played a touch before the loop came round: that was meant for the downbeat.
                                const double end = juce::jmin (note.start + note.length, to);
                                note.start = juce::jmax (0.0, note.start - from);
                                note.length = juce::jmax (0.02, end - from - note.start);
                                clip.notes.push_back (note);
                            }
                        if (! clip.notes.empty())
                            takes.push_back (std::move (clip));
                    }
                    keep (*track, std::move (takes));
                }
        });
    }
    if (pass->lostAudio)
        say ("The disk couldn't keep up, so part of that recording is missing. Try closing other programs, or save to a faster drive.");
    sendChangeMessage();
}

bool Session::getRecordingStart (double& seconds) const
{
    if (activePass == nullptr || activePass->startSample < 0)
        return false;
    seconds = (double) (activePass->goesRound() ? activePass->getRound (activePass->roundAt (activePass->samplesWritten)).start : activePass->startSample.load()) / engine.getSampleRate();
    return true;
}

const std::vector<float>& Session::getLiveWaveform (int trackId)
{
    return liveWaveforms[trackId];
}

//==============================================================================
Session::Levels Session::getLevels (int trackId) const
{
    const auto found = levels.find (trackId);
    return found != levels.end() ? found->second : Levels();
}

float Session::takeDevicePeak (int deviceId)
{
    const auto found = devices.find (deviceId);
    return found != devices.end() ? found->second->peak.exchange (0.0f) : 0.0f;
}

void Session::timerCallback()
{
    engine.collectGarbage();
    finishRecording();
    followTouch();
    followPlugins();
    followMeasurement();

    const bool rolling = activePass != nullptr && activePass->startSample >= 0;
    if (std::exchange (recordingNoted, rolling) != rolling
         || (dirty && revision != recoveredRevision && juce::Time::getMillisecondCounter() - lastRecovery >= (juce::uint32) backupSeconds * 1000))
        writeRecovery();

    masterLevels = { engine.masterPeakL.exchange (0.0f), engine.masterPeakR.exchange (0.0f), 0.0f,
                     engine.masterBeforeL.exchange (0.0f), engine.masterBeforeR.exchange (0.0f), engine.masterRms.left(), engine.masterRms.right() };
    for (auto& [id, channel] : channels)
        levels[id] = { channel->peakL.exchange (0.0f), channel->peakR.exchange (0.0f), channel->peakIn.exchange (0.0f),
                       channel->beforeL.exchange (0.0f), channel->beforeR.exchange (0.0f), channel->rms.left(), channel->rms.right() };

    double start = 0.0;
    if (getRecordingStart (start))
    {
        const juce::int64 written = activePass->samplesWritten;
        const int round = activePass->roundAt (written);
        if (std::exchange (liveRound, round) != round)
            liveWaveforms.clear();
        const auto count = (size_t) ((double) (written - (round > 0 ? activePass->getRound (round).from : 0)) / engine.getSampleRate() / kLiveInterval);
        for (const auto& take : activePass->takes)
        {
            auto& wave = liveWaveforms[take.trackId];
            if (wave.size() < count)
                wave.resize (count, levels[take.trackId].input);
        }
    }
}

} // namespace root
