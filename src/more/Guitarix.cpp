// Pedal and amp circuits from Guitarix and GxPlugins.lv2, GPL 2 or later. See third_party/guitarix.
#include "guitarix/gx.h"
#include "More.h"

#define GX_GROUP(name) std::vector<GxCircuit> gx_##name();
#include "guitarix/groups.inc"
#undef GX_GROUP

namespace root::more
{

namespace
{

const std::vector<GxCircuit>& circuits()
{
    static const auto all = []
    {
        std::vector<GxCircuit> list;
#define GX_GROUP(name) for (auto& c : gx_##name()) list.push_back (std::move (c));
#include "guitarix/groups.inc"
#undef GX_GROUP
        return list;
    }();
    return all;
}

struct Var
{
    float* number = nullptr;
    int* whole = nullptr;
    bool* on = nullptr;
    Knob knob;
};
thread_local std::vector<Var>* collecting = nullptr;

std::string lastPart (const char* id)
{
    const auto text = juce::String (id);
    return text.fromLastOccurrenceOf (".", false, false).toStdString();
}
void addVar (Var var, const char* id, const char* name, const char* type, float initial, float low, float high, float step, const value_pair* values)
{
    if (std::strchr (type, 'O') != nullptr)   // a meter
        return;
    var.knob.id = lastPart (id);
    var.knob.name = name != nullptr && *name != 0 ? name : var.knob.id;
    var.knob.initial = initial;
    var.knob.low = low;
    var.knob.high = high;
    var.knob.step = step;
    var.knob.log = std::strchr (type, 'L') != nullptr;
    if (*type == 'B')
        var.knob.choices = { "Off", "On" };
    else if (values != nullptr)
        for (; values->value_id != nullptr; ++values)
            var.knob.choices.push_back (values->value_label != nullptr ? values->value_label : values->value_id);
    collecting->push_back (var);
}
float* addFloat (const char* id, const char* name, const char* type, const char*, float* var, float value, float low, float high, float step, const value_pair* values)
{
    *var = value;
    addVar ({ var, nullptr, nullptr, {} }, id, name, type, value, low, high, step, values);
    return var;
}
int* addInt (const char* id, const char* name, const char* type, const char*, int* var, int value, int low, int high, const value_pair* values)
{
    *var = value;
    addVar ({ nullptr, var, nullptr, {} }, id, name, type, (float) value, (float) low, (float) high, 1.0f, values);
    return var;
}
bool* addBool (const char* id, const char* name, const char* type, const char*, bool* var, bool value)
{
    *var = value;
    addVar ({ nullptr, nullptr, var, {} }, id, name, type, value ? 1.0f : 0.0f, 0.0f, 1.0f, 1.0f, nullptr);
    collecting->back().knob.choices = { "Off", "On" };
    return var;
}

/** One channel, or both, of a circuit of either kind. */
class Unit
{
public:
    Unit (const GxCircuit& c, double rate)
    {
        if (c.makeDef != nullptr)
        {
            def = c.makeDef();
            collecting = &vars;
            if (def->register_params != nullptr)
                def->register_params ({ def, addFloat, addInt, addBool });
            collecting = nullptr;
            if (def->set_samplerate != nullptr)   def->set_samplerate ((unsigned) rate, def);
            if (def->activate_plugin != nullptr)  def->activate_plugin (true, def);
            stereo = def->stereo_audio != nullptr;
        }
        else
        {
            lv2 = c.makeLv2();
            ports.resize (c.ports.size());
            for (size_t i = 0; i < ports.size(); ++i)
            {
                ports[i] = c.ports[i].initial;
                lv2->connect_ports ((uint32_t) i, &ports[i], lv2);
                Var var;
                var.number = &ports[i];
                var.knob.id = var.knob.name = c.ports[i].name;
                var.knob.initial = c.ports[i].initial;
                var.knob.low = c.ports[i].low;
                var.knob.high = c.ports[i].high;
                var.knob.step = c.ports[i].step;
                vars.push_back (var);
            }
            if (lv2->set_samplerate != nullptr)   lv2->set_samplerate ((uint32_t) rate, lv2);
            if (lv2->activate_plugin != nullptr)  lv2->activate_plugin (true, lv2);
            stereo = lv2->stereo_audio != nullptr;
        }
    }
    ~Unit()
    {
        if (def != nullptr)
        {
            if (def->activate_plugin != nullptr) def->activate_plugin (false, def);
            def->delete_instance (def);
        }
        else
        {
            if (lv2->activate_plugin != nullptr) lv2->activate_plugin (false, lv2);
            lv2->delete_instance (lv2);
        }
    }
    void clear()
    {
        if (def != nullptr && def->clear_state != nullptr) def->clear_state (def);
        if (lv2 != nullptr && lv2->clear_state != nullptr) lv2->clear_state (lv2);
    }
    void set (int knob, float value)
    {
        if (! juce::isPositiveAndBelow (knob, (int) vars.size()))
            return;
        auto& var = vars[(size_t) knob];
        if (var.number != nullptr) *var.number = value;
        if (var.whole != nullptr)  *var.whole = juce::roundToInt (value);
        if (var.on != nullptr)     *var.on = value > 0.5f;
    }
    void run (float* in, float* out, int n)
    {
        if (def != nullptr) def->mono_audio (n, in, out, def);
        else                lv2->mono_audio (n, in, out, lv2);
    }
    void run (float* inL, float* inR, float* outL, float* outR, int n)
    {
        if (def != nullptr) def->stereo_audio (n, inL, inR, outL, outR, def);
        else                lv2->stereo_audio (n, inL, inR, outL, outR, lv2);
    }
    std::vector<Var> vars;
    bool stereo = false;

private:
    PluginDef* def = nullptr;
    PluginLV2* lv2 = nullptr;
    std::vector<float> ports;
};

struct GuitarixMachine : Machine
{
    GuitarixMachine (const GxCircuit& c, double rate) : left (c, rate), resamples (c.resamples && (int) rate != 96000)
    {
        if (! left.stereo)
            right = std::make_unique<Unit> (c, rate);
    }
    void reset() override
    {
        left.clear();
        if (right != nullptr) right->clear();
    }
    void set (int knob, float value) override
    {
        left.set (knob, value);
        if (right != nullptr) right->set (knob, value);
    }
    void process (float* l, float* r, int n) override
    {
        std::array<float, kMaxBlock + 8> inL {}, inR {}, outL {}, outR {};   // the resampler may write one more
        std::copy_n (l, n, inL.data());
        std::copy_n (r, n, inR.data());
        if (right == nullptr)
            left.run (inL.data(), inR.data(), outL.data(), outR.data(), n);
        else
        {
            left.run (inL.data(), outL.data(), n);
            right->run (inR.data(), outR.data(), n);
        }
        std::copy_n (outL.data(), n, l);
        std::copy_n (outR.data(), n, r);
    }
    int latency() const override    { return resamples ? 31 : 0; }
    std::vector<Knob> describe() override
    {
        std::vector<Knob> knobs;
        for (const auto& var : left.vars)
            knobs.push_back (var.knob);
        return knobs;
    }

    Unit left;
    std::unique_ptr<Unit> right;
    bool resamples;
};

} // namespace

std::unique_ptr<Machine> makeGuitarix (const juce::String& key, double rate)
{
    for (const auto& c : circuits())
        if (key == c.key)
            return std::make_unique<GuitarixMachine> (c, rate);
    return nullptr;
}

juce::StringArray getGuitarixKeys()
{
    juce::StringArray keys;
    for (const auto& c : circuits())
        keys.add (c.key);
    return keys;
}

} // namespace root::more
