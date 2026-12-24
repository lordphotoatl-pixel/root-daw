// What the Guitarix circuits in dsp/ need around them, cut down from Guitarix's gx_plugin.h, gx_pluginlv2.h, gx_faust_support.h
// and gx_resampler.h (GPL 2 or later) for Root.
#pragma once
#include "../zeroed.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include "zita/resampler.h"

#ifndef M_PI
 #define M_PI 3.14159265358979323846
#endif
#ifndef M_LN10
 #define M_LN10 2.30258509299404568402
#endif
#ifndef __rt_func
 #define __rt_func
#endif
#define FAUSTFLOAT float
#define N_(String) (String)
#define NC_(Context, String) (String)

struct PluginDef;
struct PluginLV2;
struct UiBuilder;
struct value_pair { const char *value_id; const char *value_label; };

struct ParamReg
{
    PluginDef *plugin;
    float *(*registerFloatVar) (const char* id, const char* name, const char* tp, const char* tooltip, float* var, float val, float low, float up, float step, const value_pair* values);
    int *(*registerIntVar) (const char* id, const char* name, const char* tp, const char* tooltip, int* var, int val, int low, int up, const value_pair* values);
    bool *(*registerBoolVar) (const char* id, const char* name, const char* tp, const char* tooltip, bool* var, bool val);
};

#define PLUGINDEF_VERSION 0x0700
#define PLUGINLV2_VERSION 0x0500
enum { PGN_STEREO = 1, PGN_PRE = 2, PGN_POST = 4, PGN_GUI = 8, PGN_POST_PRE = 16, PGN_ALTERNATIVE = 32, PGN_SNOOP = 64 };

struct PluginDef
{
public:
    ROOT_ZEROED

    int version; int flags;
    const char* id; const char* name; const char** groups; const char* description; const char* category; const char* shortname;
    void (*mono_audio) (int count, float *input, float *output, PluginDef *plugin);
    void (*stereo_audio) (int count, float *input1, float *input2, float *output1, float *output2, PluginDef *plugin);
    void (*set_samplerate) (unsigned int samplingFreq, PluginDef *plugin);
    int (*activate_plugin) (bool start, PluginDef *plugin);
    int (*register_params) (const ParamReg& reg);
    int (*load_ui) (const UiBuilder& builder, int format);
    void (*clear_state) (PluginDef *plugin);
    void (*delete_instance) (PluginDef *plugin);
};

struct PluginLV2
{
public:
    ROOT_ZEROED

    int version;
    const char* id; const char* name;
    void (*mono_audio) (int count, float *input, float *output, PluginLV2 *plugin);
    void (*stereo_audio) (int count, float *input1, float *input2, float *output1, float *output2, PluginLV2 *plugin);
    void (*set_samplerate) (uint32_t samplingFreq, PluginLV2 *plugin);
    int (*activate_plugin) (bool start, PluginLV2 *plugin);
    void (*connect_ports) (uint32_t port, void* data, PluginLV2 *plugin);
    void (*clear_state) (PluginLV2 *plugin);
    void (*delete_instance) (PluginLV2 *plugin);
};

namespace gx_resample
{
/** Runs a circuit at a fixed rate, whatever the song's is. Delays by 2 * 16 samples in all. */
class FixedRateResampler
{
public:
    int setup (int from, int to)
    {
        const int qual = 16;
        inputRate = from;
        outputRate = to;
        if (from == to) return 0;
        if (int ret = r_up.setup ((unsigned) from, (unsigned) to, 1, qual)) return ret;
        if (int ret = r_down.setup ((unsigned) to, (unsigned) from, 1, qual)) return ret;
        clear();
        return 0;
    }
    void clear()
    {
        if (inputRate == outputRate) return;
        r_up.reset();
        r_up.inp_count = (unsigned) r_up.inpsize() - 1;
        r_up.out_count = 1;
        r_up.inp_data = r_up.out_data = nullptr;
        r_up.process();
        r_down.reset();
        r_down.inp_count = (unsigned) r_down.inpsize() - 2;
        r_down.out_count = 1;
        r_down.inp_data = r_down.out_data = nullptr;
        r_down.process();
    }
    int up (int count, float *input, float *output)
    {
        if (inputRate == outputRate)
        {
            std::memcpy (output, input, (size_t) count * sizeof (float));
            r_down.out_count = (unsigned) count;
            return count;
        }
        r_up.inp_count = (unsigned) count;
        r_down.out_count = (unsigned) count + 1;   // +1 drains the input
        r_up.inp_data = input;
        const int m = max_out_count (count);
        r_up.out_count = (unsigned) m;
        r_up.out_data = output;
        r_up.process();
        r_down.inp_count = (unsigned) m - r_up.out_count;
        return (int) r_down.inp_count;
    }
    void down (float *input, float *output)
    {
        if (inputRate == outputRate)
        {
            std::memcpy (output, input, r_down.out_count * sizeof (float));
            return;
        }
        r_down.inp_data = input;
        r_down.out_data = output;
        r_down.process();
    }
    int max_out_count (int count) const    { return inputRate > outputRate ? count : (int) std::ceil (count * (double) outputRate / inputRate); }

private:
    Resampler r_up, r_down;
    int inputRate = 0, outputRate = 0;
};
}

constexpr int kGxBuffer = 1024;   // plenty for 32 samples at any rate, resampled

/** One circuit, and which way it's built. */
struct GxCircuit
{
    const char* key;
    PluginDef* (*makeDef)();
    PluginLV2* (*makeLv2)();
    bool resamples;
    struct Port { const char* name; float initial, low, high, step; };
    std::vector<Port> ports;      // only of the LV2 kind: the others tell their own
};
