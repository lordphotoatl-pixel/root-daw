// What the mda plugins need from a host, in place of lvz/audioeffectx.h and LV2. Written for Root.
#pragma once
#include "../zeroed.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int (*audioMasterCallback) (int, int, int, int, int, int);
enum { kLvzPinIsActive = 1, kLvzPinIsStereo = 2, kLvzMidiType = 0 };
struct LvzPinProperties { char label[64]; int flags; };
struct LvzEvent { int type; };
struct LvzMidiEvent : LvzEvent { char* midiData; int32_t deltaFrames; };
struct LvzEvents { int32_t numEvents; LvzEvent** events; };
#define DECLARE_LVZ_DEPRECATED(x) x

typedef uint32_t LV2_URID;
struct LV2_Atom { uint32_t size, type; };
struct LV2_Atom_Event { struct { int64_t frames; } time; LV2_Atom body; uint8_t data[8]; };
struct LV2_Atom_Sequence_Body { int count; LV2_Atom_Event events[256]; };
struct LV2_Atom_Sequence { LV2_Atom atom; LV2_Atom_Sequence_Body body; };
#define LV2_ATOM_BODY_CONST(atom) ((const void*) ((const LV2_Atom*) (atom) + 1))
inline LV2_Atom_Event* lv2_atom_sequence_begin (const LV2_Atom_Sequence_Body* b)                                { return const_cast<LV2_Atom_Event*> (b->events); }
inline bool lv2_atom_sequence_is_end (const LV2_Atom_Sequence_Body* b, uint32_t, const LV2_Atom_Event* e)       { return e >= b->events + b->count; }
inline LV2_Atom_Event* lv2_atom_sequence_next (const LV2_Atom_Event* e)                                         { return const_cast<LV2_Atom_Event*> (e) + 1; }

class AudioEffect
{
public:
    ROOT_ZEROED

public:
    virtual ~AudioEffect() {}
    virtual void setParameter (int32_t, float) = 0;
    virtual void setParameterAutomated (int32_t, float) {}
    virtual float getParameter (int32_t) = 0;
    virtual void masterIdle() {}
};

class AudioEffectX : public AudioEffect
{
public:
    AudioEffectX (audioMasterCallback, int32_t programs, int32_t params) : numParams (params), numPrograms (programs) {}
    virtual void process (float**, float**, int32_t) {}
    virtual void processReplacing (float**, float**, int32_t) = 0;
    void setMidiEventType (LV2_URID type)                  { midiEventType = type; }
    void setEventInput (const LV2_Atom_Sequence* seq)      { eventInput = seq; }
    virtual int32_t processEvents (LvzEvents*)             { return 0; }
    virtual float getSampleRate()                          { return sampleRate; }
    virtual int32_t getNumInputs()                         { return numInputs; }
    virtual int32_t getNumOutputs()                        { return numOutputs; }
    virtual int32_t getNumParameters()                     { return numParams; }
    virtual int32_t getNumPrograms()                       { return numPrograms; }
    virtual void getParameterName (int32_t, char*) = 0;
    virtual void getParameterDisplay (int32_t, char* text) { *text = 0; }
    virtual void getParameterLabel (int32_t, char* text)   { *text = 0; }
    virtual bool getProductString (char*) = 0;
    virtual void getProgramName (char* name)               { *name = 0; }
    virtual int32_t canDo (const char*)                    { return 0; }
    virtual bool canHostDo (const char*)                   { return false; }
    virtual void canMono() {}
    virtual void canProcessReplacing() {}
    virtual void isSynth() {}
    virtual void wantEvents() {}
    virtual void setBlockSize (int32_t) {}
    virtual void setNumInputs (int32_t n)                  { numInputs = n; }
    virtual void setNumOutputs (int32_t n)                 { numOutputs = n; }
    virtual void setSampleRate (float rate)                { sampleRate = rate; }
    virtual void setProgram (int32_t program)              { curProgram = program; }
    virtual void setURI (const char*) {}
    virtual void setUniqueID (const char*) {}
    virtual void suspend() {}
    virtual void resume() {}
    virtual void beginEdit (int32_t) {}
    virtual void endEdit (int32_t) {}
    virtual long dispatcher (long, long, long, void*, float) { return 0; }

protected:
    const LV2_Atom_Sequence* eventInput = nullptr;
    LV2_URID midiEventType = 1;
    float sampleRate = 48000.0f;
    int32_t curProgram = 0, numInputs = 0, numOutputs = 0, numParams = 0, numPrograms = 0;
};
