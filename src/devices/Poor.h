#pragma once

#include "Ranges.h"

namespace root
{

/** Makes the most of a cheap microphone. It listens for hiss, hum, a boxy or dull sound and an uneven level, and mends what it finds. */
class Poor : public DeviceProcessor
{
public:
    enum Knob { strength, noise, room, tone, shine, level, kCount };
    static constexpr std::array<ParamRange, kCount> kRanges {{
        { "strength", "Strength", 0.0f, 1.0f, 1.0f, 1.0f, "%" }, { "noise", "Noise", 0.0f, 1.0f, 1.0f, 1.0f, "%" },
        { "room", "Room", 0.0f, 1.0f, 1.0f, 0.6f, "%" },         { "tone", "Tone", 0.0f, 1.0f, 1.0f, 1.0f, "%" },
        { "shine", "Shine", 0.0f, 1.0f, 1.0f, 0.85f, "%" },       { "level", "Even", 0.0f, 1.0f, 1.0f, 0.8f, "%" } }};

    explicit Poor (double sampleRate);
    ~Poor() override;
    void reset() override;
    int latency() const noexcept override;
    void process (float* left, float* right, int numSamples, const float* values, const int*, const PlayContext&) noexcept override;

private:
    struct Work;
    std::unique_ptr<Work> work;
};

} // namespace root
