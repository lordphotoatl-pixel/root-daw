#pragma once

#include <juce_core/juce_core.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace root
{

/** Something on a track that can be turned: its volume, its pan, how much it sends to a group, or a knob on one of its machines. */
struct Control
{
    enum class Kind { volume, pan, send, device };
    Kind kind = Kind::volume;
    int id = 0;              // the group a send goes to, or the device
    int index = 0;           // which of the device's knobs

    static Control volume()                             { return {}; }
    static Control pan()                                { return { Kind::pan, 0, 0 }; }
    static Control send (int group)                     { return { Kind::send, group, 0 }; }
    static Control device (int deviceId, int knob)      { return { Kind::device, deviceId, knob }; }
    bool operator== (const Control&) const = default;

    /** Volumes are in decibels, pan runs from -1 to 1, and knobs from 0 to 1. */
    juce::Range<float> getRange() const
    {
        return kind == Kind::pan ? juce::Range<float> (-1.0f, 1.0f) : kind == Kind::device ? juce::Range<float> (0.0f, 1.0f) : juce::Range<float> (kSilentDb, 6.0f);
    }
    bool isVolume() const                               { return kind == Kind::volume || kind == Kind::send; }

    static constexpr float kSilentDb = -60.0f;          // the bottom of a fader is off altogether
    static float gainOf (float db)                      { return db <= kSilentDb ? 0.0f : std::pow (10.0f, db * 0.05f); }
};

struct AutoPoint
{
    double time = 0.0;       // seconds
    float value = 0.0f;
    bool operator== (const AutoPoint&) const = default;
};

/** How one control moves along the song: straight lines between points. */
struct AutoLane
{
    Control control;
    bool on = true;                     // off: the control stays where it was put by hand
    std::vector<AutoPoint> points;      // in order of time

    bool isActive() const               { return on && ! points.empty(); }
    float at (double time, bool steps = false) const
    {
        const auto next = std::upper_bound (points.begin(), points.end(), time, [] (double t, const AutoPoint& p) { return t < p.time; });
        if (next == points.begin())
            return points.empty() ? 0.0f : points.front().value;
        const auto& before = *(next - 1);
        if (next == points.end() || steps)
            return before.value;
        return before.value + (next->value - before.value) * (float) ((time - before.time) / (next->time - before.time));
    }

    /** Puts a point at a time, in place of one that's there already. Returns its index. */
    size_t put (double time, float value)
    {
        const auto place = std::lower_bound (points.begin(), points.end(), time - 1.0e-6, [] (const AutoPoint& p, double t) { return p.time < t; });
        if (place != points.end() && place->time <= time + 1.0e-6)
        {
            place->value = value;
            return (size_t) (place - points.begin());
        }
        const auto added = points.insert (place, { time, value });
        return (size_t) (added - points.begin());
    }

    void erase (double from, double to)
    {
        std::erase_if (points, [=] (const AutoPoint& p) { return p.time > from && p.time < to; });
    }

    /** Drops points between two times that hardly change the line, so a recorded move leaves only a handful. */
    void simplify (double from, double to, bool steps);
};

} // namespace root
