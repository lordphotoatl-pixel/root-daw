#include "StompMachines.h"
#include "Ranges.h"
#include "Tubes.h"
#include <bitset>

namespace root
{

using namespace dsp;

namespace
{

float gainOf (float db)    { return std::pow (10.0f, db * 0.05f); }

/** Turns 0-to-1 knob positions into real units. */
template <size_t Count>
struct Reader
{
    const std::array<ParamRange, Count>& ranges;
    const float* values;
    float operator() (int knob) const    { return ranges[(size_t) knob].get (values[knob]); }
    int choice (int knob) const          { return ranges[(size_t) knob].choice (values[knob]); }
};
template <size_t Count>
Reader (const std::array<ParamRange, Count>&, const float*) -> Reader<Count>;

/** Picks a voice for a new note: the same pitch again, a free one, one that's been let go, or the oldest. */
template <typename Voice, size_t Count>
Voice& chooseVoice (std::array<Voice, Count>& voices, int pitch)
{
    Voice* chosen = nullptr;
    for (auto& v : voices)
        if (v.active && v.pitch == pitch)
            return v;
    for (auto& v : voices)
        if (! v.active)
            return v;
    for (auto& v : voices)
        if (! v.held && (chosen == nullptr || v.age < chosen->age))
            chosen = &v;
    if (chosen == nullptr)
        chosen = &*std::min_element (voices.begin(), voices.end(), [] (const Voice& a, const Voice& b) { return a.age < b.age; });
    return *chosen;
}

//==============================================================================
/** One string: a loop as long as one cycle, with a little of the top lost on every trip round it. */
class String
{
public:
    bool active = false, held = false;
    int pitch = -1;
    std::uint32_t age = 0;

    void prepare (double newRate)
    {
        rate = newRate;
        loop.prepare (0.06, rate);
        pick.prepare (0.06, rate);
        random.seed = 0x1234567;
    }
    void silence()
    {
        active = held = false;
        loop.clear();
        pick.clear();
        lossState = previous = level = 0.0f;
        noiseLeft = 0;
    }

    struct Touch
    {
        float place = 0.2f;        // where along the string it's plucked
        float hardness = 0.5f;     // finger to pick
        float brightness = 0.5f;
        float sustain = 3.0f;      // seconds for a low note to fade by 60 dB
        float mute = 0.0f;         // the side of the hand on the bridge
    };

    void pluck (int newPitch, float velocity, const Touch& t, float cents)
    {
        pitch = newPitch;
        touch = t;
        hz = 440.0 * std::exp2 ((newPitch - 69 + cents * 0.01) / 12.0);
        active = held = true;
        const double period = rate / hz;
        noiseLength = noiseLeft = std::max (4, (int) std::min (period, rate * 0.02));
        const float edge = std::clamp (0.12f + 0.88f * touch.hardness * (0.35f + 0.65f * velocity) + 0.1f * (touch.brightness - 0.5f), 0.05f, 1.0f);
        softness.setCutoff (500.0 * std::pow (24.0, edge), rate);
        softness.state = 0.0f;
        strength = velocity * (0.35f + 0.65f * velocity) * 0.9f;
        bend = velocity * velocity * 0.0035f;   // a hard pluck starts a touch sharp
        level = std::max (level, 0.02f);
        quiet = 0;
        setLoss (true);
    }

    void release (float ring)    // ring: seconds until it has died away
    {
        held = false;
        ringing = ring;
        setLoss (false);
    }
    void update (const Touch& t)    { touch = t; setLoss (held); }

    float next()
    {
        const double period = rate / (hz * (1.0 + bend));
        bend *= settle;
        // The loss filter holds the sound back a little too, so the line is that much shorter.
        float x = loop.read (period - delayOfLoss - 1.0);
        lossState = x * (1.0f - loss) + lossState * loss;
        x = lossState * keep;

        float excite = 0.0f;
        if (noiseLeft > 0)
        {
            const float t = 1.0f - (float) noiseLeft-- / (float) noiseLength;
            // A pluck pulls the string aside and lets go: a ramp, with some grit from the finger or the pick.
            excite = strength * ((1.0f - 2.0f * t) * 0.75f + random.bipolar() * (0.18f + 0.35f * touch.hardness));
        }
        excite = softness.process (excite);
        pick.write (excite);
        excite -= pick.read (std::max (1.0, period * touch.place)) * 0.9f;   // plucking at a point leaves out the notes that are still there
        x += excite;
        loop.write (x);

        level += 0.0008f * (std::abs (x) - level);
        if (level < 2.0e-6f && noiseLeft == 0 && ++quiet > 2000)
            silence();
        return x;
    }

    /** The string as a pickup hears it, a part of the way along. */
    float at (double place) const    { return loop.read (std::max (1.0, rate / hz * place)); }
    float getLevel() const           { return level; }

private:
    void setLoss (bool down)
    {
        const float damp = down ? touch.mute : 1.0f;
        const double seconds = down ? touch.sustain * std::pow (110.0 / hz, 0.45) * std::pow (0.04, (double) touch.mute) : std::max (0.03, (double) ringing);
        loss = std::clamp (0.62f - 0.5f * touch.brightness + 0.3f * (down ? damp : 0.35f) - (float) (hz / 6000.0), 0.02f, 0.9f);
        // Phase delay and gain of a one-pole lowpass at the note itself, so tuning and sustain come out right.
        const double w = 2.0 * kPi * hz / rate;
        delayOfLoss = std::atan2 (loss * std::sin (w), 1.0 - loss * std::cos (w)) / w;
        const double through = (1.0 - loss) / std::sqrt (1.0 - 2.0 * loss * std::cos (w) + loss * loss);
        keep = (float) std::min (0.99999 / through, std::pow (10.0, -3.0 / (hz * seconds)) / through);
        keep = std::min (keep, 1.0f);   // 1 at zero frequency at most, or it would grow
        settle = (float) std::exp (-1.0 / (0.06 * rate));
    }

    double rate = 48000.0, hz = 110.0, delayOfLoss = 0.0;
    Touch touch;
    Delay loop, pick;
    OnePole softness;
    Random random;
    float lossState = 0.0f, previous = 0.0f, loss = 0.5f, keep = 0.99f, strength = 0.0f, bend = 0.0f, settle = 0.999f, level = 0.0f, ringing = 0.1f;
    int noiseLeft = 0, noiseLength = 1, quiet = 0;
};

/** Notes that arrive together are strummed: played one after the other, from the lowest up. */
class Strummer
{
public:
    struct Pending { int pitch = 0; float velocity = 0.0f; int wait = 0; };
    void reset()    { count = 0; arrived = 0; }
    void add (int pitch, float velocity)
    {
        if (count < (int) list.size())
        {
            list[(size_t) count++] = { pitch, velocity, -1 };
            ++arrived;
        }
    }
    /** True if the note was still waiting to be played. */
    bool cancel (int pitch)
    {
        for (int i = 0; i < count; ++i)
            if (list[(size_t) i].pitch == pitch)
                return true;   // a very short note still gets its pluck
        return false;
    }
    template <typename Play>
    void step (int numSamples, int gap, Play&& play)
    {
        if (arrived > 0)
        {
            const auto first = list.begin() + (count - arrived);
            std::sort (first, list.begin() + count, [] (const Pending& a, const Pending& b) { return a.pitch < b.pitch; });
            int k = 0;
            for (auto i = first; i != list.begin() + count; ++i)
                i->wait = gap * k++;
            arrived = 0;
        }
        int kept = 0;
        for (int i = 0; i < count; ++i)
        {
            auto note = list[(size_t) i];
            if ((note.wait -= numSamples) < 0)
                play (note);
            else
                list[(size_t) kept++] = note;
        }
        count = kept;
    }

private:
    std::array<Pending, 32> list {};
    int count = 0, arrived = 0;
};

/** The resonances of a hollow wooden body. */
struct Body
{
    std::array<Biquad, 5> filters;
    void set (double size, float amount, double rate)
    {
        filters[0].set (FilterType::peaking, 102.0 / size, 3.2, 8.0 * amount, rate);
        filters[1].set (FilterType::peaking, 205.0 / size, 3.0, 6.5 * amount, rate);
        filters[2].set (FilterType::peaking, 395.0 / size, 2.4, 3.5 * amount, rate);
        filters[3].set (FilterType::peaking, 1250.0 / size, 1.1, -3.0 * amount, rate);
        filters[4].set (FilterType::highshelf, 5200.0, 0.7, -5.0 * amount, rate);
    }
    void reset()    { for (auto& f : filters) f.reset(); }
    float process (float x, int channel)
    {
        for (auto& f : filters)
            x = f.process (x, channel);
        return x;
    }
};

/** What all the plucked instruments share: strings, strumming and letting go. */
template <size_t Count>
class Plucked : public DeviceProcessor
{
public:
    explicit Plucked (double r) : rate (r)    { for (auto& s : strings) s.prepare (rate); }

    void reset() override
    {
        for (auto& s : strings)
            s.silence();
        strummer.reset();
        lifted.reset();
    }
    void note (int pitch, float velocity) noexcept override
    {
        if (pitch < 0)
        {
            strummer.reset();
            for (auto& s : strings)
                if (s.active)
                    s.release (0.12f);
            return;
        }
        if (velocity > 0.0f)
        {
            lifted[(size_t) pitch] = false;
            strummer.add (pitch, velocity);
        }
        else if (strummer.cancel (pitch))
            lifted[(size_t) pitch] = true;
        else
            letGo (pitch);
    }

protected:
    void play (int numSamples, float strumSeconds, float ring, const String::Touch& touch, float loose)
    {
        ringTime = ring;
        for (auto& s : strings)
            if (s.active && s.held)
                s.update (touch);
        strummer.step (numSamples, (int) (strumSeconds * rate), [&] (const Strummer::Pending& p)
        {
            auto& s = chooseVoice (strings, p.pitch);
            s.age = ++clock;
            s.pluck (p.pitch, p.velocity, touch, random.bipolar() * loose);
            if (lifted[(size_t) p.pitch])
            {
                lifted[(size_t) p.pitch] = false;
                s.release (ring);
            }
        });
    }
    void letGo (int pitch)
    {
        for (auto& s : strings)
            if (s.active && s.held && s.pitch == pitch)
                s.release (ringTime);
    }

    const double rate;
    std::array<String, Count> strings;
    Random random;

private:
    Strummer strummer;
    std::bitset<128> lifted;   // let go of before the strum got to them
    std::uint32_t clock = 0;
    float ringTime = 0.1f;
};

//==============================================================================
class Acoustic : public Plucked<8>
{
public:
    enum Knob { type, place, touch, bright, sustain, ring, strum, body, width };
    static constexpr std::array<ParamRange, 9> kRanges {{ choiceRange ("type", "Strings", 3, 0, "Steel|Nylon|Twelve"), { "place", "Pick at", 0.04f, 0.45f, 0.7f, 0.17f, "" }, { "touch", "Pick", 0.0f, 1.0f, 1.0f, 0.55f, "%" },
                                                         { "bright", "Bright", 0.0f, 1.0f, 1.0f, 0.6f, "%" }, { "sustain", "Sustain", 1.0f, 9.0f, 0.6f, 4.5f, "s" }, { "ring", "Let ring", 0.05f, 4.0f, 0.4f, 0.25f, "s" },
                                                         { "strum", "Strum", 0.0f, 0.05f, 0.6f, 0.014f, "s" }, { "body", "Body", 0.0f, 1.0f, 1.0f, 0.65f, "%" }, { "width", "Width", 0.0f, 1.0f, 1.0f, 0.4f, "%" } }};
    explicit Acoustic (double r) : Plucked (r)
    {
        for (auto& s : pairs) s.prepare (r);
        for (auto& l : late) l.prepare (0.03, r);
    }
    void reset() override    { Plucked::reset(); for (auto& s : pairs) s.silence(); wood.reset(); for (auto& l : late) l.clear(); for (auto& c : thin) c.state = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const int kind = get.choice (type);
        String::Touch t;
        t.place = get (place);
        t.hardness = get (touch) * (kind == 1 ? 0.45f : 1.0f);
        t.brightness = get (bright) * (kind == 1 ? 0.55f : 1.0f);
        t.sustain = get (sustain) * (kind == 1 ? 0.6f : 1.0f);
        play (n, get (strum), get (ring), t, 1.5f);
        wood.set (kind == 1 ? 1.08 : 1.0, get (body), rate);
        for (auto& c : thin) c.set (55.0, rate);

        // The second string of each pair, a little out of tune, an octave up for the low ones
        for (size_t s = 0; s < strings.size(); ++s)
        {
            auto& twin = pairs[s];
            auto& main = strings[s];
            if (kind == 2 && main.active && main.held && (main.age != twin.age || ! twin.active))
            {
                twin.age = main.age;
                twin.pluck (main.pitch < 55 ? main.pitch + 12 : main.pitch, 0.6f, t, 4.0f + random.bipolar() * 2.0f);
            }
            else if (twin.active && twin.held && (! main.held || kind != 2))
                twin.release (get (ring));
        }
        const float wide = get (width);
        for (int i = 0; i < n; ++i)
        {
            float l = 0.0f, r = 0.0f;
            for (size_t s = 0; s < strings.size(); ++s)
            {
                if (! strings[s].active && ! pairs[s].active)
                    continue;
                const float pan = (strings[s].pitch - 57) * 0.018f * wide, x = (strings[s].active ? strings[s].next() : 0.0f), y = pairs[s].active ? pairs[s].next() * 0.7f : 0.0f;
                l += x * (1.0f - pan) + y * (1.0f + pan);
                r += x * (1.0f + pan) + y * (1.0f - pan);
            }
            l = thin[0].process (l);
            r = thin[1].process (r);
            l = wood.process (l, 0);
            r = wood.process (r, 1);
            // Two microphones a hand's width apart
            late[0].write (l);
            late[1].write (r);
            left[i]  = kLevel * (l + wide * 0.35f * late[1].read (0.0071 * rate));
            right[i] = kLevel * (r + wide * 0.35f * late[0].read (0.0093 * rate));
        }
    }

private:
    static constexpr float kLevel = 0.36f;
    std::array<String, 8> pairs;
    Body wood;
    std::array<Delay, 2> late;
    std::array<Coupling, 2> thin;
};

class Electric : public Plucked<8>
{
public:
    enum Knob { pickup, place, touch, mute, tone, sustain, ring, strum };
    static constexpr std::array<ParamRange, 8> kRanges {{ choiceRange ("pickup", "Pickup", 4, 0, "Neck|Middle|Bridge|Humbucker"), { "place", "Pick at", 0.03f, 0.4f, 0.7f, 0.13f, "" }, { "touch", "Pick", 0.0f, 1.0f, 1.0f, 0.65f, "%" },
                                                         { "mute", "Palm mute", 0.0f, 1.0f, 1.0f, 0.0f, "%" }, { "tone", "Tone", 0.0f, 1.0f, 1.0f, 0.75f, "%" }, { "sustain", "Sustain", 1.0f, 16.0f, 0.6f, 8.0f, "s" },
                                                         { "ring", "Let ring", 0.04f, 4.0f, 0.4f, 0.12f, "s" }, { "strum", "Strum", 0.0f, 0.05f, 0.6f, 0.009f, "s" } }};
    explicit Electric (double r) : Plucked (r) {}
    void reset() override    { Plucked::reset(); coil.reset(); cable.reset(); thin.state = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        String::Touch t;
        t.place = get (place);
        t.hardness = get (touch);
        t.brightness = 0.82f;
        t.sustain = get (sustain);
        t.mute = get (mute);
        play (n, get (strum), get (ring), t, 1.0f);
        const int which = get.choice (pickup);
        static constexpr std::array<double, 4> kPlaces { 0.24, 0.15, 0.065, 0.075 };
        coil.set (FilterType::lowpass, (which == 3 ? 2400.0 : 3600.0) * std::pow (0.22, 1.0 - get (tone)), 0.7 + 1.5 * get (tone), 0.0, rate);
        cable.set (FilterType::lowpass, 8000.0, 0.6, 0.0, rate);
        thin.set (45.0, rate);
        const double at = kPlaces[(size_t) which];
        const float loud = which == 0 ? 0.8f : which == 1 ? 1.0f : which == 2 ? 1.35f : 1.5f;
        for (int i = 0; i < n; ++i)
        {
            float x = 0.0f;
            for (auto& s : strings)
                if (s.active)
                {
                    const float now = s.next();
                    x += now - s.at (at);
                    if (which == 3)
                        x += 0.8f * (now - s.at (at + 0.045));
                }
            x = cable.process (coil.process (thin.process (x), 0), 0);
            left[i] = right[i] = kLevel * loud * softClip (x * 0.7f);
        }
    }

private:
    static constexpr float kLevel = 0.5f;
    Biquad coil, cable;
    Coupling thin;
};

class Bass : public Plucked<5>
{
public:
    enum Knob { style, place, tone, sustain, mute, grit, ring, thump };
    static constexpr std::array<ParamRange, 8> kRanges {{ choiceRange ("style", "Style", 3, 0, "Fingers|Pick|Slap"), { "place", "Pluck at", 0.05f, 0.4f, 0.7f, 0.2f, "" }, { "tone", "Tone", 0.0f, 1.0f, 1.0f, 0.55f, "%" },
                                                         { "sustain", "Sustain", 1.0f, 14.0f, 0.6f, 6.0f, "s" }, { "mute", "Mute", 0.0f, 1.0f, 1.0f, 0.0f, "%" }, { "grit", "Grit", 0.0f, 1.0f, 1.0f, 0.15f, "%" },
                                                         { "ring", "Let ring", 0.03f, 1.0f, 0.5f, 0.09f, "s" }, { "thump", "Thump", 0.0f, 1.0f, 1.0f, 0.5f, "%" } }};
    explicit Bass (double r) : Plucked (r)    { over.prepare(); }
    void reset() override    { Plucked::reset(); coil.reset(); low.reset(); high.reset(); over.reset(); thin.state = after.state = 0.0f; }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const int how = get.choice (style);
        String::Touch t;
        t.place = how == 2 ? 0.07f : get (place);
        t.hardness = how == 0 ? 0.3f : how == 1 ? 0.75f : 1.0f;
        t.brightness = 0.45f + 0.4f * get (tone);
        t.sustain = get (sustain);
        t.mute = get (mute);
        play (n, 0.0f, get (ring), t, 0.7f);
        coil.set (FilterType::lowpass, 500.0 * std::pow (11.0, get (tone)), 0.8, 0.0, rate);
        low.set (FilterType::lowshelf, 95.0, 0.7, 9.0 * get (thump), rate);
        high.set (FilterType::highshelf, 2200.0, 0.7, how == 2 ? 8.0 : 0.0, rate);
        thin.set (28.0, rate);
        after.set (20.0, rate);
        const float drive = 0.7f + 5.0f * get (grit), level = kLevel / std::pow (drive, 0.55f) * (how == 0 ? 1.0f : 0.85f);
        for (int i = 0; i < n; ++i)
        {
            float x = 0.0f;
            for (auto& s : strings)
                if (s.active)
                    x += s.next() - 0.85f * s.at (0.11);
            x = high.process (low.process (coil.process (thin.process (x), 0), 0), 0);
            left[i] = right[i] = level * after.process (over.process (x * drive, [] (float y) { return tube (y); }));
        }
    }

private:
    static constexpr float kLevel = 0.5f;
    Biquad coil, low, high;
    Coupling thin, after;
    Oversampler over;
};

//==============================================================================
/** A small hammer on a metal rod, next to a pickup: sine waves bending each other. */
class ElectricPiano : public DeviceProcessor
{
public:
    enum Knob { bell, bark, decay, release, tremolo, speed, chorus, tone };
    static constexpr std::array<ParamRange, 8> kRanges {{ { "bell", "Bell", 0.0f, 1.0f, 1.0f, 0.4f, "%" }, { "bark", "Bark", 0.0f, 1.0f, 1.0f, 0.4f, "%" }, { "decay", "Decay", 1.0f, 14.0f, 0.6f, 6.0f, "s" }, { "release", "Release", 0.03f, 2.0f, 0.4f, 0.16f, "s" },
                                                         { "tremolo", "Tremolo", 0.0f, 1.0f, 1.0f, 0.3f, "%" }, { "speed", "Speed", 0.5f, 9.0f, 0.6f, 4.2f, "Hz" }, { "chorus", "Chorus", 0.0f, 1.0f, 1.0f, 0.2f, "%" }, { "tone", "Tone", 900.0f, 12000.0f, 0.4f, 6000.0f, "Hz" } }};
    explicit ElectricPiano (double r) : rate (r)    { for (auto& l : lines) l.prepare (0.03, rate); for (auto& c : thin) c.set (22.0, rate); }
    void reset() override    { voices = {}; for (auto& l : lines) l.clear(); for (auto& c : thin) c.state = 0.0f; low.reset(); }
    void note (int pitch, float velocity) noexcept override
    {
        if (velocity > 0.0f && pitch >= 0)
        {
            auto& s = chooseVoice (voices, pitch);
            const float carry = s.active ? s.amp : 0.0f;
            s = {};
            s.active = s.held = true;
            s.pitch = pitch;
            s.age = ++clock;
            s.velocity = velocity;
            s.hz = 440.0 * std::exp2 ((pitch - 69) / 12.0);
            s.from = carry;
            s.amp = velocity * (0.3f + 0.7f * velocity);
            s.tine = 1.0f;
            s.attack = 0.0f;
        }
        else
            for (auto& s : voices)
                if (pitch < 0 || s.pitch == pitch)
                    s.held = false;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const float chime = get (bell), growl = get (bark), swing = get (tremolo), wide = get (chorus), fade = get (decay), let = get (release);
        low.set (FilterType::lowpass, get (tone), 0.6, 0.0, rate);
        std::array<float, kMaxBlock> mix {};
        for (auto& s : voices)
        {
            if (! s.active)
                continue;
            const double w = s.hz / rate;
            const float drop = (float) std::pow (10.0, -3.0 / (rate * (s.held ? fade * std::pow (220.0 / s.hz, 0.35) : let)));
            const float ping = smoothingFor (0.09 + 0.25 * chime, rate), index = (0.35f + 2.2f * growl) * s.velocity * std::min (1.0f, (float) (700.0 / s.hz) + 0.25f), rise = 1.0f / (float) (0.0015 * rate);
            const float bellLevel = chime * 0.5f * s.velocity * (s.hz * 14.0 < rate * 0.42 ? 1.0f : 0.0f);
            for (int i = 0; i < n; ++i)
            {
                s.a += w;       s.a -= std::floor (s.a);
                s.b += w * 14.0; s.b -= std::floor (s.b);
                s.tine -= ping * s.tine;
                s.attack = std::min (1.0f, s.attack + rise);
                const double phase = s.a * 2.0 * kPi;
                const float body = (float) std::sin (phase + index * (0.35f + 0.65f * s.tine) * s.amp * 1.6f * std::sin (phase));
                // The pickup sits to one side of the rod, so wide swings come out lopsided.
                const float seen = body + growl * 0.35f * s.amp * (body * body - 0.5f);
                mix[(size_t) i] += s.attack * s.amp * (seen + bellLevel * s.tine * (float) std::sin (s.b * 2.0 * kPi));
                s.amp *= drop;
            }
            if (s.amp < 1.0e-5f)
                s.active = false;
        }
        for (int i = 0; i < n; ++i)
        {
            turn += get (speed) / rate;
            turn -= std::floor (turn);
            sway += 0.7 / rate;
            sway -= std::floor (sway);
            const float x = thin[0].process (low.process (mix[(size_t) i], 0)), pan = 0.6f * swing * (float) std::sin (turn * 2.0 * kPi);
            for (auto& l : lines)
                l.write (x);
            const float wave = (float) std::sin (sway * 2.0 * kPi);
            const float l = x + wide * 0.8f * lines[0].read (rate * (0.009 + 0.003 * wave)), r = x + wide * 0.8f * lines[1].read (rate * (0.011 - 0.003 * wave));
            left[i]  = kLevel * l * (1.0f - pan);
            right[i] = kLevel * r * (1.0f + pan);
        }
    }

private:
    static constexpr float kLevel = 0.28f;
    struct Voice { bool active = false, held = false; int pitch = -1; std::uint32_t age = 0; float velocity = 0.0f, amp = 0.0f, tine = 0.0f, attack = 0.0f, from = 0.0f; double hz = 440.0, a = 0.0, b = 0.0; };
    const double rate;
    std::array<Voice, 24> voices {};
    std::array<Delay, 2> lines;
    std::array<Coupling, 1> thin;
    Biquad low;
    double turn = 0.0, sway = 0.0;
    std::uint32_t clock = 0;
};

//==============================================================================
/** Ninety-one wheels that never stop turning. Keys and drawbars only decide which of them are heard. */
class Organ : public DeviceProcessor
{
public:
    enum Knob { bar1, bar2, bar3, bar4, bar5, bar6, bar7, bar8, bar9, percussion, click, drive, rotary, room };
    static constexpr const char* kStops = "0|1|2|3|4|5|6|7|8";
    static constexpr std::array<ParamRange, 14> kRanges {{ choiceRange ("d16", "16'", 9, 8, kStops), choiceRange ("d513", "5 1/3'", 9, 8, kStops), choiceRange ("d8", "8'", 9, 8, kStops), choiceRange ("d4", "4'", 9, 4, kStops),
                                                          choiceRange ("d223", "2 2/3'", 9, 0, kStops), choiceRange ("d2", "2'", 9, 0, kStops), choiceRange ("d135", "1 3/5'", 9, 0, kStops), choiceRange ("d113", "1 1/3'", 9, 0, kStops), choiceRange ("d1", "1'", 9, 2, kStops),
                                                          choiceRange ("perc", "Percussion", 3, 0, "Off|2nd|3rd"), { "click", "Click", 0.0f, 1.0f, 1.0f, 0.3f, "%" }, { "drive", "Drive", 0.0f, 1.0f, 1.0f, 0.25f, "%" },
                                                          choiceRange ("rotary", "Rotary", 3, 1, "Off|Slow|Fast"), { "room", "Room", 0.0f, 1.0f, 1.0f, 0.2f, "%" } }};
    explicit Organ (double r) : rate (r)
    {
        for (int w = 0; w < kWheels; ++w)
            steps[(size_t) w] = 32.7032 * std::exp2 (w / 12.0) / rate;
        for (auto& l : horn) l.prepare (0.02, rate);
        drum.prepare (0.02, rate);
        over.prepare();
        reverb.prepare (rate);
        after.set (20.0, rate);
    }
    void reset() override
    {
        keys.reset(); how = {}; volumes = {}; hit = 0.0f; clickLeft = 0.0f;
        for (auto& l : horn) l.clear();
        drum.clear(); over.reset(); reverb.reset(); split.state = after.state = 0.0f; clickTone.reset();
    }
    void note (int pitch, float velocity) noexcept override
    {
        if (pitch < 0)
        {
            keys.reset();
            return;
        }
        if (velocity > 0.0f)
        {
            if (keys.none())
                hit = 1.0f;   // percussion only speaks when every other key is up
            hitPitch = pitch;
            clickLeft = velocity;
            how[(size_t) pitch] = 0.35f + 0.65f * velocity;
        }
        keys[(size_t) pitch] = velocity > 0.0f;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        static constexpr std::array<int, 9> kIntervals { -12, 7, 0, 12, 19, 24, 28, 31, 36 };
        std::array<float, kWheels> wanted {};
        for (int pitch = 0; pitch < 128; ++pitch)
            if (keys[(size_t) pitch])
                for (int bar = 0; bar < 9; ++bar)
                {
                    const int stop = get.choice (bar);
                    int wheel = pitch - 24 + kIntervals[(size_t) bar];
                    while (wheel >= kWheels) wheel -= 12;   // the real thing folds back when it runs out of wheels
                    while (wheel < 0) wheel += 12;
                    if (stop > 0)
                        wanted[(size_t) wheel] += gainOf (-3.0f * (float) (8 - stop)) * how[(size_t) pitch];
                }
        const int kind = get.choice (percussion);
        const float quick = smoothingFor (0.0025, rate), snap = get (click), push = 0.6f + 6.0f * get (drive) * get (drive), fall = (float) std::exp (-1.0 / (0.22 * rate)), level = kLevel / std::pow (push / 0.6f, 0.45f);
        const double target = std::array { 0.0, 0.75, 6.6 }[(size_t) get.choice (rotary)];
        const float wide = get.choice (rotary) == 0 ? 0.0f : 1.0f, wet = get (room) * 0.5f;
        split.setCutoff (800.0, rate);
        clickTone.set (FilterType::bandpass, 2400.0, 0.7, 0.0, rate);
        reverb.set (0.8f, 1.1f, 5000.0f);
        const double percStep = 440.0 * std::exp2 ((hitPitch - 69 + (kind == 2 ? 19 : 12)) / 12.0) / rate;

        std::array<float, kMaxBlock> mix {};
        for (size_t w = 0; w < (size_t) kWheels; ++w)
        {
            auto& phase = phases[w];
            auto& volume = volumes[w];
            if (wanted[w] <= 0.0f && volume < 1.0e-5f)
            {
                phase += steps[w] * n;
                phase -= std::floor (phase);
                volume = 0.0f;
                continue;
            }
            const float top = steps[w] < 0.45 ? wanted[w] : 0.0f;
            for (int i = 0; i < n; ++i)
            {
                phase += steps[w];
                phase -= std::floor (phase);
                volume += quick * (top - volume);
                mix[(size_t) i] += volume * (float) std::sin (phase * 2.0 * kPi);
            }
        }
        for (int i = 0; i < n; ++i)
        {
            float x = mix[(size_t) i];
            percPhase += percStep;
            percPhase -= std::floor (percPhase);
            if (kind > 0)
                x += hit * 1.3f * (float) std::sin (percPhase * 2.0 * kPi);
            hit *= fall;
            if (hit < 1.0e-6f)
                hit = 0.0f;
            clickLeft *= 0.9965f;
            if (clickLeft < 1.0e-5f)
                clickLeft = 0.0f;
            x += clickTone.process (random.bipolar() * clickLeft, 0) * snap * 1.5f;
            x = after.process (over.process (x * push * 0.35f, [] (float s) { return tube (s); })) * level;

            // The rotary speaker: a horn for the top and a drum for the bottom, neither of which gets going at once
            hornSpeed += (target - hornSpeed) / (0.55 * rate);
            drumSpeed += (target * 0.85 - drumSpeed) / (1.9 * rate);
            hornTurn += hornSpeed / rate; hornTurn -= std::floor (hornTurn);
            drumTurn += drumSpeed / rate; drumTurn -= std::floor (drumTurn);
            const float bottom = split.process (x), top = x - bottom;
            for (auto& l : horn)
                l.write (top);
            drum.write (bottom);
            const auto swing = [] (double turn) { return std::sin (turn * 2.0 * kPi); };
            const double a = swing (hornTurn), b = swing (hornTurn + 0.25), d = swing (drumTurn);
            const float l = horn[0].read (rate * (0.0012 + 0.0004 * wide * a)) * (1.0f + 0.4f * wide * (float) a) + drum.read (rate * (0.002 + 0.0002 * wide * d)) * (1.0f + 0.2f * wide * (float) d);
            const float r = horn[1].read (rate * (0.0012 + 0.0004 * wide * b)) * (1.0f + 0.4f * wide * (float) b) + drum.read (rate * (0.002 - 0.0002 * wide * d)) * (1.0f - 0.2f * wide * (float) d);
            float roomL = l, roomR = r;
            reverb.process (roomL, roomR);
            left[i] = l + roomL * wet;
            right[i] = r + roomR * wet;
        }
    }

private:
    static constexpr int kWheels = 91;
    static constexpr float kLevel = 0.42f;
    const double rate;
    std::array<double, kWheels> steps {}, phases {};
    std::array<float, kWheels> volumes {};
    std::array<float, 128> how {};
    std::bitset<128> keys;
    float hit = 0.0f, clickLeft = 0.0f;
    int hitPitch = 60;
    double percPhase = 0.0, hornTurn = 0.0, drumTurn = 0.0, hornSpeed = 0.75, drumSpeed = 0.6;
    std::array<Delay, 2> horn;
    Delay drum;
    OnePole split;
    Coupling after;
    Biquad clickTone;
    Oversampler over;
    Reverb reverb;
    Random random;
};

//==============================================================================
/** Bars and tines: a handful of pure tones that each die away in their own time. */
class Mallets : public DeviceProcessor
{
public:
    enum Knob { type, hardness, ring, motor, speed, body, damp };
    static constexpr std::array<ParamRange, 7> kRanges {{ choiceRange ("type", "Bars", 5, 0, "Marimba|Vibraphone|Kalimba|Glocken|Music box"), { "hard", "Mallet", 0.0f, 1.0f, 1.0f, 0.45f, "%" }, { "ring", "Ring", 0.3f, 3.0f, 0.6f, 1.0f, "x" },
                                                         { "motor", "Motor", 0.0f, 1.0f, 1.0f, 0.25f, "%" }, { "speed", "Speed", 0.5f, 9.0f, 0.6f, 5.0f, "Hz" }, { "room", "Room", 0.0f, 1.0f, 1.0f, 0.2f, "%" }, { "damp", "Damp", 0.0f, 1.0f, 1.0f, 0.2f, "%" } }};
    explicit Mallets (double r) : rate (r)    { reverb.prepare (rate); }
    void reset() override    { voices = {}; reverb.reset(); knock.reset(); }
    void note (int pitch, float velocity) noexcept override
    {
        if (velocity > 0.0f && pitch >= 0)
        {
            auto& s = chooseVoice (voices, pitch);
            s.active = s.held = s.fresh = true;
            s.pitch = pitch;
            s.age = ++clock;
            s.velocity = velocity;
        }
        else
            for (auto& s : voices)
                if (pitch < 0 || s.pitch == pitch)
                    s.held = false;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        struct Kind { std::array<float, 4> ratios, levels, times; float knock; };
        static constexpr std::array<Kind, 5> kKinds {{
            { { 1.0f, 3.93f, 9.24f, 16.2f }, { 1.0f, 0.28f, 0.12f, 0.03f }, { 0.55f, 0.12f, 0.05f, 0.03f }, 0.35f },
            { { 1.0f, 3.98f, 10.1f, 17.3f }, { 1.0f, 0.22f, 0.08f, 0.02f }, { 3.6f, 0.7f, 0.2f, 0.1f }, 0.08f },
            { { 1.0f, 5.6f, 6.4f, 12.8f }, { 1.0f, 0.14f, 0.1f, 0.05f }, { 0.9f, 0.09f, 0.07f, 0.03f }, 0.3f },
            { { 1.0f, 2.76f, 5.4f, 8.93f }, { 0.8f, 0.45f, 0.3f, 0.15f }, { 2.6f, 1.6f, 0.8f, 0.4f }, 0.12f },
            { { 1.0f, 2.0f, 6.1f, 11.8f }, { 0.9f, 0.35f, 0.18f, 0.1f }, { 1.5f, 0.9f, 0.35f, 0.15f }, 0.1f } }};
        const auto& kind = kKinds[(size_t) get.choice (type)];
        const float hard = get (hardness), hold = get (ring), wet = get (body) * 0.6f, wave = get (motor), quick = smoothingFor (0.0006, rate), stop = get (damp);
        std::array<float, kMaxBlock> mix {};
        for (auto& s : voices)
        {
            if (! s.active)
                continue;
            const double hz = 440.0 * std::exp2 ((s.pitch - 69) / 12.0), longer = std::pow (262.0 / hz, 0.5);
            if (std::exchange (s.fresh, false))
            {
                const float power = s.velocity * (0.3f + 0.7f * s.velocity);
                for (size_t m = 0; m < 4; ++m)
                {
                    // A soft mallet doesn't wake the high partials, and nothing above hearing is made at all.
                    const float soft = m == 0 ? 1.0f : std::pow (0.25f + 0.75f * hard * (0.4f + 0.6f * s.velocity) + 0.25f * hard, (float) m);
                    s.wanted[m] = hz * kind.ratios[m] < rate * 0.42 ? power * kind.levels[m] * soft * 1.4f : 0.0f;
                    s.phase[m] = 0.0;
                }
                s.thud = power * kind.knock;
            }
            float most = 0.0f;
            const float muffle = ! s.held && stop > 0.01f ? (float) std::pow (10.0, -3.0 / (rate * mixLinear (3.0f, 0.12f, std::sqrt (stop)))) : 1.0f;
            for (size_t m = 0; m < 4; ++m)
            {
                const double w = hz * kind.ratios[m] / rate;
                const float drop = (float) std::pow (10.0, -3.0 / (rate * kind.times[m] * 2.2 * hold * longer)) * muffle;
                for (int i = 0; i < n; ++i)
                {
                    s.phase[m] += w;
                    s.phase[m] -= std::floor (s.phase[m]);
                    s.wanted[m] *= drop;
                    s.level[m] += quick * (s.wanted[m] - s.level[m]);
                    mix[(size_t) i] += s.level[m] * (float) std::sin (s.phase[m] * 2.0 * kPi);
                }
                most = std::max (most, s.wanted[m] + s.level[m]);
            }
            if (s.thud > 1.0e-5f)
                for (int i = 0; i < n; ++i)
                {
                    mix[(size_t) i] += random.bipolar() * s.thud * (0.3f + 0.5f * hard);
                    s.thud *= thudFall;
                }
            if (most < 2.0e-5f && s.thud < 1.0e-4f)
                s.active = false;
        }
        knock.set (FilterType::highshelf, 3500.0, 0.7, -7.0 + 7.0 * hard, rate);
        reverb.set (0.75f, 0.9f, 5000.0f);
        for (int i = 0; i < n; ++i)
        {
            turn += get (speed) / rate;
            turn -= std::floor (turn);
            const float x = knock.process (mix[(size_t) i], 0) * (1.0f - wave * (0.5f - 0.5f * (float) std::cos (turn * 2.0 * kPi)) * 0.8f) * kLevel;
            float l = x, r = x;
            reverb.process (l, r);
            left[i] = x + l * wet;
            right[i] = x + r * wet;
        }
    }

private:
    static constexpr float kLevel = 0.32f;
    struct Voice { bool active = false, held = false, fresh = false; int pitch = -1; std::uint32_t age = 0; float velocity = 0.0f, thud = 0.0f; std::array<float, 4> wanted {}, level {}; std::array<double, 4> phase {}; };
    const double rate;
    const float thudFall = (float) std::exp (-1.0 / (0.004 * rate));
    std::array<Voice, 20> voices {};
    Reverb reverb;
    Biquad knock;
    Random random;
    double turn = 0.0;
    std::uint32_t clock = 0;
};

//==============================================================================
/** A drum kit on the usual keys: kick on C, snare on D, hats on F sharp, and so on. */
class Drums : public DeviceProcessor
{
public:
    enum Knob { kit, kickTune, snareTune, damping, wires, hats, cymbals, room, punch };
    static constexpr std::array<ParamRange, 9> kRanges {{ choiceRange ("kit", "Kit", 4, 0, "Studio|Vintage|Heavy|Tight"), { "kick", "Kick tune", -7.0f, 7.0f, 1.0f, 0.0f, "st" }, { "snare", "Drum tune", -7.0f, 7.0f, 1.0f, 0.0f, "st" },
                                                         { "damp", "Damp", 0.0f, 1.0f, 1.0f, 0.3f, "%" }, { "wires", "Snares", 0.0f, 1.0f, 1.0f, 0.6f, "%" }, { "hats", "Hats", -18.0f, 9.0f, 1.0f, 0.0f, "dB" }, { "cymbals", "Cymbals", -18.0f, 9.0f, 1.0f, 0.0f, "dB" },
                                                         { "room", "Room", 0.0f, 1.0f, 1.0f, 0.3f, "%" }, { "punch", "Punch", 0.0f, 1.0f, 1.0f, 0.4f, "%" } }};
    explicit Drums (double r) : rate (r)    { reverb.prepare (rate); for (auto& o : over) o.prepare(); }
    void reset() override    { voices = {}; reverb.reset(); for (auto& o : over) o.reset(); for (auto& c : after) c.state = 0.0f; follow = 0.0f; }

    void note (int pitch, float velocity) noexcept override
    {
        if (velocity <= 0.0f || pitch < 0)
            return;   // drums ring for as long as they ring
        const Part part = partFor (pitch);
        auto& s = chooseVoice (voices, pitch);
        s = {};
        s.active = s.fresh = true;
        s.pitch = pitch;
        s.part = part;
        s.age = ++clock;
        s.velocity = velocity;
        if (part == Part::closedHat || part == Part::footHat)   // closing the hats stops them ringing
            for (auto& other : voices)
                if (other.active && other.part == Part::openHat)
                    other.choked = true;
    }

    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const int which = get.choice (kit);
        std::array<float, kMaxBlock> l {}, r {}, sendL {}, sendR {};
        for (auto& s : voices)
        {
            if (! s.active)
                continue;
            if (std::exchange (s.fresh, false))
                strike (s, which, get (kickTune), get (snareTune), get (damping), get (wires));
            const float volume = s.loud * (isHat (s.part) ? gainOf (get (hats)) : isCymbal (s.part) ? gainOf (get (cymbals)) : 1.0f);
            const float gl = volume * std::sqrt (0.5f * (1.0f - s.pan)) * 1.414f, gr = volume * std::sqrt (0.5f * (1.0f + s.pan)) * 1.414f, send = s.part == Part::kick ? 0.35f : 1.0f;
            float most = 0.0f;
            for (int i = 0; i < n; ++i)
            {
                const float x = next (s);
                most = std::max (most, std::abs (x));
                l[(size_t) i] += x * gl;
                r[(size_t) i] += x * gr;
                sendL[(size_t) i] += x * gl * send;
                sendR[(size_t) i] += x * gr * send;
            }
            s.quiet = most < 1.0e-4f ? s.quiet + n : 0;
            if (s.quiet > (int) (0.1 * rate))
                s.active = false;
        }
        static constexpr std::array<float, 4> kSize { 0.85f, 0.75f, 1.35f, 0.7f }, kTail { 0.7f, 0.5f, 1.4f, 0.3f };
        reverb.set (kSize[(size_t) which], kTail[(size_t) which], which == 1 ? 3500.0f : 6500.0f);
        const float wet = get (room) * 0.7f, press = get (punch), drive = 0.7f + 1.6f * press, attack = smoothingFor (0.012, rate), release = smoothingFor (0.09, rate);
        for (auto& c : after) c.set (18.0, rate);
        for (int i = 0; i < n; ++i)
        {
            float roomL = sendL[(size_t) i], roomR = sendR[(size_t) i];
            reverb.process (roomL, roomR);
            const float a = l[(size_t) i] + roomL * wet, b = r[(size_t) i] + roomR * wet;
            // Squeezes after the first hit has passed, so what comes through is mostly the hit.
            const float now = std::max (std::abs (a), std::abs (b));
            follow += (now > follow ? attack : release) * (now - follow);
            const float gain = (1.0f + 0.5f * press) / (1.0f + press * 2.2f * follow) * drive;
            left[i]  = kLevel * after[0].process (over[0].process (a * gain, [] (float x) { return softClip (x); }));
            right[i] = kLevel * after[1].process (over[1].process (b * gain, [] (float x) { return softClip (x); }));
        }
    }

private:
    enum class Part { kick, snare, rim, clap, closedHat, footHat, openHat, tom, crash, ride, bell, splash, cowbell, tambourine, shaker, conga, clave };
    static bool isHat (Part p)       { return p == Part::closedHat || p == Part::footHat || p == Part::openHat; }
    static bool isCymbal (Part p)    { return p == Part::crash || p == Part::ride || p == Part::bell || p == Part::splash; }

    static Part partFor (int pitch)
    {
        switch (pitch)
        {
            case 35: case 36:                                               return Part::kick;
            case 37:                                                        return Part::rim;
            case 38: case 40:                                               return Part::snare;
            case 39:                                                        return Part::clap;
            case 41: case 43: case 45: case 47: case 48: case 50:           return Part::tom;
            case 42:                                                        return Part::closedHat;
            case 44:                                                        return Part::footHat;
            case 46:                                                        return Part::openHat;
            case 49: case 57: case 52:                                      return Part::crash;
            case 51: case 59:                                               return Part::ride;
            case 53:                                                        return Part::bell;
            case 55:                                                        return Part::splash;
            case 54:                                                        return Part::tambourine;
            case 56:                                                        return Part::cowbell;
            case 69: case 70: case 82:                                      return Part::shaker;
            case 75: case 76: case 77:                                      return Part::clave;
            default:                                                        return pitch < 35 ? Part::kick : Part::conga;
        }
    }

    struct Voice
    {
        bool active = false, fresh = false, held = false, choked = false;
        int pitch = -1, quiet = 0, claps = 0, clapTimer = 0;
        Part part = Part::kick;
        std::uint32_t age = 0;
        float velocity = 0.0f, loud = 1.0f, pan = 0.0f;
        // Skins and shells: tones that start sharp and settle
        std::array<double, 6> phase {}, step {};
        std::array<float, 6> level {}, fall {};
        float sharp = 0.0f, sharpFall = 0.99f;
        int tones = 0;
        bool metal = false;
        // Noise: snare wires, breath and shimmer
        float noise = 0.0f, noiseFall = 0.99f, click = 0.0f, clickFall = 0.9f, build = 1.0f, rise = 1.0f;
        Biquad shape, second;
    };

    void tone (Voice& s, double hz, float amount, double seconds)
    {
        if (s.tones < 6 && hz < rate * 0.45)
        {
            const auto k = (size_t) s.tones++;
            s.step[k] = hz / rate;
            s.level[k] = amount;
            s.fall[k] = fallFor (seconds);
        }
    }
    float fallFor (double seconds) const    { return (float) std::pow (10.0, -3.0 / (std::max (0.004, seconds) * rate)); }   // to -60 dB

    void strike (Voice& s, int which, float kickSteps, float drumSteps, float damped, float wire)
    {
        const float v = s.velocity, power = v * (0.35f + 0.65f * v);
        const double kickUp = std::exp2 (kickSteps / 12.0), drumUp = std::exp2 (drumSteps / 12.0), longer = 1.45 - 1.1 * damped;
        s.loud = power;
        const auto noiseThrough = [&] (FilterType type, double hz, double q, float amount, double seconds)
        {
            s.shape.set (type, hz, q, 0.0, rate);
            s.noise = amount;
            s.noiseFall = fallFor (seconds);
        };
        switch (s.part)
        {
            case Part::kick:
            {
                static constexpr std::array<double, 4> kHz { 52.0, 58.0, 46.0, 60.0 }, kTime { 0.55, 0.42, 0.7, 0.28 };
                const double hz = kHz[(size_t) which] * kickUp;
                tone (s, hz, 1.25f, kTime[(size_t) which] * longer);
                tone (s, hz * 1.62, 0.22f, 0.12 * longer);
                s.sharp = 1.9f + 1.3f * v;
                s.sharpFall = fallFor (0.13);
                noiseThrough (FilterType::bandpass, which == 1 ? 1600.0 : which == 2 ? 3600.0 : 2600.0, 0.8, (which == 1 ? 0.35f : 0.8f) * (0.3f + 0.7f * v), 0.022);
                break;
            }
            case Part::snare:
            {
                static constexpr std::array<double, 4> kHz { 186.0, 168.0, 176.0, 224.0 };
                const double hz = kHz[(size_t) which] * drumUp * (s.pitch == 40 ? 1.12 : 1.0);
                tone (s, hz, 0.75f, 0.19 * longer);
                tone (s, hz * 1.52, 0.42f, 0.14 * longer);
                tone (s, hz * 2.31, 0.2f, 0.09 * longer);
                s.sharp = 0.35f * v;
                s.sharpFall = fallFor (0.06);
                noiseThrough (FilterType::bandpass, 3300.0, 0.45, (0.25f + 2.0f * wire) * (0.45f + 0.55f * v), (0.17 + 0.16 * wire) * longer);
                s.click = 0.8f * v;
                s.clickFall = fallFor (0.008);
                break;
            }
            case Part::rim:
                tone (s, 480.0 * drumUp, 0.5f, 0.05);
                tone (s, 1720.0 * drumUp, 0.6f, 0.035);
                noiseThrough (FilterType::bandpass, 3800.0, 1.2, 0.6f, 0.02);
                break;
            case Part::clap:
                noiseThrough (FilterType::bandpass, 1250.0, 1.1, 1.9f, 0.022);
                s.claps = 3;
                s.clapTimer = (int) (0.0105 * rate);
                break;
            case Part::closedHat:
            case Part::footHat:
            case Part::openHat:
            {
                const bool open = s.part == Part::openHat;
                const double time = open ? 0.75 * longer : s.part == Part::footHat ? 0.1 : (0.07 + 0.05 * v) * longer;
                for (const auto& [hz, amount] : { std::pair (3170.0, 0.16f), std::pair (4310.0, 0.18f), std::pair (5480.0, 0.16f), std::pair (6890.0, 0.14f), std::pair (8230.0, 0.12f), std::pair (9870.0, 0.1f) })
                    tone (s, hz * (which == 1 ? 0.88 : 1.0), amount * 0.6f, time);
                noiseThrough (FilterType::highpass, which == 1 ? 6000.0 : 7200.0, 0.8, open ? 0.42f : 0.55f, time);
                s.metal = true;
                s.pan = 0.28f;
                break;
            }
            case Part::tom:
            {
                const double hz = 78.0 * std::exp2 ((s.pitch - 41) / 9.0) * drumUp;
                tone (s, hz, 1.0f, 0.62 * longer * std::sqrt (100.0 / hz));
                tone (s, hz * 1.59, 0.3f, 0.25 * longer);
                tone (s, hz * 2.14, 0.14f, 0.14 * longer);
                s.sharp = 0.35f + 0.25f * v;
                s.sharpFall = fallFor (0.12);
                noiseThrough (FilterType::bandpass, 1900.0, 0.8, 0.4f * (0.3f + 0.7f * v), 0.025);
                s.pan = juce::jmap ((float) s.pitch, 41.0f, 50.0f, -0.45f, 0.4f);
                break;
            }
            case Part::crash:
            case Part::splash:
            {
                const double time = s.part == Part::splash ? 0.9 : 2.8, up = s.pitch == 57 ? 1.13 : s.pitch == 52 ? 0.8 : 1.0;
                for (const auto& [hz, amount] : { std::pair (412.0, 0.1f), std::pair (1130.0, 0.1f), std::pair (2470.0, 0.13f), std::pair (3890.0, 0.14f), std::pair (5630.0, 0.13f), std::pair (7910.0, 0.1f) })
                    tone (s, hz * up, amount * 0.6f, time * longer * 0.8);
                noiseThrough (FilterType::highpass, 3600.0 * up, 0.5, 0.6f, time * longer);
                s.metal = true;
                s.build = 0.25f;
                s.rise = smoothingFor (0.006, rate);
                s.pan = s.pitch == 57 ? 0.5f : -0.45f;
                break;
            }
            case Part::ride:
            case Part::bell:
            {
                const bool cup = s.part == Part::bell;
                for (const auto& [hz, amount] : { std::pair (588.0, 0.2f), std::pair (1340.0, 0.26f), std::pair (2960.0, 0.3f), std::pair (4420.0, 0.22f), std::pair (6240.0, 0.16f), std::pair (8820.0, 0.1f) })
                    tone (s, hz, amount * (cup ? 0.9f : 0.32f), (cup ? 1.6 : 1.9) * longer);
                noiseThrough (FilterType::highpass, 5200.0, 0.6, cup ? 0.12f : 0.22f, 1.3 * longer);
                s.click = 0.4f;
                s.clickFall = fallFor (0.006);
                s.metal = ! cup;
                s.pan = 0.42f;
                break;
            }
            case Part::cowbell:
                tone (s, 562.0, 0.5f, 0.32);
                tone (s, 845.0, 0.55f, 0.28);
                tone (s, 1690.0, 0.16f, 0.12);
                noiseThrough (FilterType::bandpass, 2500.0, 1.0, 0.3f, 0.015);
                break;
            case Part::tambourine:
                for (const double hz : { 5210.0, 6630.0, 7980.0, 9540.0 })
                    tone (s, hz, 0.11f, 0.22);
                noiseThrough (FilterType::highpass, 6500.0, 0.8, 0.5f, 0.2);
                s.metal = true;
                s.pan = -0.25f;
                break;
            case Part::shaker:
                noiseThrough (FilterType::bandpass, 6200.0, 1.0, 1.0f, 0.09);
                s.build = 0.0f;
                s.rise = smoothingFor (0.012, rate);
                s.pan = -0.35f;
                break;
            case Part::clave:
                tone (s, s.pitch == 75 ? 2480.0 : s.pitch == 76 ? 1180.0 : 860.0, 0.9f, 0.07);
                noiseThrough (FilterType::bandpass, 3000.0, 1.0, 0.25f, 0.008);
                break;
            case Part::conga:
            {
                const double hz = 180.0 * std::exp2 ((s.pitch - 60) / 12.0) * drumUp;
                tone (s, hz, 0.9f, 0.3 * longer);
                tone (s, hz * 1.5, 0.25f, 0.12);
                tone (s, hz * 2.2, 0.16f, 0.07);
                s.sharp = 0.18f;
                s.sharpFall = fallFor (0.05);
                noiseThrough (FilterType::bandpass, 2200.0, 0.8, 0.35f, 0.014);
                break;
            }
        }
    }

    float next (Voice& s)
    {
        if (s.choked)
        {
            s.noise *= chokeFall;
            for (auto& x : s.level)
                x *= chokeFall;
        }
        s.build += s.rise * (1.0f - s.build);
        float x = 0.0f;
        const double up = 1.0 + s.sharp;
        s.sharp *= s.sharpFall;
        for (int k = 0; k < s.tones; ++k)
        {
            const auto t = (size_t) k;
            s.phase[t] += s.step[t] * up;
            s.phase[t] -= std::floor (s.phase[t]);
            const auto wave = (float) std::sin (s.phase[t] * 2.0 * kPi);
            x += s.level[t] * wave;
            s.level[t] *= s.fall[t];
        }
        const float hiss = random.bipolar();
        if (s.metal)
            x *= 1.0f + 1.6f * hiss;   // no two moments of a cymbal are the same
        x += s.shape.process (hiss * s.noise, 0);
        s.noise *= s.noiseFall;
        if (s.click > 1.0e-4f)
        {
            x += hiss * s.click;
            s.click *= s.clickFall;
        }
        if (s.claps > 0 && --s.clapTimer <= 0)
        {
            s.clapTimer = (int) (0.0105 * rate);
            s.noise = 1.9f;
            s.noiseFall = --s.claps == 0 ? fallFor (0.19) : fallFor (0.022);
        }
        return x * s.build;
    }

    static constexpr float kLevel = 0.6f;
    const double rate;
    const float chokeFall = (float) std::pow (10.0, -3.0 / (0.05 * rate));
    std::array<Voice, 24> voices {};
    Reverb reverb;
    std::array<Oversampler, 2> over;
    std::array<Coupling, 2> after;
    Random random;
    float follow = 0.0f;
    std::uint32_t clock = 0;
};

//==============================================================================
/** A warm polyphonic synth for pads, basses and leads. */
class PolySynth : public DeviceProcessor
{
public:
    enum Knob { wave, blend, detune, sub, cutoff, peak, sweep, attack, decay, sustain, release, chorus, glide };
    static constexpr std::array<ParamRange, 13> kRanges {{ choiceRange ("wave", "Wave", 3, 0, "Saw|Square|Pulse"), { "mix", "Second", 0.0f, 1.0f, 1.0f, 0.6f, "%" }, { "detune", "Detune", 0.0f, 40.0f, 0.5f, 9.0f, " ct" }, { "sub", "Sub", 0.0f, 1.0f, 1.0f, 0.3f, "%" },
                                                          { "cutoff", "Cutoff", 60.0f, 14000.0f, 0.3f, 1500.0f, "Hz" }, { "peak", "Peak", 0.0f, 1.0f, 1.0f, 0.2f, "%" }, { "sweep", "Sweep", 0.0f, 5.0f, 1.0f, 1.8f, "oct" },
                                                          { "attack", "Attack", 0.002f, 3.0f, 0.3f, 0.012f, "s" }, { "decay", "Decay", 0.02f, 5.0f, 0.4f, 0.8f, "s" }, { "sustain", "Hold", 0.0f, 1.0f, 1.0f, 0.65f, "%" }, { "release", "Release", 0.01f, 6.0f, 0.3f, 0.35f, "s" },
                                                          { "chorus", "Chorus", 0.0f, 1.0f, 1.0f, 0.45f, "%" }, { "glide", "Glide", 0.0f, 0.4f, 0.5f, 0.0f, "s" } }};
    explicit PolySynth (double r) : rate (r)    { for (auto& l : lines) l.prepare (0.03, rate); after.set (18.0, rate); }
    void reset() override    { voices = {}; for (auto& l : lines) l.clear(); after.state = 0.0f; last = 0.0; }
    void note (int pitch, float velocity) noexcept override
    {
        if (velocity > 0.0f && pitch >= 0)
        {
            auto& s = chooseVoice (voices, pitch);
            const bool wasOn = s.active;
            s.active = s.held = s.rising = true;
            s.pitch = pitch;
            s.age = ++clock;
            s.velocity = velocity;
            s.target = 440.0 * std::exp2 ((pitch - 69) / 12.0);
            s.hz = last > 0.0 ? last : s.target;
            last = s.target;
            if (! wasOn)
            {
                s.amp = s.filterEnv = 0.0f;
                s.low = s.band = 0.0f;
                s.a = random.next(); s.b = random.next(); s.c = 0.0;
            }
            s.filterEnv = 1.0f;
        }
        else
            for (auto& s : voices)
                if (pitch < 0 || s.pitch == pitch)
                    s.held = false;
    }
    void process (float* left, float* right, int n, const float* v, const int*, const PlayContext&) noexcept override
    {
        const Reader get { kRanges, v };
        const int shape = get.choice (wave);
        const float second = get (blend), under = get (sub), hold = get (sustain), res = 1.9f - 1.75f * get (peak), wide = get (chorus);
        const float up = smoothingFor (get (attack) * 0.4, rate), down = smoothingFor (get (decay) * 0.4, rate), away = smoothingFor (get (release) * 0.35, rate);
        const double apart = std::exp2 (get (detune) / 1200.0), slide = get (glide) > 0.001f ? smoothingFor (get (glide) * 0.4, rate / n) : 1.0, open = get (cutoff), octaves = get (sweep);
        std::array<float, kMaxBlock> mix {};
        for (auto& s : voices)
        {
            if (! s.active)
                continue;
            s.hz += slide * (s.target - s.hz);
            const double wa = std::min (0.45, s.hz / rate), wb = std::min (0.45, wa * apart), wc = wa * 0.5;
            const float filterFall = smoothingFor (get (decay) * 0.5, rate / n);
            const double hz = std::min (rate * 0.44, open * std::exp2 (octaves * s.filterEnv * (0.4f + 0.6f * s.velocity)) * std::pow (s.hz / 262.0, 0.35));
            s.filterEnv -= filterFall * s.filterEnv;
            const float g = (float) std::tan (kPi * hz / rate), a1 = 1.0f / (1.0f + g * (g + res)), a2 = g * a1, a3 = g * a2, loud = s.velocity * (0.45f + 0.55f * s.velocity);
            for (int i = 0; i < n; ++i)
            {
                const auto osc = [shape] (double& phase, double w)
                {
                    phase += w;
                    phase -= std::floor (phase);
                    const auto saw = [w] (double p) { return (float) (2.0 * p - 1.0) - step (p, w); };
                    if (shape == 0)
                        return saw (phase);
                    const double width = shape == 1 ? 0.5 : 0.22;
                    double other = phase + width;
                    other -= std::floor (other);
                    return (saw (phase) - saw (other)) * (shape == 1 ? 0.8f : 1.0f);
                };
                float x = osc (s.a, wa) + second * osc (s.b, wb);
                s.c += wc;
                s.c -= std::floor (s.c);
                x += under * 1.2f * (float) std::sin (s.c * 2.0 * kPi);
                if (s.held && s.rising)
                {
                    s.amp += up * (1.25f - s.amp);
                    s.rising = s.amp < 1.0f;
                }
                else
                    s.amp += (s.held ? down : away) * ((s.held ? hold : 0.0f) - s.amp);
                // A two-pole filter that keeps its nerve when it's swept
                const float v3 = softClip (x * 0.4f) * 2.5f - s.low, v1 = a1 * s.band + a2 * v3, v2 = s.low + a2 * s.band + a3 * v3;
                s.band = 2.0f * v1 - s.band;
                s.low = 2.0f * v2 - s.low;
                mix[(size_t) i] += v2 * s.amp * loud;
            }
            if (! s.held && s.amp < 1.0e-5f)
                s.active = false;
        }
        for (int i = 0; i < n; ++i)
        {
            sway += 0.55 / rate;
            sway -= std::floor (sway);
            const float x = after.process (mix[(size_t) i]) * kLevel, turn = (float) std::sin (sway * 2.0 * kPi);
            for (auto& l : lines)
                l.write (x);
            left[i]  = x * (1.0f - 0.3f * wide) + wide * 0.8f * lines[0].read (rate * (0.0085 + 0.0028 * turn));
            right[i] = x * (1.0f - 0.3f * wide) + wide * 0.8f * lines[1].read (rate * (0.0105 - 0.0028 * turn));
        }
    }

private:
    /** Rounds off the jump in a saw wave just enough to keep it from aliasing. */
    static float step (double p, double w)
    {
        if (p < w)          { const double t = p / w;         return (float) (t + t - t * t - 1.0); }
        if (p > 1.0 - w)    { const double t = (p - 1.0) / w; return (float) (t * t + t + t + 1.0); }
        return 0.0f;
    }
    static constexpr float kLevel = 0.22f;
    struct Voice { bool active = false, held = false, rising = false; int pitch = -1; std::uint32_t age = 0; float velocity = 0.0f, amp = 0.0f, filterEnv = 0.0f, low = 0.0f, band = 0.0f; double hz = 440.0, target = 440.0, a = 0.0, b = 0.0, c = 0.0; };
    const double rate;
    std::array<Voice, 12> voices {};
    std::array<Delay, 2> lines;
    Coupling after;
    Random random;
    double sway = 0.0, last = 0.0;
    std::uint32_t clock = 0;
};

template <typename Machine>
void add (std::vector<DeviceInfo>& list, const char* id, const char* name, const char* category, const char* blurb, std::uint32_t colour, int octave, const char* surface)
{
    DeviceInfo info;
    info.id = juce::String ("stomp.") + id;
    info.name = name;
    info.module = "stomp";
    info.section = "Instruments";
    info.category = category;
    info.blurb = blurb;
    info.kind = DeviceKind::instrument;
    info.colour = colour;
    info.octave = octave;
    info.surface = surface;
    addParams (info, Machine::kRanges);
    info.create = [] (double rate) { return std::make_unique<Machine> (rate); };
    list.push_back (std::move (info));
}

} // namespace

void addStompInstruments (std::vector<DeviceInfo>& list)
{
    add<Acoustic>      (list, "acoustic", "Old Oak",      "Acoustic guitar", "Steel, nylon or twelve strings on a wooden body. Chords are strummed.", 0xffb07a3e, 3, "strings");
    add<Electric>      (list, "electric", "Ashwood",      "Electric guitar", "Four pickups and a palm mute. Follow it with pedals and an amp.", 0xff8f3f2a, 3, "strings");
    add<Bass>          (list, "bass",     "Walnut Bass",  "Bass guitar",     "Played with fingers, a pick or a slapping thumb.", 0xff5a3d28, 1, "bass");
    add<Drums>         (list, "drums",    "Barn Kit",     "Drum kit",        "Kick, snare, toms, hats and cymbals in a room, laid out on the usual keys.", 0xff7a4a30, 2, "pads");
    add<ElectricPiano> (list, "keys",     "Copper Keys",  "Electric piano",  "Soft and round when you play gently, barking when you don't.", 0xffb87340, 4, "keys");
    add<Organ>         (list, "organ",    "Chapel Organ", "Organ",           "Nine drawbars, percussion and a rotary speaker that takes its time.", 0xff4e2f1e, 4, "keys");
    add<Mallets>       (list, "mallets",  "Birch Bars",   "Mallets",         "Marimba, vibraphone, kalimba, glockenspiel and a music box.", 0xffcaa66a, 4, "keys");
    add<PolySynth>     (list, "synth",    "Fern Synth",   "Synth",           "A warm synth for pads, basses and leads.", 0xff4f7a4a, 4, "keys");
}

} // namespace root
