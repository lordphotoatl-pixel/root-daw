#include "Export.h"
#include <cmath>
#include <deque>
#include <set>

namespace root
{

/** Holds peaks under a ceiling by turning down just before they arrive. */
class PeakLimiter
{
public:
    PeakLimiter (double rate, float ceilingToKeep)
        : ceiling (ceilingToKeep), spread ((int) (rate * 0.004)), delay (spread + 8), release ((float) (1.0 - std::exp (-1.0 / (0.08 * rate))))
    {
        waiting.assign ((size_t) delay, {});
        averaged.assign ((size_t) spread, 1.0f);
        sum = spread;
    }

    int getDelay() const    { return delay; }

    /** Takes one sample in, and gives back the one from `delay` samples ago. */
    void process (float& left, float& right)
    {
        const float peak = juce::jmax (peaks[0].process (left), peaks[1].process (right));
        const float needed = peak > ceiling ? ceiling / peak : 1.0f;
        while (! lowest.empty() && lowest.back().second >= needed)
            lowest.pop_back();
        lowest.emplace_back (now, needed);
        if (lowest.front().first <= now - delay)
            lowest.pop_front();
        gain = juce::jmin (lowest.front().second, gain + release * (1.0f - gain));

        auto& oldest = averaged[(size_t) (now % spread)];
        sum += gain - oldest;
        oldest = gain;
        const auto applied = (float) (sum / spread);

        auto& slot = waiting[(size_t) (now % delay)];
        std::swap (slot.first, left);
        std::swap (slot.second, right);
        left *= applied;
        right *= applied;
        ++now;
    }

private:
    const float ceiling;
    const int spread, delay;
    const float release;
    std::array<TruePeak, 2> peaks;
    std::vector<std::pair<float, float>> waiting;
    std::deque<std::pair<juce::int64, float>> lowest;
    std::vector<float> averaged;
    double sum = 0.0;
    float gain = 1.0f;
    juce::int64 now = 0;
};

//==============================================================================
/** Stereo sound on its way through an export, on disk so a long song doesn't have to fit in memory. */
class RoughFile
{
public:
    explicit RoughFile (const juce::File& beside) : temp (beside), stream (temp.getFile().createOutputStream()) {}
    ~RoughFile()
    {
        map.reset();      // Windows can't delete a file that's still mapped
        stream.reset();
    }
    bool isOpen() const    { return stream != nullptr; }
    bool write (const float* interleaved, int frames)    { return stream->write (interleaved, (size_t) frames * 2 * sizeof (float)); }

    /** Call when everything has been written, then read it with get(). */
    bool finish()
    {
        stream->flush();
        const bool good = stream->getStatus().wasOk();
        stream.reset();
        map = std::make_unique<juce::MemoryMappedFile> (temp.getFile(), juce::MemoryMappedFile::readOnly);
        length = (juce::int64) (map->getSize() / (2 * sizeof (float)));
        return good && map->getData() != nullptr;
    }
    const float* get() const            { return static_cast<const float*> (map->getData()); }
    juce::int64 getLength() const       { return length; }

private:
    juce::TemporaryFile temp;
    std::unique_ptr<juce::FileOutputStream> stream;
    std::unique_ptr<juce::MemoryMappedFile> map;
    juce::int64 length = 0;
};

juce::String getExtension (ExportSettings::Format format)
{
    return format == ExportSettings::Format::flac ? ".flac" : format == ExportSettings::Format::ogg ? ".ogg" : ".wav";
}

ExportResult exportMix (RenderMix mix, double sampleRate,
                        const ExportSettings& settings, const std::function<bool (double)>& progress)
{
    ExportResult outcome;
    const auto fail = [&] (const juce::String& message)
    {
        outcome.result = juce::Result::fail (message);
        return outcome;
    };
    const juce::String full ("The export stopped because the disk is full or was disconnected.");

    const auto first = (juce::int64) std::llround (settings.start * sampleRate);
    const auto last  = (juce::int64) std::llround (settings.end * sampleRate);
    if (last <= first)
        return fail ("There is nothing to export yet.");

    const juce::ScopedNoDenormals noDenormals;
    constexpr int block = MixRenderer::kMaxBlock;
    std::array<float, 2 * block> pairs;
    auto rough = std::make_unique<RoughFile> (settings.file);
    if (! rough->isOpen())
        return fail ("Root can't write to that folder.");

    // First the mix itself, just as it plays.
    {
        MixRenderer mixer;
        mixer.prepare (sampleRate);
        std::array<double, block> mixL {}, mixR {};
        auto toSkip = (juce::int64) mix.master.latency();    // what the master's machines put out before the song reaches the end of them
        const auto songEnd = last + toSkip;
        const auto latest = settings.tail ? songEnd + (juce::int64) (sampleRate * 12.0) : songEnd;
        int quiet = 0;
        for (auto position = first; position < latest;)
        {
            const bool playing = position < last, inTail = position >= songEnd;
            const int count = (int) juce::jmin ((juce::int64) block, (inTail ? latest : playing ? last : songEnd) - position);
            mixL.fill (0.0);
            mixR.fill (0.0);
            const auto context = MixRenderer::contextAt (position, sampleRate, mix.bpm, playing, mix.beatsPerBar, mix.beatUnit);
            // Without a tail, what follows the end is only there to push the last of the song through the master.
            mixer.render (mix.tracks, context, position, count, playing || settings.tail, 1.0f, 0.0f, nullptr, 0, 0, NoteBuffer(), mixL.data(), mixR.data(), { &mix.master });
            mixer.processMaster (mix.master, context, position, count, mixL.data(), mixR.data());
            mixer.applyMasterGain (mix.master, mix.masterGain, position, count, mixL.data(), mixR.data());

            const int skip = (int) juce::jmin (toSkip, (juce::int64) count);
            toSkip -= skip;
            float loudest = 0.0f;
            for (int n = skip; n < count; ++n)
            {
                const float l = (float) mixL[(size_t) n], r = (float) mixR[(size_t) n];
                pairs[(size_t) (n - skip) * 2] = l;
                pairs[(size_t) (n - skip) * 2 + 1] = r;
                loudest = juce::jmax (loudest, std::abs (l), std::abs (r));
            }
            outcome.peak = juce::jmax (outcome.peak, loudest);
            if (inTail)
            {
                quiet = loudest < 0.0001f ? quiet + count : 0;   // under -80 dB
                if (quiet > sampleRate * 0.5)
                    break;
            }
            if (! rough->write (pairs.data(), count - skip))
                return fail (full);
            if (! progress (0.8 * juce::jmin (1.0, (double) (position - first) / (double) (last - first))))
                return fail ("Export cancelled.");
            position += count;
        }
    }
    mix = {};
    if (! rough->finish())
        return fail (full);

    // Then the sample rate.
    const double rate = settings.sampleRate > 0.0 ? settings.sampleRate : sampleRate;
    if (std::abs (rate - sampleRate * settings.speed) > 0.01)
    {
        auto converted = std::make_unique<RoughFile> (settings.file);
        if (! converted->isOpen())
            return fail (full);
        const RateConverter converter (sampleRate * settings.speed, rate);
        const auto length = converter.getLength (rough->getLength());
        for (juce::int64 at = 0; at < length; at += block)
        {
            const int count = (int) juce::jmin ((juce::int64) block, length - at);
            for (int n = 0; n < count; ++n)
                for (int ch = 0; ch < 2; ++ch)
                    pairs[(size_t) (n * 2 + ch)] = converter.at (at + n, rough->get() + ch, rough->getLength(), 2);
            if (! converted->write (pairs.data(), count))
                return fail (full);
            if (! progress (0.8 + 0.06 * (double) at / (double) length))
                return fail ("Export cancelled.");
        }
        if (! converted->finish())
            return fail (full);
        rough = std::move (converted);
    }

    // Then the level. If the peaks are in the way, they are limited, and what that costs is made up for.
    const auto length = rough->getLength();
    const float ceiling = juce::Decibels::decibelsToGain (settings.ceilingDb);
    float gain = 1.0f;
    bool limiting = false;
    Loudness meter;
    meter.prepare (rate);

    /** Runs the finished sound past, a block at a time. Stops early if use() returns false. */
    const auto runThrough = [&] (const std::function<bool (int count, juce::int64 at)>& use)
    {
        PeakLimiter limiter (rate, ceiling * 0.995f);
        meter.reset();
        const int late = limiting ? limiter.getDelay() : 0;
        int filled = 0;
        for (juce::int64 at = -late; at < length; ++at)
        {
            const auto from = at + late;
            float l = from < length ? rough->get()[from * 2] * gain : 0.0f, r = from < length ? rough->get()[from * 2 + 1] * gain : 0.0f;
            if (limiting)
                limiter.process (l, r);
            if (at < 0)
                continue;
            pairs[(size_t) filled * 2] = l;
            pairs[(size_t) filled * 2 + 1] = r;
            meter.process (&l, &r, 1);
            if (++filled == block || at == length - 1)
            {
                if (! use (filled, at))
                    return false;
                filled = 0;
            }
        }
        return true;
    };

    if (settings.loudness.has_value())
    {
        const auto measure = [&] (double from) { return runThrough ([&] (int, juce::int64 at) { return progress (from + 0.008 * (double) at / (double) length); }); };
        if (! measure (0.86))
            return fail ("Export cancelled.");
        if (meter.getIntegrated() > Loudness::kSilence + 0.1f)
        {
            float wanted = juce::jmin (*settings.loudness - meter.getIntegrated(), 40.0f);
            gain = juce::Decibels::decibelsToGain (wanted, -200.0f);
            limiting = meter.getTruePeak() + wanted > settings.ceilingDb;
            for (int i = 0; limiting && i < 7; ++i)
            {
                if (! measure (0.88 + i * 0.008))
                    return fail ("Export cancelled.");
                const float missing = *settings.loudness - meter.getIntegrated();
                if (std::abs (missing) < 0.1f)
                    break;
                wanted += juce::jlimit (-6.0f, 6.0f, missing * 1.4f);   // the limiter takes some of it back
                gain = juce::Decibels::decibelsToGain (wanted, -200.0f);
            }
        }
    }

    // Last, the file. It's written beside the real one, so cancelling never destroys an earlier export.
    juce::TemporaryFile temp (settings.file);
    {
        std::unique_ptr<juce::OutputStream> stream (temp.getFile().createOutputStream());
        if (stream == nullptr)
            return fail ("Root can't write to that folder.");
        const bool flac = settings.format == ExportSettings::Format::flac, ogg = settings.format == ExportSettings::Format::ogg;
        const int bits = ogg ? 16 : flac ? juce::jmin (24, settings.bitsPerSample) : settings.bitsPerSample;
        const auto options = juce::AudioFormatWriterOptions{}.withSampleRate (rate).withNumChannels (2).withBitsPerSample (bits).withQualityOptionIndex (ogg ? 8 : 0);
        juce::WavAudioFormat wavFormat;
        juce::FlacAudioFormat flacFormat;
        juce::OggVorbisAudioFormat oggFormat;
        auto& format = flac ? static_cast<juce::AudioFormat&> (flacFormat) : ogg ? static_cast<juce::AudioFormat&> (oggFormat) : wavFormat;
        auto writer = format.createWriterFor (stream, options);
        if (writer == nullptr)
            return fail ("Root can't export at this sample rate.");

        juce::AudioBuffer<float> output (2, block);
        juce::Random random (1);
        const float step = ogg ? 0.0f : bits == 16 ? 1.0f / 32768.0f : bits == 24 ? 1.0f / 8388608.0f : 0.0f;
        const float dither = settings.dither ? step : 0.0f;
        // JUCE's writers cut off what doesn't fit in the last bit, so half a step more makes that rounding.
        bool wrote = true;
        const bool finished = runThrough ([&] (int count, juce::int64 at)
        {
            for (int ch = 0; ch < 2; ++ch)
                for (int n = 0; n < count; ++n)
                    output.setSample (ch, n, pairs[(size_t) (n * 2 + ch)] + step * 0.5f + (dither > 0.0f ? dither * (random.nextFloat() - random.nextFloat()) : 0.0f));
            wrote = writer->writeFromAudioSampleBuffer (output, 0, count);
            return wrote && progress (0.94 + 0.06 * (double) at / (double) length);
        });
        if (! finished)
            return fail (wrote ? juce::String ("Export cancelled.") : full);
    }
    outcome.loudness = meter.getIntegrated();
    outcome.truePeakDb = meter.getTruePeak();

    if (! temp.overwriteTargetFileWithTemporary())
        return fail ("Root couldn't replace " + settings.file.getFileName() + ". It may be open in another program.");
    return outcome;
}

//==============================================================================
Project isolateTrack (const Project& project, int trackId, bool throughMaster)
{
    auto alone = project;
    auto plain = project;                        // only the ways that sound goes, not what sets off what
    for (auto& track : plain.tracks)
        for (auto& device : track.devices)
            device.sidechain = 0;
    const auto graph = plain.makeGraph();
    // canConnect says no exactly when the far end leads back to the near one.
    const auto leadsTo = [&] (int from, int to) { return from != to && ! graph.canConnect (to, from); };

    std::set<int> feeding, after, listenedTo;
    for (const auto& track : project.tracks)
    {
        if (leadsTo (track.id, trackId))
            feeding.insert (track.id);
        if (leadsTo (trackId, track.id))
            after.insert (track.id);
    }

    // Whatever sets off a device that's still in use stays too, but isn't heard.
    std::vector<int> toCheck { trackId };
    toCheck.insert (toCheck.end(), feeding.begin(), feeding.end());
    toCheck.insert (toCheck.end(), after.begin(), after.end());
    const auto listen = [&] (const std::vector<DeviceState>& chain)
    {
        for (const auto& device : chain)
            if (device.sidechain != 0 && listenedTo.insert (device.sidechain).second)
                for (const auto& track : project.tracks)
                    if (track.id == device.sidechain || leadsTo (track.id, device.sidechain))
                    {
                        listenedTo.insert (track.id);
                        toCheck.push_back (track.id);
                    }
    };
    if (throughMaster)
        listen (project.masterDevices);
    for (size_t i = 0; i < toCheck.size(); ++i)
        if (const auto* track = project.findTrack (toCheck[i]))
            listen (track->devices);

    std::erase_if (alone.tracks, [&] (const Track& t) { return t.id != trackId && feeding.count (t.id) == 0 && after.count (t.id) == 0 && listenedTo.count (t.id) == 0; });
    for (auto& track : alone.tracks)
    {
        track.solo = false;
        if (track.id == trackId || after.count (track.id) > 0)
            continue;
        const auto stays = [&] (int target) { return target == trackId || feeding.count (target) > 0 || (listenedTo.count (target) > 0 && after.count (target) == 0); };
        if (! stays (track.output))
            track.output = DirectOut::to (0);    // out of the mix: nothing in a file goes there
        std::erase_if (track.sends, [&] (const Send& send) { return ! stays (send.target); });
    }
    for (auto& vca : alone.vcas)
        vca.solo = false;
    if (! throughMaster)
    {
        alone.masterDevices.clear();
        alone.masterAutomation.clear();
        alone.masterDb = 0.0f;
    }
    alone.tidy();
    return alone;
}

std::vector<int> getStemGroups (const Project& project)
{
    std::vector<int> ids;
    for (const auto& group : project.tracks)
        if (group.isGroup && ! group.mute && std::any_of (project.tracks.begin(), project.tracks.end(), [&] (const Track& t) { return t.output == group.id || t.findSend (group.id) != nullptr; }))
            ids.push_back (group.id);
    return ids;
}

bool usesHardware (const Project& project)
{
    const auto goesOut = [] (const std::vector<DeviceState>& chain)
    {
        return std::any_of (chain.begin(), chain.end(), [] (const DeviceState& d) { const auto* info = findDevice (d.type); return ! d.bypass && info != nullptr && info->goesOutside; });
    };
    return goesOut (project.masterDevices) || std::any_of (project.tracks.begin(), project.tracks.end(), [&] (const Track& t) { return ! t.mute && goesOut (t.devices); });
}

std::vector<int> getStemTracks (const Project& project)
{
    std::vector<int> ids;
    for (const auto& track : project.tracks)
        if (! track.isGroup && ! track.mute && ! track.clips.empty())
            ids.push_back (track.id);
    return ids;
}

} // namespace root
