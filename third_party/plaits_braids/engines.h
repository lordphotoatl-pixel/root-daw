// Root's way in to the two modules' engines, without their headers. Written for Root.
#pragma once
#include "../zeroed.h"

struct ModuleVoice
{
    ROOT_ZEROED
    virtual ~ModuleVoice() = default;
    virtual void start (float pitch, float velocity) = 0;
    virtual void stop() = 0;
    virtual int blockSize() const = 0;
    virtual void render (float* left, float* right) = 0;   // blockSize() samples
    float knobs[5] {};
    float rate = 48000.0f;                                 // what it runs at
};
constexpr int kNumMacros = 47, kNumPlaits = 24;
extern const char* const kMacroNames[kNumMacros];
extern const char* const kPlaitsNames[kNumPlaits];
ModuleVoice* makeMacro (int shape);     // timbre, colour, attack, release, movement
ModuleVoice* makePlaits (int engine);   // harmonics, timbre, morph, decay, movement
