// Root's way in to Rakarrack's effects. Written for Root.
#pragma once

struct RakEffect
{
    virtual ~RakEffect() = default;
    virtual void out (float* left, float* right) = 0;     // 32 samples, in place
    virtual void change (int what, int value) = 0;
    virtual int value (int what) = 0;
    virtual void preset (int number) = 0;
    virtual void clear() = 0;
    virtual float dryness() = 0;                          // below 0 if it does its own mixing
};
struct RakKnob { int what; const char* name; float low, high; int add; const char* choices; };
struct RakEntry { const char* key; RakEffect* (*make)(); int numKnobs; const RakKnob* knobs; };
extern const RakEntry kRakEffects[];
extern const int kNumRakEffects;
void setRakRate (double rate);                            // of what this thread does next
