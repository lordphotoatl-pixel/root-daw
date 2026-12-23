#include "EchoMachines.h"
#include "Ranges.h"

namespace root
{

using namespace dsp;

namespace
{

constexpr const char* kScaleNames = "Major|Minor|Pentatonic|Blues|All notes";
constexpr std::array<std::uint16_t, 5> kScales { 0b101010110101, 0b010110101101, 0b010010101001, 0b010011101001, 0b111111111111 };   // bit 0 = the key itself

bool inScale (int note, int key, int scale)    { return (kScales[(size_t) scale] >> (((note - key) % 12 + 12) % 12)) & 1; }

int nearestInScale (float note, int key, int scale)
{
    int best = juce::roundToInt (note);
    float distance = 100.0f;
    for (int candidate = (int) note - 6; candidate <= (int) note + 7; ++candidate)
        if (inScale (candidate, key, scale) && std::abs ((float) candidate - note) < distance)
        {
            distance = std::abs ((float) candidate - note);
            best = candidate;
        }
    return best;
}

/** Counts notes of the scale up or down from one. */
int stepInScale (int note, int steps, int key, int scale)
{
    const int direction = steps < 0 ? -1 : 1;
    for (int left = std::abs (steps); left > 0;)
        if (note += direction; inScale (note, key, scale))
            --left;
    return note;
}

float decibels (float gain)    { return 20.0f * std::log10 (std::max (gain, 1.0e-6f)); }
float gainOf (float db)        { return std::pow (10.0f, db * 0.05f); }

//==============================================================================
/** Pulls singing onto the notes of a key, from a gentle nudge to a hard snap. Keeps the voice's own character. */
class Tune : public DeviceProcessor
{
public:
    enum Knob { key, scale, speed, amount, human, formant, shift, mix, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        choiceRange ("key", "Key", 12, 0, kKeyNames), choiceRange ("scale", "Scale", 5, 0, kScaleNames),
        { "speed", "Speed", 0.0f, 0.4f, 0.4f, 0.03f, "s" },   { "amount", "Amount", 0.0f, 1.0f, 1.0f, 1.0f, "%" },
        { "human", "Human", 0.0f, 1.0f, 1.0f, 0.25f, "%" },   { "formant", "Throat", -7.0f, 7.0f, 1.0f, 0.0f, "st" },
        { "shift", "Shift", -12.0f, 12.0f, 1.0f, 0.0f, "st" }, { "mix", "Mix", 0.0f, 1.0f, 1.0f, 1.0f, "%" } }};

    explicit Tune (double sampleRate) : rate (sampleRate)
    {
        tracker.prepare (rate);
        shifter.prepare (rate);
        for (auto& line : dry)
            line.prepare (0.05, rate);
        for (auto& s : shown)
            s = 0.0f;
    }
    void reset() override
    {
        tracker.reset();
        shifter.reset();
        for (auto& line : dry)
            line.clear();
        correction = 0.0f;
        target = 0;
    }
    int latency() const noexcept override    { return shifter.latency(); }

    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        const int root = kRanges[key].choice (v[key]), notes = kRanges[scale].choice (v[scale]);
        const float strength = get (amount), loose = get (human), fixed = get (shift), wet = get (mix);
        const float slow = smoothingFor (get (speed), rate), relaxed = smoothingFor (get (speed) + 0.25 * loose, rate);
        const double throat = std::exp2 (get (formant) / 12.0);

        for (int i = 0; i < n; ++i)
        {
            if (tracker.push (0.5f * (left[i] + right[i])))
            {
                hz = tracker.getFrequency();
                if (hz > 0.0f)
                {
                    const float note = frequencyToNote (hz);
                    // Holds on to the note it chose until the voice is clearly nearer another, so it doesn't flutter between two.
                    const int nearest = nearestInScale (note, root, notes);
                    if (target == 0 || ! inScale (target, root, notes) || std::abs (note - (float) nearest) + 0.15f < std::abs (note - (float) target))
                    {
                        target = nearest;
                        settled = 0;
                    }
                    ++settled;
                    wanted = ((float) target - note) * strength;
                    shown[0].store (note, std::memory_order_relaxed);
                    shown[1].store (note + correction + fixed, std::memory_order_relaxed);
                }
                else
                {
                    wanted = 0.0f;
                    target = 0;
                    shown[0].store (0.0f, std::memory_order_relaxed);
                    shown[1].store (0.0f, std::memory_order_relaxed);
                }
            }
            // Human: once a note is held, let the vibrato through by correcting more slowly.
            correction += (settled > 40 ? relaxed : slow) * (wanted - correction);
            const float total = correction + fixed;
            if (std::abs (total - lastTotal) > 1.0e-4f)
            {
                lastTotal = total;
                ratio = std::exp2 (total / 12.0);
            }
            dry[0].write (left[i]);
            dry[1].write (right[i]);
            const float dl = dry[0].read (shifter.latency()), dr = dry[1].read (shifter.latency());
            shifter.process (left[i], right[i], ratio, throat, hz);
            left[i]  = mixLinear (dl, left[i], wet);
            right[i] = mixLinear (dr, right[i], wet);
        }
    }

private:
    const double rate;
    PitchTracker tracker;
    VoiceShifter shifter;
    std::array<Delay, 2> dry;
    float hz = 0.0f, wanted = 0.0f, correction = 0.0f, lastTotal = 0.0f;
    double ratio = 1.0;
    int target = 0, settled = 0;
};

//==============================================================================
/** Everything a lead vocal usually needs, in the order an engineer would patch it. */
class Channel : public DeviceProcessor
{
public:
    enum Knob { lowCut, gate, deEss, essHz, comp, release, body, presence, air, warmth, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        { "lowcut", "Low cut", 20.0f, 300.0f, 0.5f, 85.0f, "Hz" },  { "gate", "Gate", -80.0f, -20.0f, 1.0f, -80.0f, "dB" },
        { "deess", "De-ess", 0.0f, 1.0f, 1.0f, 0.4f, "%" },         { "esshz", "Ess", 3500.0f, 10000.0f, 0.6f, 6200.0f, "Hz" },
        { "comp", "Press", 0.0f, 1.0f, 1.0f, 0.45f, "%" },          { "release", "Release", 0.03f, 0.6f, 0.5f, 0.12f, "s" },
        { "body", "Body", -9.0f, 9.0f, 1.0f, 0.0f, "dB" },          { "presence", "Presence", -9.0f, 9.0f, 1.0f, 2.0f, "dB" },
        { "air", "Air", 0.0f, 12.0f, 1.0f, 2.5f, "dB" },            { "warmth", "Warmth", 0.0f, 1.0f, 1.0f, 0.2f, "%" } }};

    explicit Channel (double sampleRate) : rate (sampleRate)
    {
        for (auto& s : shown)
            s = 0.0f;
    }
    void reset() override
    {
        for (auto* f : { &cut[0], &cut[1], &split, &ess, &bodyBand, &presenceBand, &airBand })
            f->reset();
        press.reset();
        essPress.reset();
        gateLevel = gateGain = 0.0f;
        shaper.reset();
        blockOut = {};
        fresh = true;
    }

    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        cut[0].set (FilterType::highpass, get (lowCut), 0.541, 0.0, rate);
        cut[1].set (FilterType::highpass, get (lowCut), 1.307, 0.0, rate);
        ess.set (FilterType::bandpass, get (essHz), 0.9, 0.0, rate);
        bodyBand.set (FilterType::peaking, 220.0, 0.7, get (body), rate);
        presenceBand.set (FilterType::peaking, 3600.0, 0.8, get (presence), rate);
        airBand.set (FilterType::highshelf, 11000.0, 0.7, get (air), rate);

        const float gateAt = get (gate), essAmount = get (deEss);
        const float squeeze = get (comp), threshold = mixLinear (-4.0f, -34.0f, squeeze), ratio = mixLinear (1.5f, 5.0f, squeeze);
        const float makeup = gainOf (-0.45f * Compressor::curve (-6.0f, threshold, ratio, 12.0f));
        const float attack = smoothingFor (0.004, rate), fall = smoothingFor (get (release), rate);
        const float quick = smoothingFor (0.001, rate), essFall = smoothingFor (0.05, rate), gateFall = smoothingFor (0.12, rate), gateOpen = smoothingFor (0.002, rate);
        const float drive = 1.0f + 5.0f * get (warmth) * get (warmth), bias = 0.25f * get (warmth), dc = 1.0f - 6.2831853f * 8.0f / (float) rate;

        float mostPress = 0.0f, mostEss = 0.0f;
        for (int i = 0; i < n; ++i)
        {
            float x[2] { left[i], right[i] };
            for (int ch = 0; ch < 2; ++ch)
                x[ch] = cut[1].process (cut[0].process (x[ch], ch), ch);

            // Gate
            const float size = std::max (std::abs (x[0]), std::abs (x[1]));
            gateLevel = size > gateLevel ? size : gateLevel + gateFall * (size - gateLevel);
            const float open = gateAt <= -79.5f || decibels (gateLevel) > gateAt ? 1.0f : gainOf (std::max (-40.0f, (decibels (gateLevel) - gateAt) * 3.0f));
            gateGain += (open > gateGain ? gateOpen : gateFall) * (open - gateGain);

            // De-ess: turns down just the hissing band, and only when it sticks out of the voice
            const float hiss[2] { ess.process (x[0], 0), ess.process (x[1], 1) };
            const float hissSize = std::max (std::abs (hiss[0]), std::abs (hiss[1]));
            const float essGain = essPress.next (hissSize, mixLinear (-14.0f, -46.0f, essAmount), 1.0f + 7.0f * essAmount, 6.0f, quick, essFall);
            for (int ch = 0; ch < 2; ++ch)
                x[ch] = (x[ch] - hiss[ch] * (1.0f - essGain)) * gateGain;

            const float gain = press.next (std::max (std::abs (x[0]), std::abs (x[1])), threshold, ratio, 12.0f, attack, fall) * makeup;
            mostPress = std::min (mostPress, press.reduction);
            mostEss = std::min (mostEss, essPress.reduction);
            for (int ch = 0; ch < 2; ++ch)
            {
                float y = airBand.process (presenceBand.process (bodyBand.process (x[ch] * gain, ch), ch), ch);
                const float shaped = shaper.process (y * drive + bias, ch, 0) / std::pow (drive, 0.75f);
                // The bias adds the even harmonics a valve would. The blocker takes away the offset it leaves.
                if (fresh)
                    blockIn[0] = blockIn[1] = shaped;
                blockOut[(size_t) ch] = shaped - blockIn[(size_t) ch] + dc * blockOut[(size_t) ch];
                blockIn[(size_t) ch] = shaped;
                fresh = false;
                (ch == 0 ? left : right)[i] = mixLinear (y, blockOut[(size_t) ch], std::min (1.0f, v[warmth] * 4.0f));
            }
        }
        shown[0].store (mostPress, std::memory_order_relaxed);
        shown[1].store (mostEss, std::memory_order_relaxed);
        shown[2].store (decibels (gateGain), std::memory_order_relaxed);
    }

private:
    const double rate;
    std::array<Biquad, 2> cut;
    Biquad split, ess, bodyBand, presenceBand, airBand;
    Compressor press, essPress;
    float gateLevel = 0.0f, gateGain = 0.0f;
    Shaper<ClipCurve> shaper;
    std::array<float, 2> blockIn {}, blockOut {};
    bool fresh = true;
};

//==============================================================================
/** Up to four extra singers who know the key. */
class Harmony : public DeviceProcessor
{
public:
    enum Knob { key, scale, voice1, voice2, voice3, voice4, level, lead, spread, human, formant, kCount };
    static constexpr const char* kSteps = "Off|Octave down|6th down|5th down|4th down|3rd down|Unison|3rd up|4th up|5th up|6th up|Octave up";
    static constexpr std::array<ParamRange, kCount> kRanges {{
        choiceRange ("key", "Key", 12, 0, kKeyNames), choiceRange ("scale", "Scale", 2, 0, "Major|Minor"),
        choiceRange ("voice1", "Voice 1", 12, 7, kSteps), choiceRange ("voice2", "Voice 2", 12, 9, kSteps),
        choiceRange ("voice3", "Voice 3", 12, 0, kSteps), choiceRange ("voice4", "Voice 4", 12, 0, kSteps),
        { "level", "Voices", 0.0f, 1.0f, 1.0f, 0.6f, "%" },  { "lead", "Lead", 0.0f, 1.0f, 1.0f, 1.0f, "%" },
        { "spread", "Spread", 0.0f, 1.0f, 1.0f, 0.7f, "%" }, { "human", "Human", 0.0f, 1.0f, 1.0f, 0.4f, "%" },
        { "formant", "Throat", -7.0f, 7.0f, 1.0f, 0.0f, "st" } }};

    explicit Harmony (double sampleRate) : rate (sampleRate)
    {
        tracker.prepare (rate);
        for (auto& line : dry)
            line.prepare (0.05, rate);
        for (size_t i = 0; i < singers.size(); ++i)
        {
            singers[i].shifter.prepare (rate);
            singers[i].late.prepare (0.06, rate);
            singers[i].random.seed = 77u + (std::uint32_t) i * 1013u;
            singers[i].volume.prepare (0.03, rate);
        }
        for (auto& s : shown)
            s = 0.0f;
    }
    void reset() override
    {
        tracker.reset();
        for (auto& line : dry)
            line.clear();
        for (auto& s : singers)
        {
            s.shifter.reset();
            s.late.clear();
            s.move = s.drift = 0.0f;
        }
        sung = 0;
    }
    int latency() const noexcept override    { return singers[0].shifter.latency(); }

    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        const int root = kRanges[key].choice (v[key]), notes = kRanges[scale].choice (v[scale]);
        const float loose = get (human), wide = get (spread), leadLevel = get (lead);
        const double throat = std::exp2 (get (formant) / 12.0);
        const float glide = smoothingFor (0.012, rate);
        static constexpr std::array<int, 12> kDegrees { 0, -7, -5, -4, -3, -2, 0, 2, 3, 4, 5, 7 };
        static constexpr std::array<float, 4> kPans { -0.8f, 0.8f, -0.45f, 0.45f };
        static constexpr std::array<double, 4> kLate { 0.011, 0.017, 0.023, 0.007 };

        std::array<int, 4> choice {};
        int singing = 0;
        for (size_t s = 0; s < 4; ++s)
        {
            choice[s] = kRanges[(size_t) voice1 + s].choice (v[(size_t) voice1 + s]);
            singing += choice[s] > 0 ? 1 : 0;
        }
        const float each = get (level) * 1.1f / std::sqrt ((float) std::max (1, singing));
        for (size_t s = 0; s < 4; ++s)
            singers[s].volume.set (choice[s] > 0 ? each : 0.0f);

        for (int i = 0; i < n; ++i)
        {
            const float mono = 0.5f * (left[i] + right[i]);
            if (tracker.push (mono))
            {
                hz = tracker.getFrequency();
                if (hz > 0.0f)
                {
                    const float note = frequencyToNote (hz);
                    if (const int nearest = nearestInScale (note, root, notes);
                        sung == 0 || ! inScale (sung, root, notes) || std::abs (note - (float) nearest) + 0.2f < std::abs (note - (float) sung))
                        sung = nearest;
                    shown[0].store (note, std::memory_order_relaxed);
                    for (size_t s = 0; s < 4; ++s)
                    {
                        singers[s].drift += 0.06f * (singers[s].random.bipolar() - singers[s].drift);
                        singers[s].wanted = (float) (stepInScale (sung, kDegrees[(size_t) choice[s]], root, notes) - sung);
                    }
                }
                else
                    shown[0].store (0.0f, std::memory_order_relaxed);
            }
            dry[0].write (left[i]);
            dry[1].write (right[i]);
            float outL = dry[0].read (latency()) * leadLevel, outR = dry[1].read (latency()) * leadLevel;
            for (size_t s = 0; s < 4; ++s)
            {
                auto& singer = singers[s];
                const float volume = singer.volume.next();
                if (volume < 1.0e-5f && choice[s] == 0)
                    continue;
                singer.move += glide * (singer.wanted + singer.drift * loose * 0.6f - singer.move);
                if (std::abs (singer.move - singer.lastMove) > 1.0e-3f)
                {
                    singer.lastMove = singer.move;
                    singer.ratio = std::exp2 (singer.move / 12.0);
                }
                float a = mono, b = mono;
                singer.shifter.process (a, b, singer.ratio, throat * (1.0 + 0.03 * loose * ((double) s - 1.5)), hz);
                singer.late.write (a);
                const float voice = singer.late.read (kLate[s] * loose * rate) * volume, pan = kPans[s] * wide;
                outL += voice * std::sqrt (0.5f * (1.0f - pan)) * 1.414f;
                outR += voice * std::sqrt (0.5f * (1.0f + pan)) * 1.414f;
            }
            left[i] = outL;
            right[i] = outR;
        }
    }

private:
    struct Singer
    {
        VoiceShifter shifter;
        Delay late;
        Random random;
        Smooth volume;
        float wanted = 0.0f, move = 0.0f, lastMove = 0.0f, drift = 0.0f;
        double ratio = 1.0;
    };
    const double rate;
    PitchTracker tracker;
    std::array<Delay, 2> dry;
    std::array<Singer, 4> singers;
    float hz = 0.0f;
    int sung = 0;
};

//==============================================================================
/** The same line sung again: extra takes that wander a little in time and pitch, one side each. */
class Double : public DeviceProcessor
{
public:
    enum Knob { voices, detune, time, wander, spread, tone, mix, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        choiceRange ("voices", "Takes", 4, 1, "1|2|4|6"),    { "detune", "Detune", 0.0f, 1.0f, 1.0f, 0.4f, "%" },
        { "time", "Late", 0.004f, 0.06f, 0.6f, 0.018f, "s" }, { "wander", "Wander", 0.0f, 1.0f, 1.0f, 0.45f, "%" },
        { "spread", "Spread", 0.0f, 1.0f, 1.0f, 0.9f, "%" }, { "tone", "Tone", 1500.0f, 16000.0f, 0.5f, 8000.0f, "Hz" },
        { "mix", "Mix", 0.0f, 1.0f, 1.0f, 0.45f, "%" } }};

    explicit Double (double sampleRate) : rate (sampleRate)
    {
        line.prepare (0.16, rate);
        for (size_t i = 0; i < takes.size(); ++i)
        {
            takes[i].random.seed = 4001u + (std::uint32_t) i * 733u;
            takes[i].volume.prepare (0.03, rate);
            takes[i].phase = (double) i * 0.37;
        }
    }
    void reset() override
    {
        line.clear();
        for (auto& t : takes)
        {
            t.dark.state = 0.0f;
            t.drift = t.goal = 0.0f;
        }
        lows = {};
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        static constexpr std::array<int, 4> kCounts { 1, 2, 4, 6 };
        const int count = kCounts[(size_t) kRanges[voices].choice (v[voices])];
        const float amount = get (mix), depth = get (detune), wide = get (spread), roam = get (wander);
        const double late = get (time) * rate;
        for (size_t i = 0; i < takes.size(); ++i)
        {
            takes[i].volume.set ((int) i < count ? amount * 1.25f / std::sqrt ((float) count) : 0.0f);
            takes[i].dark.setCutoff (get (tone), rate);
        }
        const float ease = smoothingFor (0.25, rate);
        const float cutLow = smoothingFor (1.0 / (2.0 * kPi * 140.0), rate);
        for (int i = 0; i < n; ++i)
        {
            const float x = 0.5f * (left[i] + right[i]);
            lows[0] += cutLow * (x - lows[0]);
            line.write (x - lows[0]);   // the low end stays with the lead, in the middle
            for (size_t t = 0; t < takes.size(); ++t)
            {
                auto& take = takes[t];
                const float volume = take.volume.next();
                take.phase += (0.31 + 0.083 * (double) t) / rate;
                if (take.phase >= 1.0)
                {
                    take.phase -= 1.0;
                    take.goal = take.random.bipolar();
                }
                take.drift += ease * (take.goal - take.drift);
                if (volume < 1.0e-5f)
                    continue;
                // Moving the delay bends the pitch, which is all a slightly out-of-tune take needs.
                const double bend = std::sin (take.phase * 2.0 * kPi) * depth * 0.0011 * rate;
                const double delay = late * (1.0 + 0.23 * (double) t) + bend + take.drift * roam * 0.006 * rate;
                const float voice = take.dark.process (line.read (std::max (1.0, delay))) * volume;
                const float pan = (t % 2 == 0 ? -1.0f : 1.0f) * wide * (1.0f - 0.22f * (float) (t / 2));
                left[i]  += voice * std::sqrt (0.5f * (1.0f - pan)) * 1.414f;
                right[i] += voice * std::sqrt (0.5f * (1.0f + pan)) * 1.414f;
            }
        }
    }

private:
    struct Take { Random random; Smooth volume; OnePole dark; double phase = 0.0; float drift = 0.0f, goal = 0.0f; };
    const double rate;
    Delay line;
    std::array<Take, 6> takes;
    std::array<float, 2> lows {};
};

//==============================================================================
/** Echoes and a room in one, that step back while the voice is singing and bloom when it stops. */
class Space : public DeviceProcessor
{
public:
    enum Knob { time, feedback, echoes, tone, size, decay, room, preDelay, duck, drift, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        choiceRange ("time", "Echo", 8, 4, "1/16|1/8 T|1/8|1/8 D|1/4|1/4 D|1/2|1 bar"),
        { "feedback", "Repeats", 0.0f, 0.92f, 1.0f, 0.38f, "%" }, { "echoes", "Echoes", 0.0f, 1.0f, 1.0f, 0.28f, "%" },
        { "tone", "Tone", 800.0f, 14000.0f, 0.5f, 4500.0f, "Hz" }, { "size", "Size", 0.0f, 1.0f, 1.0f, 0.6f, "%" },
        { "decay", "Decay", 0.3f, 12.0f, 0.45f, 2.4f, "s" },       { "room", "Room", 0.0f, 1.0f, 1.0f, 0.3f, "%" },
        { "predelay", "Pre-delay", 0.0f, 0.15f, 0.7f, 0.03f, "s" }, { "duck", "Duck", 0.0f, 1.0f, 1.0f, 0.35f, "%" },
        { "drift", "Drift", 0.0f, 1.0f, 1.0f, 0.2f, "%" } }};

    explicit Space (double sampleRate) : rate (sampleRate)
    {
        for (auto& line : lines)
            line.prepare (4.2, rate);
        for (auto& line : before)
            line.prepare (0.2, rate);
        distance.prepare (0.08, rate);
        reverb.prepare (rate);
        for (auto& s : shown)
            s = 0.0f;
    }
    void reset() override
    {
        for (auto& line : lines) line.clear();
        for (auto& line : before) line.clear();
        for (auto& f : dark) f.state = 0.0f;
        for (auto& f : thin) f.state = 0.0f;
        reverb.reset();
        level = 0.0f;
        returned = {};
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext& context) noexcept override
    {
        const auto get = [v] (Knob k) { return kRanges[k].get (v[k]); };
        static constexpr std::array<double, 8> kBeats { 0.25, 1.0 / 3.0, 0.5, 0.75, 1.0, 1.5, 2.0, 4.0 };
        distance.set ((float) (std::min (4.0, kBeats[(size_t) kRanges[time].choice (v[time])] * 60.0 / std::max (40.0, context.bpm)) * rate));
        const float again = get (feedback), echoLevel = get (echoes) * 1.3f, roomLevel = get (room) * 1.6f, ducking = get (duck) * 18.0f, sway = get (drift);
        const double pre = get (preDelay) * rate;
        reverb.set (mixLinear (0.7f, 1.7f, get (size)), get (decay), get (tone) * 1.4f);
        for (size_t ch = 0; ch < 2; ++ch)
        {
            dark[ch].setCutoff (get (tone), rate);
            thin[ch].setCutoff (180.0, rate);
        }
        const float quick = smoothingFor (0.01, rate), slow = smoothingFor (0.3, rate);
        float echoPeak = 0.0f, roomPeak = 0.0f;

        for (int i = 0; i < n; ++i)
        {
            const float size_ = std::max (std::abs (left[i]), std::abs (right[i]));
            level += (size_ > level ? quick : slow) * (size_ - level);
            const float under = gainOf (-ducking * std::clamp ((decibels (level) + 42.0f) / 24.0f, 0.0f, 1.0f));

            phase += 0.55 / rate;
            phase -= std::floor (phase);
            const double sweep = std::sin (phase * 2.0 * kPi) * sway * 0.0016 * rate, at = distance.next();
            const float echoL = lines[0].read (std::max (1.0, at + sweep)), echoR = lines[1].read (std::max (1.0, at - sweep));
            // Repeats cross from side to side, losing top and bottom each time round.
            for (size_t ch = 0; ch < 2; ++ch)
            {
                const float in = ch == 0 ? echoR : echoL;
                const float low = thin[ch].process (in);
                returned[ch] = std::tanh (dark[ch].process (in - low)) * again;
            }
            lines[0].write (left[i] + returned[0]);
            lines[1].write (right[i] * (1.0f - 0.6f * sway) + returned[1]);

            before[0].write (left[i] + echoL * echoLevel * 0.35f);
            before[1].write (right[i] + echoR * echoLevel * 0.35f);
            float roomL = before[0].read (pre), roomR = before[1].read (pre);
            reverb.process (roomL, roomR);

            echoPeak = std::max (echoPeak, std::abs (echoL) * echoLevel * under);
            roomPeak = std::max (roomPeak, std::abs (roomL) * roomLevel * under);
            left[i]  += (echoL * echoLevel + roomL * roomLevel) * under;
            right[i] += (echoR * echoLevel + roomR * roomLevel) * under;
        }
        shown[0].store (echoPeak, std::memory_order_relaxed);
        shown[1].store (roomPeak, std::memory_order_relaxed);
        shown[2].store (level, std::memory_order_relaxed);
    }

private:
    const double rate;
    std::array<Delay, 2> lines, before;
    std::array<OnePole, 2> dark, thin;
    std::array<float, 2> returned {};
    Smooth distance;
    Reverb reverb;
    double phase = 0.0;
    float level = 0.0f;
};

template <typename Machine>
void add (std::vector<DeviceInfo>& list, int number, const char* id, const char* name, const char* category, const char* blurb, const char* display)
{
    DeviceInfo info;
    info.id = juce::String ("echo.") + id;
    info.name = name;
    info.module = "echo";
    info.section = "Echo";
    info.category = category;
    info.blurb = blurb;
    info.number = number;
    info.display = display;
    addParams (info, Machine::kRanges);
    info.create = [] (double rate) { return std::make_unique<Machine> (rate); };
    list.push_back (std::move (info));
}

} // namespace

void addEchoMachines (std::vector<DeviceInfo>& list)
{
    add<Tune>    (list, 1, "tune",    "Echo Tune",    "Pitch correction", "Pulls singing onto the notes of your key, gently or as a hard snap. Throat changes the character.", "pitch");
    add<Channel> (list, 2, "channel", "Echo Channel", "Vocal strip",      "Low cut, gate, de-esser, compressor, tone and warmth in one, set up for a lead vocal.", "reduction");
    add<Harmony> (list, 3, "harmony", "Echo Harmony", "Harmonies",        "Up to four backing singers who follow your lead and stay in key.", "voices");
    add<Double>  (list, 4, "double",  "Echo Double",  "Doubler",          "Extra takes of the same line, slightly late and slightly off, spread to the sides.", "");
    add<Space>   (list, 5, "space",   "Echo Space",   "Delay and reverb", "Echoes in time with the song and a room behind them, ducking out of the way of the voice.", "space");
}

} // namespace root
