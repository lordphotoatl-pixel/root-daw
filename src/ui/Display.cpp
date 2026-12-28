#include "Visuals.h"

namespace root
{

void drawGlow (juce::Graphics& g, const juce::Path& path, juce::Colour colour, float thickness)
{
    for (const auto& [width, alpha] : { std::pair (thickness * 5.0f, 0.07f), std::pair (thickness * 2.8f, 0.14f), std::pair (thickness, 1.0f) })
    {
        g.setColour (colour.withMultipliedAlpha (alpha));
        g.strokePath (path, juce::PathStrokeType (width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    }
}

juce::String noteName (int pitch)    { return juce::MidiMessage::getMidiNoteName (pitch, true, true, 4); }

static void paintGlass (juce::Graphics& g, juce::Rectangle<float> area)
{
    glass::draw (g, area, juce::jmin (14.0f, area.getHeight() * 0.3f), glass::Piece::well);
}

/** The last few seconds of a few numbers. */
template <size_t Lines>
struct History
{
    static constexpr int kLength = 96;
    std::array<std::array<float, kLength>, Lines> values {};
    int at = 0;

    void push (const std::array<float, Lines>& next)
    {
        for (size_t i = 0; i < Lines; ++i)
            values[i][(size_t) at] = next[i];
        at = (at + 1) % kLength;
    }
    float get (size_t line, int index) const    { return values[line][(size_t) ((at + index) % kLength)]; }
};

//==============================================================================
/** Pitch over time: what was sung, faint, and what comes out, bright. With harmonies, every singer gets a line. */
class PitchDisplay : public DeviceDisplay
{
public:
    PitchDisplay (const ModuleStyle& s, bool harmony) : style (s), voices (harmony)    {}

    void tick (const std::array<float, 6>& shown, bool on) override
    {
        std::array<float, 5> next {};
        for (size_t i = 0; i < 5; ++i)
            next[i] = on ? shown[i] : 0.0f;
        const float sung = next[voices ? 0 : 1];
        const bool quiet = sung <= 0.0f;
        silence = quiet ? silence + 1 : 0;
        if (silence > History<5>::kLength)
            return;   // nothing left to scroll
        history.push (next);
        if (! quiet)
        {
            last = sung;
            const float span = kSpan (voices);
            if (centre <= 0.0f || std::abs (sung - centre) > span)
                centre = sung;
            centre += (std::abs (sung - centre) > span * 0.3f ? 0.12f : 0.01f) * (sung - centre);
        }
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        paintGlass (g, area);
        g.reduceClipRegion (getLocalBounds().reduced (3));
        const float span = kSpan (voices), row = area.getHeight() / (2.0f * span);
        const auto yFor = [&] (float note) { return area.getCentreY() - (note - centre) * row; };
        if (centre > 0.0f)
        {
            g.setFont (font (11.0f));
            for (int note = (int) std::ceil (centre - span); note <= (int) std::floor (centre + span); ++note)
            {
                g.setColour (style.ink.withAlpha (note % 12 == 0 ? 0.22f : 0.09f));
                g.fillRect (area.getX(), yFor ((float) note), area.getWidth(), 1.0f);
                if (row > 10.0f || note % 12 == 0)
                {
                    g.setColour (style.ink.withAlpha (0.4f));
                    g.drawText (noteName (note), juce::Rectangle<float> (4.0f, yFor ((float) note) - 6.0f, 30.0f, 12.0f), juce::Justification::centredLeft, false);
                }
            }
        }
        const auto trace = [&] (size_t line)
        {
            juce::Path path;
            float before = 0.0f;
            for (int i = 0; i < History<5>::kLength; ++i)
            {
                const float note = history.get (line, i), x = area.getWidth() * (float) i / (History<5>::kLength - 1);
                if (note > 0.0f && before > 0.0f && std::abs (note - before) < 4.0f)
                    path.lineTo (x, yFor (note));
                else if (note > 0.0f)
                    path.startNewSubPath (x, yFor (note));
                before = note;
            }
            return path;
        };
        if (voices)
        {
            for (size_t v = 4; v >= 1; --v)
                drawGlow (g, trace (v), style.accent.withRotatedHue (0.05f * (float) v).withAlpha (0.75f), 1.3f);
            drawGlow (g, trace (0), juce::Colours::white, 1.8f);
        }
        else
        {
            g.setColour (style.ink.withAlpha (0.4f));
            g.strokePath (trace (0), juce::PathStrokeType (1.2f));
            drawGlow (g, trace (1), style.accent, 1.8f);
        }

        const bool singing = silence < 8 && last > 0.0f;
        const int note = juce::roundToInt (last), cents = juce::roundToInt ((last - (float) note) * 100.0f);
        const bool small = area.getHeight() < 80.0f;
        g.setFont (font (small ? 13.0f : 20.0f, Weight::semibold));
        g.setColour (singing ? juce::Colours::white : style.ink.withAlpha (0.35f));
        const auto corner = area.reduced (8.0f, 5.0f);
        g.drawText (singing ? noteName (note) : juce::String (juce::CharPointer_UTF8 ("\xe2\x80\x93")), corner.withHeight (20.0f), juce::Justification::topRight, false);
        if (singing && ! voices && ! small)
        {
            g.setFont (font (12.0f));
            g.setColour (style.ink.withAlpha (0.7f));
            g.drawText ((cents > 0 ? "+" : "") + juce::String (cents) + " cents", corner.withTrimmedTop (20.0f).withHeight (14.0f), juce::Justification::topRight, false);
        }
    }

private:
    static float kSpan (bool many)    { return many ? 11.0f : 4.0f; }
    const ModuleStyle style;
    const bool voices;
    History<5> history;
    float centre = 0.0f, last = 0.0f;
    int silence = 1000;
};

//==============================================================================
/** How far the compressor, the de-esser and the gate are turning the voice down, hanging from the top. */
class ReductionDisplay : public DeviceDisplay
{
public:
    /** With parts, for a channel strip whose compressor, de-esser and gate each turn it down. */
    ReductionDisplay (const ModuleStyle& s, bool withParts) : style (s), parts (withParts)    {}

    void tick (const std::array<float, 6>& shown, bool on) override
    {
        std::array<float, 3> next {};
        for (size_t i = 0; i < 3; ++i)
            next[i] = on ? juce::jmin (0.0f, shown[i]) : 0.0f;
        idle = std::any_of (next.begin(), next.end(), [] (float x) { return x < -0.05f; }) ? 0 : idle + 1;
        if (idle > History<3>::kLength)
            return;
        history.push (next);
        for (size_t i = 0; i < 3; ++i)
            held[i] = juce::jmin (next[i], held[i] * 0.9f);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        paintGlass (g, area);
        g.reduceClipRegion (getLocalBounds().reduced (3));
        const auto yFor = [&] (float db) { return 2.0f + std::sqrt (juce::jlimit (0.0f, 1.0f, -db / 24.0f)) * (area.getHeight() - 24.0f); };
        g.setFont (font (11.0f));
        for (const int db : { 3, 6, 12, 24 })
        {
            if (area.getHeight() < 80.0f && db != 6)
                continue;
            g.setColour (style.ink.withAlpha (0.09f));
            g.fillRect (0.0f, yFor ((float) -db), area.getWidth(), 1.0f);
            g.setColour (style.ink.withAlpha (0.4f));
            g.drawText (juce::String (-db), juce::Rectangle<float> (4.0f, yFor ((float) -db) - 12.0f, 24.0f, 12.0f), juce::Justification::centredLeft, false);
        }
        const std::array<juce::Colour, 3> colours { style.accent, juce::Colour (0xffb99cff), style.ink.withAlpha (0.45f) };
        for (const size_t line : { (size_t) 2, (size_t) 0, (size_t) 1 })
        {
            if (line != 0 && ! parts)
                continue;
            juce::Path path;
            for (int i = 0; i < History<3>::kLength; ++i)
            {
                const juce::Point<float> point (area.getWidth() * (float) i / (History<3>::kLength - 1), yFor (history.get (line, i)));
                if (i == 0) path.startNewSubPath (point); else path.lineTo (point);
            }
            auto fill = path;
            fill.lineTo (area.getWidth(), 0.0f);
            fill.lineTo (0.0f, 0.0f);
            fill.closeSubPath();
            g.setColour (colours[line].withMultipliedAlpha (0.14f));
            g.fillPath (fill);
            drawGlow (g, path, colours[line], 1.4f);
        }
        auto row = area.reduced (6.0f, 3.0f).removeFromBottom (16.0f);
        const float width = row.getWidth() / 3.0f;
        g.setFont (font (12.0f, Weight::medium));
        if (! parts)
        {
            g.setColour (colours[0]);
            g.drawText ("Turned down " + juce::String (juce::jmax (0.0f, -held[0]) + 0.0f, 1) + " dB", row, juce::Justification::centred, false);
            return;
        }
        for (const auto& [line, name] : { std::pair ((size_t) 0, "Comp"), std::pair ((size_t) 1, "Ess"), std::pair ((size_t) 2, "Gate") })
        {
            g.setColour (colours[line].withAlpha (1.0f));
            g.drawText (juce::String (name) + " " + juce::String (juce::roundToInt (held[line])), row.removeFromLeft (width), juce::Justification::centred, false);
        }
    }

private:
    const ModuleStyle style;
    const bool parts;
    History<3> history;
    std::array<float, 3> held {};
    int idle = 1000;
};

//==============================================================================
/** Rings spreading out over dark water: one for every echo, and a haze for the room. */
class SpaceDisplay : public DeviceDisplay
{
public:
    explicit SpaceDisplay (const ModuleStyle& s) : style (s)    {}

    void tick (const std::array<float, 6>& shown, bool on) override
    {
        const float echo = on ? shown[0] : 0.0f, room = on ? shown[1] : 0.0f;
        slow += 0.25f * (echo - slow);
        if (echo > 0.004f && echo > slow * 1.12f && sinceRing > 3)
        {
            rings[(size_t) next] = { 0.0f, juce::jlimit (0.15f, 1.0f, std::sqrt (echo) * 1.6f), side };
            next = (next + 1) % (int) rings.size();
            side = -side;
            sinceRing = 0;
        }
        ++sinceRing;
        const float target = juce::jlimit (0.0f, 1.0f, std::sqrt (juce::jmax (0.0f, room)) * 1.5f);
        haze += (target > haze ? 0.5f : 0.08f) * (target - haze);
        bool alive = haze > 0.004f;
        for (auto& ring : rings)
            if (ring.level > 0.0f)
            {
                ring.age += 1.0f / 30.0f;
                if (ring.age > 2.4f)
                    ring.level = 0.0f;
                alive = true;
            }
        if (alive || std::exchange (wasAlive, alive))
            repaint();
        wasAlive = alive;
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        paintGlass (g, area);
        g.reduceClipRegion (getLocalBounds().reduced (3));
        const auto centre = area.getCentre();
        const float size = area.getWidth() * 0.62f;
        if (haze > 0.004f)
            for (int i = 0; i < 3; ++i)
            {
                const auto middle = centre.translated ((float) (i - 1) * size * 0.45f, (i == 1 ? -0.08f : 0.1f) * size);
                g.setGradientFill (juce::ColourGradient (style.accent.withRotatedHue (0.06f * (float) (i - 1)).withAlpha (haze * 0.34f), middle, style.accent.withAlpha (0.0f), middle.translated (size * (0.5f + 0.25f * haze), 0.0f), true));
                g.fillRect (area);
            }
        for (const auto& ring : rings)
        {
            if (ring.level <= 0.0f)
                continue;
            const float radius = size * (0.06f + 0.42f * std::sqrt (ring.age)), alpha = ring.level * std::pow (1.0f - ring.age / 2.4f, 1.6f);
            juce::Path path;
            path.addEllipse (juce::Rectangle<float> (radius * 2.0f, radius * 1.15f).withCentre (centre.translated (ring.side * size * 0.2f, 0.0f)));
            drawGlow (g, path, style.accent.brighter (0.4f).withAlpha (alpha), 1.4f);
        }
        g.setColour (style.accent.brighter (0.6f).withAlpha (0.35f + 0.5f * haze));
        g.fillEllipse (juce::Rectangle<float> (4.0f, 4.0f).withCentre (centre));
    }

private:
    struct Ring { float age = 0.0f, level = 0.0f, side = 0.0f; };
    const ModuleStyle style;
    std::array<Ring, 14> rings {};
    int next = 0, sinceRing = 100;
    float slow = 0.0f, haze = 0.0f, side = 1.0f;
    bool wasAlive = false;
};

//==============================================================================
/** A note name and a needle that stands up straight when the string is in tune. */
class TunerDisplay : public DeviceDisplay
{
public:
    explicit TunerDisplay (const ModuleStyle& s) : style (s)    {}
    int getPreferredWidth() const override    { return 210; }

    void tick (const std::array<float, 6>& shown, bool on) override
    {
        const float now = on ? shown[0] : 0.0f;
        quiet = now > 0.0f ? 0 : quiet + 1;
        if (now > 0.0f)
        {
            pitch = juce::roundToInt (now);
            cents = (now - (float) pitch) * 100.0f;
        }
        else if (quiet > 40)
            return;
        needle += 0.35f * ((quiet > 20 ? -50.0f : cents) - needle);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        auto area = getLocalBounds().toFloat();
        paintGlass (g, area);
        g.reduceClipRegion (getLocalBounds().reduced (3));
        const bool lit = quiet < 20 && pitch > 0, good = lit && std::abs (cents) < 4.0f;
        const auto colour = good ? Colours::play : juce::Colour (0xffe8b04a);
        const auto pivot = juce::Point<float> (area.getCentreX(), area.getY() + area.getHeight() * 0.95f);
        const float reach = juce::jmin (area.getHeight() * 0.82f, area.getWidth() * 0.6f);
        const auto along = [&] (float c, float r) { return pivot.getPointOnCircumference (r, c / 50.0f * 0.85f); };
        for (int c = -50; c <= 50; c += 5)
        {
            const bool main = c % 25 == 0;
            g.setColour (style.ink.withAlpha (c == 0 ? 0.9f : main ? 0.55f : 0.25f));
            g.drawLine ({ along ((float) c, reach), along ((float) c, reach - (main ? 10.0f : 6.0f)) }, main ? 1.6f : 1.0f);
        }
        juce::Path hand;
        hand.startNewSubPath (along (needle, reach * 0.55f));
        hand.lineTo (along (needle, reach - 3.0f));
        drawGlow (g, hand, colour.withAlpha (lit ? 1.0f : 0.25f), 2.0f);
        g.setColour (lit ? colour : style.ink.withAlpha (0.3f));
        g.setFont (font (34.0f, Weight::semibold));
        g.drawText (pitch > 0 ? noteName (pitch) : juce::String ("-"), area.withTop (area.getBottom() - reach * 0.55f - 4.0f), juce::Justification::centred, false);
        g.setFont (font (12.5f, Weight::medium));
        g.setColour (style.ink.withAlpha (lit ? 0.8f : 0.35f));
        const auto text = ! lit ? juce::String ("Play one string") : good ? juce::String ("In tune") : juce::String (std::abs (juce::roundToInt (cents))) + (cents < 0.0f ? " cents flat" : " cents sharp");
        g.drawText (text, area.removeFromBottom (18.0f), juce::Justification::centred, false);
    }

private:
    const ModuleStyle style;
    int pitch = 0, quiet = 1000;
    float cents = 0.0f, needle = -50.0f;
};

//==============================================================================
/** The way out to real gear and back: a cable that lights up while something comes back. */
class HardwareDisplay : public DeviceDisplay
{
public:
    explicit HardwareDisplay (const ModuleStyle& s) : style (s)    {}
    void tick (const std::array<float, 6>& shown, bool on) override
    {
        const bool now = on && shown[0] > 0.5f;
        if (std::exchange (connected, now) != now)
            repaint();
    }
    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        paintGlass (g, area);
        const float y = area.getHeight() * 0.42f, inset = juce::jmin (90.0f, area.getWidth() * 0.18f);
        const juce::Point<float> from (inset, y), to (area.getWidth() - inset, y);
        const auto box = juce::Rectangle<float> (juce::jmin (150.0f, area.getWidth() * 0.34f), juce::jmin (54.0f, area.getHeight() * 0.42f)).withCentre ({ area.getCentreX(), y });
        const auto colour = connected ? style.accent : style.ink.withAlpha (0.25f);
        for (const auto& [a, b] : { std::pair (from, juce::Point<float> (box.getX(), y)), std::pair (juce::Point<float> (box.getRight(), y), to) })
        {
            juce::Path cable;
            cable.startNewSubPath (a);
            cable.cubicTo (a.translated ((b.x - a.x) * 0.3f, area.getHeight() * 0.2f), b.translated ((a.x - b.x) * 0.3f, area.getHeight() * 0.2f), b);
            drawGlow (g, cable, colour, 2.5f);
        }
        for (const auto& jack : { from, to })
            glass::drawLight (g, jack, 15.0f, style.accent, connected ? 1.0f : 0.1f);
        glass::draw (g, box, 12.0f, glass::Piece::card, juce::Colours::white, 0.12f);
        g.setColour (Colours::text);
        g.setFont (font (14.0f, Weight::semibold));
        g.drawText ("Your gear", box, juce::Justification::centred, true);
        g.setFont (font (13.0f));
        g.setColour (connected ? Colours::text.withAlpha (0.8f) : Colours::muted);
        if (area.getHeight() > 70.0f)
            g.drawText (connected ? "Connected" : "No sound comes in on that channel, so the track goes by untouched", area.withTop (area.getBottom() - 26.0f).reduced (10.0f, 2.0f), juce::Justification::centred, true);
    }

private:
    const ModuleStyle style;
    bool connected = false;
};

//==============================================================================
std::unique_ptr<DeviceDisplay> makeDisplay (const DeviceInfo& info, const ModuleStyle& style, std::function<DeviceNodePtr()> source)
{
    const auto& name = info.display;
    if (name == "pitch")      return std::make_unique<PitchDisplay> (style, false);
    if (name == "voices")     return std::make_unique<PitchDisplay> (style, true);
    if (name == "reduction")  return std::make_unique<ReductionDisplay> (style, info.module == "echo");
    if (name == "hardware")   return std::make_unique<HardwareDisplay> (style);
    if (name == "tuner")      return std::make_unique<TunerDisplay> (style);
    if (name == "space")      return std::make_unique<SpaceDisplay> (style);
    return makeLiveDisplay (info, style, std::move (source));
}

} // namespace root
