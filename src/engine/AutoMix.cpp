#include "AutoMix.h"
#include "Templates.h"
#include <juce_dsp/juce_dsp.h>
#include <mutex>
#include <thread>

namespace root::AutoMix
{

namespace
{
constexpr const char* kStrip = "echo.channel";

/** What each role gets. Levels are of the track by itself, in LUFS, so that they add up to a mix with room for mastering. */
struct Recipe
{
    float level;
    float side;                    // how far from the middle, for a track that isn't in stereo already
    float lowCut;                  // Hz
    float press;                   // compression, 0 to 1. Below zero: no strip at all
    float body, presence, air;     // dB
    float warmth, deEss;
};
const Recipe& recipeOf (Role role)
{
    static const std::array<Recipe, 15> recipes {{
        /* kit        */ { -20.5f, 0.00f,  25.0f, 0.22f,  0.0f, 1.0f, 1.5f, 0.10f, 0.0f },
        /* kick       */ { -22.5f, 0.00f,  25.0f, 0.15f, -1.5f, 1.5f, 0.0f, 0.10f, 0.0f },
        /* snare      */ { -24.5f, 0.00f, 100.0f, 0.25f,  0.5f, 1.5f, 1.0f, 0.10f, 0.0f },
        /* clap       */ { -27.0f, 0.00f, 150.0f, 0.15f, -1.0f, 1.0f, 1.0f, 0.00f, 0.0f },
        /* hats       */ { -32.0f, 0.18f, 280.0f, 0.10f, -2.0f, 0.0f, 1.0f, 0.00f, 0.0f },
        /* percussion */ { -31.0f, 0.32f, 160.0f, 0.15f, -1.0f, 0.5f, 1.0f, 0.00f, 0.0f },
        /* bass       */ { -22.0f, 0.00f,  28.0f, 0.35f, -1.5f, 1.0f, 0.0f, 0.15f, 0.0f },
        /* lead       */ { -25.5f, 0.00f, 130.0f, 0.20f, -1.0f, 1.0f, 0.5f, 0.05f, 0.0f },
        /* voice      */ { -20.0f, 0.00f,  90.0f, 0.50f, -1.0f, 2.5f, 3.0f, 0.15f, 0.4f },
        /* backing    */ { -27.0f, 0.38f, 150.0f, 0.55f, -2.5f, 1.0f, 3.5f, 0.10f, 0.5f },
        /* keys       */ { -26.0f, 0.14f, 110.0f, 0.18f, -2.0f, 0.5f, 0.5f, 0.05f, 0.0f },
        /* guitar     */ { -26.0f, 0.34f, 100.0f, 0.22f, -1.5f, 1.0f, 0.5f, 0.05f, 0.0f },
        /* pad        */ { -28.0f, 0.00f, 150.0f, 0.10f, -2.5f, 0.0f, 1.0f, 0.00f, 0.0f },
        /* effect     */ { -31.0f, 0.00f, 120.0f, -1.0f,  0.0f, 0.0f, 0.0f, 0.00f, 0.0f },
        /* other      */ { -26.0f, 0.12f,  90.0f, 0.15f, -1.0f, 0.5f, 0.5f, 0.00f, 0.0f } }};
    return recipes[(size_t) role];
}

/** What there is to know about a stretch of sound. */
struct Heard
{
    float loudness = -70.0f, peakDb = -70.0f;
    float width = 0.0f;            // how much of it differs between left and right, 0 to 1
    float mud = 0.0f;              // 200 to 500 Hz against everything from there up to 5 kHz, in dB
    float bright = 0.0f;           // 5 kHz and up against 500 Hz to 5 kHz, in dB
    float low = 0.0f;              // how much of all of it is below 150 Hz, 0 to 1
};

Heard analyse (const juce::File& file)
{
    Heard heard;
    juce::WavAudioFormat format;
    const std::unique_ptr<juce::AudioFormatReader> reader (format.createReaderFor (file.createInputStream().release(), true));
    if (reader == nullptr || reader->lengthInSamples < 4096)
        return heard;
    juce::AudioBuffer<float> sound (2, (int) reader->lengthInSamples);
    reader->read (&sound, 0, sound.getNumSamples(), 0, true, true);

    constexpr int order = 12, size = 1 << order;
    juce::dsp::FFT fft (order);
    juce::dsp::WindowingFunction<float> window ((size_t) size, juce::dsp::WindowingFunction<float>::hann, false);
    std::vector<float> data ((size_t) size * 2);
    std::array<double, 5> bands {};    // below 150, 200 to 500, 500 to 5000, above, and all
    double middle = 0.0, sides = 0.0;
    const double perBin = reader->sampleRate / size;
    for (int at = 0; at + size <= sound.getNumSamples(); at += size)
    {
        std::fill (data.begin(), data.end(), 0.0f);
        for (int n = 0; n < size; ++n)
        {
            const float l = sound.getSample (0, at + n), r = sound.getSample (1, at + n);
            data[(size_t) n] = 0.5f * (l + r);
            middle += (double) (l + r) * (l + r);
            sides  += (double) (l - r) * (l - r);
        }
        window.multiplyWithWindowingTable (data.data(), (size_t) size);
        fft.performFrequencyOnlyForwardTransform (data.data());
        for (int bin = 1; bin < size / 2; ++bin)
        {
            const double hz = bin * perBin, power = (double) data[(size_t) bin] * data[(size_t) bin];
            bands[4] += power;
            if (hz < 150.0)                     bands[0] += power;
            else if (hz >= 200.0 && hz < 500.0) bands[1] += power;
            else if (hz >= 500.0 && hz < 5000.0) bands[2] += power;
            else if (hz >= 5000.0)              bands[3] += power;
        }
    }
    const auto ratio = [] (double a, double b) { return (float) (10.0 * std::log10 ((a + 1.0e-9) / (b + 1.0e-9))); };
    heard.width = (float) (sides / (middle + sides + 1.0e-12));
    heard.mud = ratio (bands[1], bands[2]);
    heard.bright = ratio (bands[3], bands[2]);
    heard.low = (float) (bands[0] / (bands[4] + 1.0e-12));
    return heard;
}

/** The stretch in which a track plays the most, up to 24 seconds of it. */
juce::Range<double> busiestPart (const std::vector<const Track*>& tracks, double end)
{
    constexpr double most = 24.0;
    double best = -1.0, start = 0.0;
    for (const auto* from : tracks)
        for (const auto& candidate : from->clips)
        {
            double played = 0.0;
            for (const auto* track : tracks)
                for (const auto& clip : track->clips)
                    played += juce::jmax (0.0, juce::jmin (clip.end(), candidate.start + most) - juce::jmax (clip.start, candidate.start));
            if (played > best + 0.01)
            {
                best = played;
                start = candidate.start;
            }
        }
    return { start, juce::jmin (end, start + most) };
}

bool isAutomated (const Track& track, const Control& control)
{
    return std::any_of (track.automation.begin(), track.automation.end(), [&] (const AutoLane& lane) { return lane.control == control && ! lane.points.empty(); });
}

bool hasWord (const juce::String& name, std::initializer_list<const char*> words)
{
    return std::any_of (words.begin(), words.end(), [&] (const char* word) { return name.contains (word); });
}

/** A strip set for a role, and for what was heard of this very track. */
DeviceState makeStrip (Role role, const Heard& heard)
{
    const auto& r = recipeOf (role);
    const auto* info = findDevice (kStrip);
    auto strip = makeDeviceState (*info);
    const auto set = [&] (const char* id, float t)
    {
        if (const int knob = info->findParam (id); knob >= 0)
            strip.values[(size_t) knob] = juce::jlimit (0.0f, 1.0f, t);
    };
    // More is taken out where there's too much of it, and less added to what's bright already.
    float body = r.body, air = r.air, presence = r.presence, lowCut = r.lowCut;
    if (heard.mud > 3.0f)
        body -= juce::jmin (3.0f, (heard.mud - 3.0f) * 0.5f);
    else if (heard.mud < -9.0f)
        body = juce::jmin (body + 1.5f, 1.0f);
    if (heard.bright > -8.0f)
    {
        air *= 0.3f;
        presence *= 0.6f;
    }
    if (heard.low > 0.5f && role != Role::hats)
        lowCut = juce::jmin (lowCut, 40.0f);       // it lives down there, whatever it's called
    set ("lowcut", std::sqrt ((lowCut - 20.0f) / 280.0f));
    set ("gate", 0.0f);
    set ("deess", r.deEss);
    set ("comp", r.press);
    set ("body", (body + 9.0f) / 18.0f);
    set ("presence", (presence + 9.0f) / 18.0f);
    set ("air", air / 12.0f);
    set ("warmth", r.warmth);
    return strip;
}

/** After the tuning and before any room, so that the room isn't squeezed. */
int findPlace (const Track& track)
{
    int at = (int) track.devices.size();
    for (int i = 0; i < (int) track.devices.size(); ++i)
        if (const auto* info = findDevice (track.devices[(size_t) i].type); info != nullptr && info->kind == DeviceKind::effect
                                                                               && (info->id == "echo.space" || info->id == "echo.double" || info->section == "Reverb" || info->section == "Delay" || info->category.containsIgnoreCase ("reverb")))
            return i;
    return at;
}
} // namespace

//==============================================================================
Role findRole (const Project& project, const Track& track)
{
    const auto name = " " + track.name.toLowerCase().replaceCharacters ("-_.", "   ") + " ";
    const bool sung = ! track.hasInstrument();
    if (hasWord (name, { "ad lib", "adlib", "backing", "back voc", "bgv", " bv", "double", "harmon", "choir voc", "stack", "gang" }) && ! hasWord (name, { "harmonica", "harmonium", "double bass" }))
        return Role::backing;
    if (hasWord (name, { "vocal", "vox", "voice", "verse voc", "singer", "rapper", "lead voc", "hook voc" }) && sung)
        return Role::voice;
    if (hasWord (name, { "drum kit", " kit ", "drums", "drum loop", "break", " beat " }))
        return Role::kit;
    if (hasWord (name, { "kick", " bd " }))
        return Role::kick;
    if (hasWord (name, { "snare", " sd ", "rim" }))
        return Role::snare;
    if (hasWord (name, { "clap", "snap" }))
        return Role::clap;
    if (hasWord (name, { "hat", "cymbal", "ride", "crash", "shaker", "tambourine" }))
        return Role::hats;
    if (hasWord (name, { "808", "bass", " sub ", "log drum" }))
        return Role::bass;
    if (hasWord (name, { "perc", "conga", "bongo", "tom ", "toms", "cowbell", "clave", "timbale", "stomp", "tabla" }))
        return Role::percussion;
    if (hasWord (name, { "riser", "fx", "effect", "sweep", "impact", "noise", "rain", "siren", "vinyl" }))
        return Role::effect;
    if (hasWord (name, { "pad", "strings", "choir", "atmos", "drone", "violins" }))
        return Role::pad;
    if (hasWord (name, { "guitar", " gtr", "banjo", "mandolin", "uke" }))
        return Role::guitar;
    if (hasWord (name, { "lead", "melody", "topline", "solo", "horn", "trumpet", "sax", "flute", "whistle", "harmonica" }))
        return Role::lead;
    if (hasWord (name, { "piano", "keys", "organ", "chord", "rhodes", "clav", "synth", "stab", "pluck", "bell", "vibes" }))
        return Role::keys;
    if (Templates::playsDrums (project, track))
        return std::any_of (track.devices.begin(), track.devices.end(), [] (const DeviceState& d) { const auto* info = findDevice (d.type); return info != nullptr && info->surface == "pads"; }) ? Role::kit : Role::percussion;
    for (const auto& device : track.devices)
        if (const auto* info = findDevice (device.type))
        {
            const auto what = (info->category + " " + info->section).toLowerCase();
            if (info->kind == DeviceKind::instrument)
                return what.contains ("bass") ? Role::bass : what.contains ("pad") || what.contains ("string") ? Role::pad : what.contains ("lead") ? Role::lead : what.contains ("guitar") ? Role::guitar : Role::keys;
            if (info->look == "amp")
                return Role::guitar;
            if (info->id == "echo.tune")
                return Role::voice;
        }
    return Role::other;
}

std::vector<Advice> listen (const Project& project, double rate, const Build& build, const std::function<bool (double)>& progress)
{
    struct Job { Advice advice; Heard raw, treated; bool stays = false; };
    std::vector<Job> jobs;
    for (const auto& track : project.tracks)
        if (! track.isGroup && ! track.mute && ! track.clips.empty())
            jobs.push_back ({ { track.id, findRole (project, track), {}, {}, {} }, {}, {} });
    // Only one can be in front. With several called a voice, the first is the singer and the rest stand behind.
    if (jobs.empty())
        return {};

    std::atomic<size_t> next { 0 };
    std::atomic<int> done { 0 };
    std::atomic<bool> stop { false };
    const double steps = (double) jobs.size() * 2.0 + 1.0;
    std::mutex telling;
    const auto tell = [&]
    {
        const std::lock_guard lock (telling);
        if (! progress ((double) ++done / steps))
            stop = true;
    };
    const auto render = [&] (const Project& what, juce::Range<double> place) -> Heard
    {
        auto mix = build (what);
        if (! mix.has_value())
        {
            stop = true;
            return {};
        }
        const juce::TemporaryFile file (".wav");
        ExportSettings settings;
        settings.file = file.getFile();
        settings.start = place.getStart();
        settings.end = place.getEnd();
        settings.bitsPerSample = 32;
        const auto result = exportMix (std::move (*mix), rate, settings, [&] (double) { return ! stop.load(); });
        if (result.result.failed())
            return {};
        auto heard = analyse (file.getFile());
        heard.loudness = result.loudness;
        heard.peakDb = juce::Decibels::gainToDecibels (result.peak, -70.0f);
        return heard;
    };
    const auto alone = [&] (const Job& job)
    {
        auto one = isolateTrack (project, job.advice.track);
        auto& track = *one.findTrack (job.advice.track);
        track.gainDb = 0.0f;
        track.sends.clear();
        std::erase_if (track.automation, [] (const AutoLane& lane) { return lane.control == Control::volume() || lane.control == Control::pan(); });
        if (std::abs (track.pan) < 0.05f)
            track.pan = 0.0f;
        return one;
    };
    const auto work = [&]
    {
        for (size_t i; (i = next++) < jobs.size() && ! stop;)
        {
            auto& job = jobs[i];
            const auto& track = *project.findTrack (job.advice.track);
            const auto place = busiestPart ({ &track }, project.getLength());
            auto one = alone (job);
            job.raw = render (one, place);
            tell();
            if (stop || job.raw.loudness <= -69.0f)
            {
                tell();
                continue;
            }
            const auto& recipe = recipeOf (job.advice.role);
            const bool hasStrip = std::any_of (track.devices.begin(), track.devices.end(), [] (const DeviceState& d) { return d.type == kStrip; });
            if (recipe.press >= 0.0f && ! hasStrip && (int) track.devices.size() < Project::kMaxDevices)
            {
                // The strip works by level, so it gets to hear the track at a sensible one.
                auto strip = makeStrip (job.advice.role, job.raw);
                strip.inDb = juce::jlimit (-24.0f, 24.0f, -20.0f - job.raw.loudness);
                strip.id = one.nextId++;
                auto& its = *one.findTrack (track.id);
                its.devices.insert (its.devices.begin() + findPlace (its), strip);
                job.treated = render (one, place);
                job.advice.strip = strip;
            }
            else
                job.treated = job.raw;
            tell();
        }
    };
    std::vector<std::thread> threads;
    for (int i = 0; i < juce::jlimit (1, 3, juce::SystemStats::getNumCpus() - 1); ++i)
        threads.emplace_back (work);
    for (auto& thread : threads)
        thread.join();
    if (stop)
        return {};

    // Levels, and places: one to the left, the next of its kind to the right.
    std::map<Role, int> met;
    std::vector<Advice> all;
    for (auto& job : jobs)
    {
        if (job.treated.loudness <= -69.0f)
            continue;
        const auto& track = *project.findTrack (job.advice.track);
        const auto& recipe = recipeOf (job.advice.role);
        if (! isAutomated (track, Control::volume()))
        {
            float gain = recipe.level - job.treated.loudness;
            gain = juce::jmin (gain, -5.0f - job.treated.peakDb);          // however quiet it is on average, its loudest moment has to fit
            job.advice.gainDb = juce::jlimit (-40.0f, 12.0f, gain);
        }
        const int turn = met[job.advice.role]++;
        if (! isAutomated (track, Control::pan()) && std::abs (track.pan) < 0.05f && recipe.side > 0.0f)
        {
            float side = recipe.side * (turn % 2 == 0 ? 1.0f : -1.0f) * (turn >= 2 ? 1.5f : 1.0f);
            if (job.advice.role == Role::keys || job.advice.role == Role::hats)
                side = -side;                                              // keys across from the guitar, hats across from the shaker
            if (job.raw.width > 0.12f)
                side *= 0.4f;                                              // it has two sides of its own already
            job.advice.pan = side;
        }
        all.push_back (std::move (job.advice));
    }

    // Then all of it together, to leave room for mastering.
    auto whole = project;
    AutoMix::apply (whole, all);
    whole.masterDevices.clear();
    std::vector<const Track*> tracks;
    for (const auto& track : whole.tracks)
        if (! track.isGroup && ! track.mute)
            tracks.push_back (&track);
    whole.masterDb = 0.0f;
    const auto together = render (whole, busiestPart (tracks, whole.getLength()));
    if (stop)
        return {};
    const float down = juce::jlimit (-12.0f, 3.0f, juce::jmin (-17.0f - together.loudness, -3.0f - together.peakDb));
    if (together.loudness > -69.0f)
        for (auto& advice : all)
            if (advice.gainDb.has_value())
                advice.gainDb = juce::jlimit (-60.0f, 12.0f, *advice.gainDb + down);
    progress (1.0);
    return all;
}

void apply (Project& project, const std::vector<Advice>& all)
{
    for (const auto& advice : all)
        if (auto* track = project.findTrack (advice.track))
        {
            if (advice.gainDb.has_value())
                track->gainDb = *advice.gainDb;
            if (advice.pan.has_value())
                track->pan = *advice.pan;
            if (advice.strip.has_value() && (int) track->devices.size() < Project::kMaxDevices)
            {
                auto strip = *advice.strip;
                strip.id = project.nextId++;
                track->devices.insert (track->devices.begin() + findPlace (*track), std::move (strip));
            }
        }
}

} // namespace root::AutoMix
