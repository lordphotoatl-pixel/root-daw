// What code made by the Faust compiler expects to find around it. Written for Root.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <math.h>
#include <string.h>

#ifndef FAUSTFLOAT
 #define FAUSTFLOAT float
#endif

struct Meta
{
    void declare (const char*, const char*) {}
};

struct UI
{
    virtual ~UI() = default;
    void openTabBox (const char*) {}
    void openHorizontalBox (const char*) {}
    void openVerticalBox (const char*) {}
    void closeBox() {}
    void addSoundfile (const char*, const char*, void**) {}
    void addHorizontalBargraph (const char*, float*, float, float) {}
    void addVerticalBargraph (const char*, float*, float, float) {}
    void addButton (const char* label, float* zone)                                                      { add (label, zone, 0.0f, 0.0f, 1.0f, 1.0f); }
    void addCheckButton (const char* label, float* zone)                                                 { add (label, zone, 0.0f, 0.0f, 1.0f, 1.0f); }
    void addVerticalSlider (const char* l, float* z, float init, float low, float high, float step)      { add (l, z, init, low, high, step); }
    void addHorizontalSlider (const char* l, float* z, float init, float low, float high, float step)    { add (l, z, init, low, high, step); }
    void addNumEntry (const char* l, float* z, float init, float low, float high, float step)            { add (l, z, init, low, high, step); }
    virtual void declare (float* zone, const char* key, const char* value) = 0;
    virtual void add (const char* label, float* zone, float init, float low, float high, float step) = 0;
};

struct dsp
{
    virtual ~dsp() = default;
    virtual int getNumInputs() = 0;
    virtual int getNumOutputs() = 0;
    virtual void init (int rate) = 0;
    virtual void instanceClear() = 0;
    virtual void buildUserInterface (UI*) = 0;
    virtual void compute (int count, float** in, float** out) = 0;
};

struct FaustEntry { const char* key; dsp* (*make)(); };
extern const FaustEntry kFaustEntries[];
extern const int kNumFaustEntries;
