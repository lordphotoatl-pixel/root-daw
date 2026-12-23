#include "Session.h"
#include <cmath>

namespace root
{

static juce::int64 toSamples (double seconds, double rate)    { return (juce::int64) std::llround (seconds * rate); }

static void applySettings (const Track& track, TrackChannel& channel)
{
    channel.gain        = juce::Decibels::decibelsToGain (track.gainDb, -99.0f);
    channel.pan         = track.pan;
    channel.mute        = track.mute;
    channel.solo        = track.solo;
    channel.armed       = track.armed;
    channel.monitor     = track.monitor;
    channel.input       = track.input;
    channel.stereoInput = track.stereoInput;
}

std::shared_ptr<TrackChannel> makeChannel (const Track& track)
{
    auto channel = std::make_shared<TrackChannel>();
    applySettings (track, *channel);
    return channel;
}

DeviceNodePtr makeDevice (const DeviceState& state, double sampleRate)
{
    const auto* info = findDevice (state.type);
    if (info == nullptr)
        return nullptr;
    auto node = std::make_shared<DeviceNode> (*info, sampleRate);
    node->apply (state);
    return node;
}

static std::vector<DeviceNodePtr> buildDevices (const std::vector<DeviceState>& chain, const std::function<DeviceNodePtr (const DeviceState&)>& deviceFor)
{
    std::vector<DeviceNodePtr> nodes;
    for (const auto& state : chain)
        if (auto node = deviceFor (state))
            nodes.push_back (std::move (node));
    return nodes;
}

RenderMix buildMix (const Project& project, const AudioPool& pool, double rate)
{
    const auto fresh = [rate] (const DeviceState& state) { return makeDevice (state, rate); };
    return { buildTracks (project, pool, rate, makeChannel, fresh), buildDevices (project.masterDevices, fresh),
             juce::Decibels::decibelsToGain (project.masterDb, -99.0f), project.bpm };
}

std::vector<RenderTrack> buildTracks (const Project& project, const AudioPool& pool, double rate,
                                      const std::function<std::shared_ptr<TrackChannel> (const Track&)>& channelFor,
                                      const std::function<DeviceNodePtr (const DeviceState&)>& deviceFor)
{
    std::vector<RenderTrack> result;
    for (const auto& track : project.tracks)
    {
        RenderTrack renderTrack;
        renderTrack.channel = channelFor (track);
        renderTrack.devices = buildDevices (track.devices, deviceFor);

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
                auto& last = renderTrack.clips.back();
                const auto half = juce::jmin (toSamples (0.005, rate), out.offset, last.data->buffer.getNumSamples() - last.offset - last.length, juce::jmin (last.length, out.length) / 2);
                if (half > 0)
                {
                    last.length += half;
                    last.fadeOut = half * 2;
                    out.start -= half;
                    out.offset -= half;
                    out.length += half;
                    out.fadeIn = half * 2;
                }
            }
            renderTrack.clips.push_back (std::move (out));
        }
        std::sort (renderTrack.notes.begin(), renderTrack.notes.end(), [] (const RenderNote& a, const RenderNote& b)
                   { return a.start != b.start ? a.start < b.start : a.pitch < b.pitch; });
        result.push_back (std::move (renderTrack));
    }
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
    startTimerHz (30);
}

Session::~Session()
{
    stopTimer();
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
    levels.clear();
    liveWaveforms.clear();
    missing.clear();
    tuned.clear();
    voices.clear();
    pool.clear();
    dirty = false;
    loadProjectAudio();
    rebuild();
    sendChangeMessage();
}

juce::Result Session::createProject (const juce::File& parentFolder, const juce::String& name)
{
    const auto safeName = juce::File::createLegalFileName (name.trim());
    if (safeName.isEmpty())
        return juce::Result::fail ("Give the project a name first.");

    const auto folder = parentFolder.getChildFile (safeName);
    if (folder.exists())
        return juce::Result::fail ("There is already a folder called \"" + safeName + "\" there. Choose another name.");

    if (const auto made = folder.getChildFile ("Audio").createDirectory(); made.failed())
        return juce::Result::fail ("Root can't create a folder there. " + made.getErrorMessage());

    Project fresh;
    fresh.name = name.trim();
    fresh.addTrack();
    resetFor (std::move (fresh), folder.getChildFile (safeName + ".root"));
    return save();
}

juce::Result Session::openProject (const juce::File& file)
{
    if (! file.existsAsFile())
        return juce::Result::fail (file.getFileName() + " could not be found. It may have been moved or deleted.");

    Project loaded;
    if (const auto result = Project::fromJson (file.loadFileAsString(), file.getParentDirectory(), loaded); result.failed())
        return result;

    resetFor (std::move (loaded), file);
    return juce::Result::ok();
}

juce::Result Session::save()
{
    // Write next to the real file and swap it in, so a crash can't leave half a project behind.
    juce::TemporaryFile temp (projectFile);
    if (! temp.getFile().replaceWithText (project.toJson (projectFile.getParentDirectory()))
         || ! temp.overwriteTargetFileWithTemporary())
        return juce::Result::fail ("The project couldn't be saved. Check that the disk isn't full or read-only.");

    dirty = false;
    sendChangeMessage();
    return juce::Result::ok();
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
        if (node == nullptr || node->type != device.type || std::abs (node->rate - rate) > 0.01)
            node = makeDevice (device, rate);
        else
            node->apply (device);
        if (node != nullptr)
            keptDevices[device.id] = node;
        return node;
    };
    state->tracks = buildTracks (project, pool, rate, [&] (const Track& track)
    {
        auto& channel = channels[track.id];
        if (channel == nullptr)
            channel = makeChannel (track);
        else
            applySettings (track, *channel);
        channel->keys = track.id == keysTrack || (track.armed && track.hasInstrument());
        return kept[track.id] = channel;
    }, deviceFor);
    channels = std::move (kept);
    state->masterDevices = buildDevices (project.masterDevices, deviceFor);
    devices = std::move (keptDevices);
    state->recording = activePass;
    engine.setState (std::move (state));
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
            juce::String error;
            auto data = pool.loadFile (source, rate, error);
            if (data == nullptr)
            {
                errors.add (error);
                continue;
            }
            if (! source.isAChildOf (folder))
            {
                // Copy it in, so the project folder holds everything the song needs.
                const auto copy = folder.getNonexistentChildFile (source.getFileNameWithoutExtension(), source.getFileExtension());
                if (! folder.createDirectory() || ! source.copyFileTo (copy))
                {
                    errors.add (source.getFileName() + " couldn't be copied into the project. The disk may be full.");
                    continue;
                }
                auto moved = std::make_shared<AudioData> (*data);
                moved->file = copy;
                data = moved;
            }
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
                        if (track == nullptr)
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

//==============================================================================
juce::Result Session::startRecording (int countInBars)
{
    if (isRecording() || finishingPass != nullptr)
        return juce::Result::fail ("Root is still finishing the last take.");

    auto pass = std::make_shared<RecordPass>();
    pass->latency = engine.getLatencySamples();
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
        take.channels = track.stereoInput ? 2 : 1;
        for (int number = 1; number == 1 || take.file.existsAsFile(); ++number)
            take.file = folder.getChildFile (juce::File::createLegalFileName (track.name) + " take " + juce::String (number) + ".wav");

        auto fileStream = take.file.createOutputStream();
        if (fileStream == nullptr)
            return juce::Result::fail ("Root can't write to the project's Audio folder.");

        std::unique_ptr<juce::OutputStream> stream (std::move (fileStream));
        auto writer = wav.createWriterFor (stream, juce::AudioFormatWriterOptions{}
                                                       .withSampleRate (engine.getSampleRate())
                                                       .withNumChannels (take.channels)
                                                       .withBitsPerSample (24));
        if (writer == nullptr)
            return juce::Result::fail ("Root can't record at this sample rate.");

        const int buffered = (int) (engine.getSampleRate() * 4.0);   // rides out a disk that stalls for 4 seconds
        take.writer = std::make_unique<juce::AudioFormatWriter::ThreadedWriter> (writer.release(), diskThread, buffered);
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
    std::vector<std::pair<int, AudioDataPtr>> recorded;

    for (auto& take : pass->takes)
    {
        take.writer.reset();   // writes whatever is still buffered and closes the file
        if (start < 0 || pass->samplesWritten <= pass->latency)
        {
            take.file.deleteFile();   // stopped before anything was recorded
            continue;
        }
        juce::String error;
        if (auto data = pool.loadFile (take.file, rate, error))
        {
            pool.put (data);
            recorded.emplace_back (take.trackId, data);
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
                for (const size_t i : { (size_t) 0, best })    // the first holds the run-up to the loop
                    if (i < takes.size() && (i == best || takes[0].start < takes[best].start))
                        p.useTake (track.id, takes[i].id, takes[i].start, takes[i].end());
            };
            for (const auto& [trackId, data] : recorded)
            {
                auto* track = p.findTrack (trackId);
                if (track == nullptr)
                    continue;
                // Sound arrives late by the device's round trip. Skip that much, so the take lines up.
                std::vector<Clip> takes;
                const auto total = data->buffer.getNumSamples() - (juce::int64) pass->latency;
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
                    clip.offset = (double) (pass->latency + round.from) / rate;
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

    masterLevels = { engine.masterPeakL.exchange (0.0f), engine.masterPeakR.exchange (0.0f), 0.0f };
    for (auto& [id, channel] : channels)
        levels[id] = { channel->peakL.exchange (0.0f), channel->peakR.exchange (0.0f), channel->peakIn.exchange (0.0f) };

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
