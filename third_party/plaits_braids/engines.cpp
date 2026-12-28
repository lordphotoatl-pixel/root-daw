// Written for Root.
#define TEST 1   // the portable versions, without the modules' own processor's instructions
#include "braids/macro_oscillator.h"
#include "plaits/dsp/voice.h"
#include "engines.h"
#include <algorithm>
#include <cmath>
#include <memory>

const char* const kMacroNames[kNumMacros] {
    "csaw", "morph", "saw_square", "sine_triangle", "buzz", "square_sub", "saw_sub", "square_sync", "saw_sync", "triple_saw", "triple_square",
    "triple_triangle", "triple_sine", "triple_ring_mod", "saw_swarm", "saw_comb", "toy", "digital_filter_lp", "digital_filter_pk", "digital_filter_bp",
    "digital_filter_hp", "vosim", "vowel", "vowel_fof", "harmonics", "fm", "feedback_fm", "chaotic_feedback_fm", "plucked", "bowed", "blown", "fluted",
    "struck_bell", "struck_drum", "kick", "cymbal", "snare", "wavetables", "wave_map", "wave_line", "wave_paraphonic", "filtered_noise",
    "twin_peaks_noise", "clocked_noise", "granular_cloud", "particle_noise", "digital_modulation" };
const char* const kPlaitsNames[kNumPlaits] {
    "va_vcf", "phase_distortion", "six_op_a", "six_op_b", "six_op_c", "wave_terrain", "string_machine", "chiptune", "virtual_analog", "waveshaping",
    "fm", "grain", "additive", "wavetable", "chord", "speech", "swarm", "noise", "particle", "string", "modal", "bass_drum", "snare_drum", "hi_hat" };

namespace
{

struct Macro : ModuleVoice
{
    explicit Macro (int s) : shape ((braids::MacroOscillatorShape) s)
    {
        rate = 96000.0f;
        oscillator = std::make_unique<braids::MacroOscillator>();
        oscillator->Init();
        oscillator->set_shape (shape);
    }
    void start (float p, float v) override
    {
        pitch = p;
        gain = v;
        held = true;
        rising = true;
        movement = 1.0f;
        oscillator->Strike();
    }
    void stop() override                    { held = false; }
    int blockSize() const override          { return 24; }
    void render (float* left, float* right) override
    {
        const float step = 24.0f / rate;
        const float attack = 0.001f * std::pow (1500.0f, knobs[2]), release = 0.01f * std::pow (400.0f, knobs[3]);
        const float from = level;
        if (rising)
        {
            level += step / attack;
            if (level >= 1.0f) { level = 1.0f; rising = false; }
        }
        else if (! held)
            level *= std::exp (-step * 5.0f / release);
        movement *= std::exp (-step * 4.0f);
        const float timbre = std::clamp (knobs[0] + (knobs[4] * 2.0f - 1.0f) * movement, 0.0f, 1.0f);
        oscillator->set_pitch ((int16_t) std::clamp ((pitch + 0.0f) * 128.0f, 0.0f, 16383.0f));
        oscillator->set_parameters ((int16_t) (timbre * 32767.0f), (int16_t) (knobs[1] * 32767.0f));
        uint8_t sync[24] {};
        int16_t out[24] {};
        oscillator->Render (sync, out, 24);
        for (int i = 0; i < 24; ++i)
            left[i] = right[i] = (float) out[i] / 32768.0f * gain * (from + (level - from) * (float) i / 24.0f);
    }
    std::unique_ptr<braids::MacroOscillator> oscillator;
    const braids::MacroOscillatorShape shape;
    float pitch = 60.0f, gain = 0.0f, level = 0.0f, movement = 0.0f;
    bool held = false, rising = false;
};

struct Plaits : ModuleVoice
{
    explicit Plaits (int engine)
    {
        stmlib::BufferAllocator allocator (memory, sizeof (memory));
        voice.Init (&allocator);
        std::memset (&patch, 0, sizeof (patch));
        std::memset (&modulations, 0, sizeof (modulations));
        patch.engine = engine;
        patch.lpg_colour = 0.5f;
        modulations.trigger_patched = modulations.level_patched = true;
    }
    void start (float pitch, float v) override
    {
        patch.note = pitch;
        velocity = v;
        held = true;
        wait = 2;     // the module looks for the trigger going up, so it has to be down first
    }
    void stop() override               { held = false; }
    int blockSize() const override     { return 12; }
    void render (float* left, float* right) override
    {
        patch.harmonics = knobs[0];
        patch.timbre = knobs[1];
        patch.morph = knobs[2];
        patch.decay = knobs[3];
        patch.timbre_modulation_amount = knobs[4] * 2.0f - 1.0f;
        modulations.trigger = wait > 0 ? 0.0f : held ? 1.0f : 0.0f;
        wait = std::max (0, wait - 1);
        modulations.level = held ? velocity : 0.0f;
        plaits::Voice::Frame frames[12];
        voice.Render (patch, modulations, frames, 12);
        for (int i = 0; i < 12; ++i)
        {
            const float out = frames[i].out / 32768.0f, aux = frames[i].aux / 32768.0f;
            left[i] = 0.8f * out + 0.2f * aux;       // its two outputs, a little to each side
            right[i] = 0.8f * out - 0.2f * aux;
        }
    }
    plaits::Voice voice;
    plaits::Patch patch;
    plaits::Modulations modulations;
    alignas (16) char memory[65536] {};
    float velocity = 0.0f;
    bool held = false;
    int wait = 0;
};

} // namespace

ModuleVoice* makeMacro (int shape)      { return new Macro (shape); }
ModuleVoice* makePlaits (int engine)    { return new Plaits (engine); }
