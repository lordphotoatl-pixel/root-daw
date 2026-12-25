#include "Visuals.h"

namespace root
{

void Analyser::update (const float* samples, double rate, Curve& curve)
{
    std::copy_n (samples, kSize, work.begin());
    std::fill (work.begin() + kSize, work.end(), 0.0f);
    window.multiplyWithWindowingTable (work.data(), (size_t) kSize);
    fft.performFrequencyOnlyForwardTransform (work.data(), true);
    const auto binAt = [&] (float place) { return frequencyAt (place) * (float) kSize / (float) rate; };
    for (int i = 0; i < kPoints; ++i)
    {
        const float low = binAt (((float) i - 0.5f) / (kPoints - 1)), high = binAt (((float) i + 0.5f) / (kPoints - 1));
        float most = 0.0f;
        if (high - low < 1.5f)    // fewer bins than points down here: read between them
        {
            const float bin = juce::jlimit (0.0f, kSize / 2.0f - 1.0f, (low + high) * 0.5f), part = bin - std::floor (bin);
            most = work[(size_t) bin] * (1.0f - part) + work[(size_t) bin + 1] * part;
        }
        else
            for (int bin = (int) low; bin <= juce::jmin ((int) high, kSize / 2); ++bin)
                most = juce::jmax (most, work[(size_t) bin]);
        // A gentle tilt, because music has less at the top and would look empty there.
        const float db = juce::Decibels::gainToDecibels (most * 4.0f / kSize, -120.0f) + 3.0f * (float) std::log2 (frequencyAt ((float) i / (kPoints - 1)) / 1000.0f);
        const float now = juce::jlimit (0.0f, 1.0f, (db + 72.0f) / 72.0f);
        curve[(size_t) i] += (now > curve[(size_t) i] ? 0.6f : 0.16f) * (now - curve[(size_t) i]);
    }
}

void paintFrequencies (juce::Graphics& g, juce::Rectangle<float> area, bool withNumbers)
{
    g.setFont (font (11.0f));
    for (const auto& [frequency, name] : { std::pair (50.0f, "50"), std::pair (100.0f, "100"), std::pair (200.0f, "200"), std::pair (500.0f, "500"), std::pair (1000.0f, "1k"),
                                           std::pair (2000.0f, "2k"), std::pair (5000.0f, "5k"), std::pair (10000.0f, "10k") })
    {
        const float x = area.getX() + area.getWidth() * Analyser::placeOf (frequency);
        g.setColour (juce::Colours::white.withAlpha (0.07f));
        g.fillRect (x, area.getY(), 1.0f, area.getHeight());
        if (withNumbers && (area.getWidth() > 360.0f || frequency == 100.0f || frequency == 1000.0f || frequency == 10000.0f))
        {
            g.setColour (Colours::faint);
            g.drawText (name, juce::Rectangle<float> (x + 3.0f, area.getBottom() - 15.0f, 30.0f, 13.0f), juce::Justification::centredLeft, false);
        }
    }
    for (int i = 1; i < 4; ++i)
    {
        g.setColour (juce::Colours::white.withAlpha (0.05f));
        g.fillRect (area.getX(), area.getY() + area.getHeight() * (float) i / 4.0f, area.getWidth(), 1.0f);
    }
}

void paintCurve (juce::Graphics& g, const Analyser::Curve& curve, juce::Rectangle<float> area, juce::Colour colour, bool filled)
{
    juce::Path line;
    juce::Point<float> before;
    for (int i = 0; i < Analyser::kPoints; ++i)
    {
        const juce::Point<float> point (area.getX() + area.getWidth() * (float) i / (Analyser::kPoints - 1), area.getBottom() - 1.0f - (area.getHeight() - 6.0f) * curve[(size_t) i]);
        if (i == 0)
            line.startNewSubPath (point);
        else
            line.quadraticTo (before, (before + point) * 0.5f);
        before = point;
    }
    line.lineTo (before);
    if (filled)
    {
        auto under = line;
        under.lineTo (area.getBottomRight());
        under.lineTo (area.getBottomLeft());
        under.closeSubPath();
        g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.55f), 0.0f, area.getY(), colour.withAlpha (0.03f), 0.0f, area.getBottom(), false));
        g.fillPath (under);
        glass::drawGlow (g, line, colour.interpolatedWith (juce::Colours::white, 0.45f), 1.6f);
    }
    else
    {
        g.setColour (colour);
        g.strokePath (line, juce::PathStrokeType (1.1f));
    }
}

//==============================================================================
SpectrumView::SpectrumView (Context context) : c (context)
{
    setInterceptsMouseClicks (false, false);
    startTimerHz (30);
}

void SpectrumView::timerCallback()
{
    if (! isShowing())
        return;
    std::array<float, Analyser::kSize> left, right;
    const auto now = c.session.getScope().read (left.data(), right.data(), Analyser::kSize);
    if (std::exchange (seen, now) == now)
        left.fill (0.0f), right.fill (0.0f);
    for (size_t i = 0; i < left.size(); ++i)
        left[i] = 0.5f * (left[i] + right[i]);
    still = std::all_of (left.begin(), left.end(), [] (float x) { return std::abs (x) < 1.0e-5f; }) ? still + 1 : 0;
    if (still > 90)
        return;
    analyser.update (left.data(), c.engine.getSampleRate(), curve);
    for (size_t i = 0; i < held.size(); ++i)
        held[i] = juce::jmax (curve[i], held[i] - 0.004f);
    repaint();
}

void SpectrumView::paint (juce::Graphics& g)
{
    auto area = getLocalBounds().toFloat();
    glass::draw (g, area, 12.0f, glass::Piece::well);
    area.reduce (3.0f, 3.0f);
    g.reduceClipRegion (area.getSmallestIntegerContainer());
    paintFrequencies (g, area, true);
    paintCurve (g, held, area, accent().withAlpha (0.35f), false);
    paintCurve (g, curve, area, accent(), true);
}

//==============================================================================
Liquid::Liquid (Context context) : c (context)
{
    setInterceptsMouseClicks (false, false);
    startTimerHz (30);
}

void Liquid::timerCallback()
{
    if (! isShowing())
        return;
    const bool master = c.view.selectedTrack == Project::kMaster;
    const auto levels = master ? c.session.getMasterLevels() : c.session.getLevels (c.view.selectedTrack);
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    float now = juce::jmax (levels.left, levels.right);
    if (track != nullptr && track->armed)
        now = juce::jmax (now, levels.input);
    now = juce::jlimit (0.0f, 1.0f, (juce::Decibels::gainToDecibels (now, -54.0f) + 54.0f) / 54.0f);
    level += (now > level ? 0.7f : 0.14f) * (now - level);
    past[(size_t) at] = level;
    at = (at + 1) % (int) past.size();
    still = level < 0.004f ? still + 1 : 0;
    if (still > (int) past.size() || ! glass::isLively())
    {
        if (still == (int) past.size() + 1)
            repaint();
        return;
    }
    time += 1.0 / 30.0;
    repaint();
}

void Liquid::paint (juce::Graphics& g)
{
    const auto area = getLocalBounds().toFloat();
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    const auto colour = track != nullptr ? juce::Colour (track->colour).withMultipliedBrightness (1.2f) : accent();
    const float scale = 1.25f;
    juce::Image behind (juce::Image::ARGB, juce::jmax (2, (int) (area.getWidth() * scale)), juce::jmax (2, (int) (area.getHeight() * scale)), true, juce::SoftwareImageType());
    {
        juce::Graphics under (behind);
        under.addTransform (juce::AffineTransform::scale (scale));
        const auto& look = lookOf (currentApp());
        under.setGradientFill (juce::ColourGradient (look.dark, 0.0f, 0.0f, look.darkest, 0.0f, area.getHeight(), false));
        under.fillAll();
        under.setGradientFill (juce::ColourGradient (colour.withAlpha (0.55f), area.getWidth() * 0.35f, area.getHeight() * 1.1f, colour.withAlpha (0.0f), area.getWidth() * 0.35f, -area.getHeight() * 0.2f, true));
        under.fillAll();
        for (int line = 0; line < 3; ++line)    // the light that the drops bend
        {
            juce::Path wave;
            const int count = (int) past.size();
            for (int i = 0; i < count; ++i)
            {
                const float x = area.getWidth() * (float) i / (float) (count - 1), size = past[(size_t) ((at + i) % count)];
                const float y = area.getHeight() * (0.5f + 0.13f * (float) (line - 1)) + std::sin ((float) i * 0.42f + (float) time * (1.6f + 0.5f * (float) line) + (float) line) * area.getHeight() * (0.04f + 0.30f * size);
                if (i == 0) wave.startNewSubPath (x, y); else wave.lineTo (x, y);
            }
            glass::drawGlow (under, wave, colour.interpolatedWith (juce::Colours::white, 0.3f * (float) line).withAlpha (0.85f), 1.4f);
        }
    }
    juce::Path shape;
    shape.addRoundedRectangle (area, 12.0f);
    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (shape);
        g.drawImageTransformed (behind, juce::AffineTransform::scale (1.0f / scale));
        if (glass::isLively())
        {
            std::vector<glass::Drop> drops;
            const float height = area.getHeight();
            for (int i = 0; i < 7; ++i)
            {
                const float size = past[(size_t) ((at + (int) past.size() - 1 - std::abs (i - 3) * 3) % (int) past.size())];
                const float x = area.getWidth() * (0.12f + 0.76f * (float) i / 6.0f) + std::sin ((float) time * 0.7f + (float) i * 1.9f) * 5.0f;
                const float y = height * 0.5f + std::sin ((float) time * (0.9f + 0.13f * (float) i) + (float) i * 2.4f) * height * (0.06f + 0.18f * size);
                drops.push_back ({ { x, y }, height * (0.075f + 0.03f * (float) (i % 3) + 0.20f * size) });
            }
            g.drawImageTransformed (glass::bendThroughDrops (behind, drops, height * 0.22f, scale, colour, 0.06f), juce::AffineTransform::scale (1.0f / scale));
        }
    }
    glass::draw (g, area, 12.0f, glass::Piece::well, juce::Colours::white, 0.0f);
}

//==============================================================================
/** Reads what goes into a machine and what comes out of it. */
class LiveDisplay : public DeviceDisplay
{
public:
    LiveDisplay (const ModuleStyle& s, std::function<DeviceNodePtr()> from) : style (s), source (std::move (from))    {}

    void tick (const std::array<float, 6>&, bool on) override
    {
        const auto node = source();
        const auto now = node != nullptr ? node->scope.read (in.data(), out.data(), (int) in.size()) : seen;
        const bool fresh = std::exchange (seen, now) != now;
        if (node != nullptr)
            rate = node->rate;
        if (! fresh)
            in.fill (0.0f), out.fill (0.0f);
        const auto loud = [] (const auto& all) { return std::any_of (all.begin(), all.end(), [] (float x) { return std::abs (x) > 2.0e-5f; }); };
        still = loud (in) || loud (out) ? 0 : still + 1;
        if (still > 110)
            return;
        lit = on;
        update();
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        glass::draw (g, area, juce::jmin (14.0f, area.getHeight() * 0.3f), glass::Piece::well);
        const auto inside = area.reduced (3.0f);
        g.reduceClipRegion (inside.getSmallestIntegerContainer());
        draw (g, inside, area.getHeight() > 100.0f);
    }

protected:
    static constexpr int kFrames = Analyser::kSize;
    virtual void update() {}
    virtual void draw (juce::Graphics&, juce::Rectangle<float>, bool big) = 0;
    juce::Colour colour() const    { return lit ? style.accent : style.accent.withMultipliedSaturation (0.3f).withMultipliedAlpha (0.5f); }

    const ModuleStyle style;
    std::array<float, kFrames> in {}, out {};
    bool lit = true;
    double rate = 48000.0;

private:
    std::function<DeviceNodePtr()> source;
    unsigned seen = 0;
    int still = 0;
};

/** The wave itself, held still: what went in, faint, and what came out. */
class WaveDisplay : public LiveDisplay
{
    using LiveDisplay::LiveDisplay;
    void draw (juce::Graphics& g, juce::Rectangle<float> area, bool big) override
    {
        g.setColour (juce::Colours::white.withAlpha (0.08f));
        g.fillRect (area.getX(), area.getCentreY(), area.getWidth(), 1.0f);
        for (int i = 1; big && i < 8; ++i)
            g.fillRect (area.getX() + area.getWidth() * (float) i / 8.0f, area.getY(), 1.0f, area.getHeight());
        const int length = big ? 1200 : 640;
        int start = 0;
        for (int n = 1; n < kFrames - length; ++n)   // from where it goes up through zero, so it stands still
            if (out[(size_t) n - 1] <= 0.0f && out[(size_t) n] > 0.0f)
            {
                start = n;
                break;
            }
        float most = 0.05f;
        for (int n = 0; n < length; ++n)
            most = juce::jmax (most, std::abs (out[(size_t) (start + n)]));
        size += 0.2f * (0.92f / most - size);
        const auto trace = [&] (const auto& wave)
        {
            juce::Path path;
            const int points = juce::jmax (2, juce::jmin (length, (int) (area.getWidth() * 0.75f)));
            for (int i = 0; i < points; ++i)
            {
                const float value = wave[(size_t) (start + i * (length - 1) / (points - 1))] * juce::jmin (size, 8.0f);
                const juce::Point<float> point (area.getX() + area.getWidth() * (float) i / (float) (points - 1), area.getCentreY() - juce::jlimit (-1.0f, 1.0f, value) * area.getHeight() * 0.44f);
                if (i == 0) path.startNewSubPath (point); else path.lineTo (point);
            }
            return path;
        };
        g.setColour (juce::Colours::white.withAlpha (0.28f));
        g.strokePath (trace (in), juce::PathStrokeType (1.1f));
        glass::drawGlow (g, trace (out), colour(), big ? 2.2f : 1.6f);
    }
    float size = 1.0f;
};

/** Low to high: what went in as a line, what came out with light under it, and in the large size its last seconds behind. */
class SpectrumDisplay : public LiveDisplay
{
    using LiveDisplay::LiveDisplay;
    static constexpr int kPast = 120;
    void update() override
    {
        analyser.update (in.data(), rate, before);
        analyser.update (out.data(), rate, after);
        if (getHeight() <= 100)
            return;
        // One more column of the last few seconds, coloured by how loud each part is.
        if (past.isNull())
            past = juce::Image (juce::Image::ARGB, kPast, Analyser::kPoints, true, juce::SoftwareImageType());
        const juce::Image::BitmapData data (past, juce::Image::BitmapData::writeOnly);
        for (int y = 0; y < Analyser::kPoints; ++y)
        {
            const float v = after[(size_t) (Analyser::kPoints - 1 - y)];
            data.setPixelColour (at, y, style.plate.interpolatedWith (style.accent, juce::jmin (1.0f, v * 1.6f)).interpolatedWith (juce::Colours::white, juce::jmax (0.0f, v * 1.8f - 1.1f)).withAlpha (juce::jmin (0.85f, v * v * 1.5f)));
        }
        at = (at + 1) % kPast;
    }
    void draw (juce::Graphics& g, juce::Rectangle<float> area, bool big) override
    {
        if (big && ! past.isNull())
        {
            auto left = area;
            const auto side = left.removeFromRight (area.getWidth() * 0.36f).withTrimmedLeft (8.0f);
            g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
            const float width = side.getWidth() / (float) kPast;
            const auto put = [&] (int from, int count, float x)
            {
                if (count > 0)
                    g.drawImage (past.getClippedImage ({ from, 0, count, past.getHeight() }), { x, side.getY(), width * (float) count, side.getHeight() });
            };
            put (at, kPast - at, side.getX());
            put (0, at, side.getX() + width * (float) (kPast - at));
            g.setColour (juce::Colours::white.withAlpha (0.12f));
            g.fillRect (side.getX() - 4.0f, area.getY(), 1.0f, area.getHeight());
            g.setFont (font (11.0f));
            for (const auto& [frequency, name] : { std::pair (100.0f, "100"), std::pair (1000.0f, "1k"), std::pair (10000.0f, "10k") })
            {
                const float y = side.getBottom() - side.getHeight() * Analyser::placeOf (frequency);
                g.setColour (Colours::faint);
                g.drawText (name, juce::Rectangle<float> (side.getRight() - 30.0f, y - 7.0f, 26.0f, 14.0f), juce::Justification::centredRight, false);
            }
            area = left;
        }
        paintFrequencies (g, area, big);
        paintCurve (g, after, area, colour(), true);
        paintCurve (g, before, area, juce::Colours::white.withAlpha (0.45f), false);
        if (big)
        {
            g.setFont (font (12.0f));
            g.setColour (Colours::muted);
            g.drawText ("White: before. Colour: after.", area.reduced (8.0f, 5.0f), juce::Justification::topLeft, false);
        }
    }
    Analyser analyser;
    Analyser::Curve before {}, after {};
    juce::Image past;
    int at = 0;
};

/** The last few seconds of loudness, and how far it's being turned down, hanging from the top. */
class LevelDisplay : public LiveDisplay
{
public:
    LevelDisplay (const ModuleStyle& s, std::function<DeviceNodePtr()> from, bool withReduction) : LiveDisplay (s, std::move (from)), reduces (withReduction)    {}

private:
    static constexpr int kPast = 160;
    static float loudness (const std::array<float, kFrames>& wave)
    {
        float sum = 0.0f;
        for (int n = kFrames - 1600; n < kFrames; ++n)
            sum += wave[(size_t) n] * wave[(size_t) n];
        return juce::Decibels::gainToDecibels (std::sqrt (sum / 1600.0f) * 1.414f, -66.0f);
    }
    void update() override
    {
        const float before = loudness (in), after = loudness (out);
        ins[(size_t) at] = before;
        outs[(size_t) at] = after;
        at = (at + 1) % kPast;
        reduction += 0.4f * ((before > -58.0f ? juce::jlimit (-24.0f, 6.0f, after - before) : 0.0f) - reduction);
    }
    void draw (juce::Graphics& g, juce::Rectangle<float> area, bool big) override
    {
        const auto yFor = [&] (float db) { return area.getBottom() - area.getHeight() * juce::jlimit (0.0f, 1.0f, (db + 66.0f) / 68.0f); };
        g.setFont (font (11.0f));
        for (const int db : { -12, -24, -36, -48 })
        {
            g.setColour (juce::Colours::white.withAlpha (0.07f));
            g.fillRect (area.getX(), yFor ((float) db), area.getWidth(), 1.0f);
            if (big)
            {
                g.setColour (Colours::faint);
                g.drawText (juce::String (db), juce::Rectangle<float> (area.getX() + 5.0f, yFor ((float) db) - 13.0f, 30.0f, 12.0f), juce::Justification::centredLeft, false);
            }
        }
        const auto trace = [&] (const auto& past)
        {
            juce::Path path;
            for (int i = 0; i < kPast; ++i)
            {
                const juce::Point<float> point (area.getX() + area.getWidth() * (float) i / (kPast - 1), yFor (past[(size_t) ((at + i) % kPast)]));
                if (i == 0) path.startNewSubPath (point); else path.lineTo (point);
            }
            return path;
        };
        const auto line = trace (outs);
        auto under = line;
        under.lineTo (area.getBottomRight());
        under.lineTo (area.getBottomLeft());
        under.closeSubPath();
        g.setGradientFill (juce::ColourGradient (colour().withMultipliedAlpha (0.5f), 0.0f, area.getY(), colour().withMultipliedAlpha (0.04f), 0.0f, area.getBottom(), false));
        g.fillPath (under);
        g.setColour (juce::Colours::white.withAlpha (0.4f));
        g.strokePath (trace (ins), juce::PathStrokeType (1.1f));
        glass::drawGlow (g, line, colour(), 1.7f);
        if (reduces && big)
        {
            const auto tube = area.removeFromRight (18.0f).reduced (5.0f, 10.0f);
            glass::draw (g, tube, 4.0f, glass::Piece::tube);
            const float down = tube.getHeight() * juce::jlimit (0.0f, 1.0f, -reduction / 24.0f);
            g.setColour (colour());
            g.fillRoundedRectangle (tube.reduced (1.5f).withHeight (juce::jmax (2.0f, down)), 2.0f);
            g.setFont (font (13.0f, Weight::medium));
            g.setColour (Colours::text);
            g.drawText (juce::String (reduction, 1) + " dB", area.reduced (8.0f, 6.0f), juce::Justification::topRight, false);
        }
    }
    const bool reduces;
    std::array<float, kPast> ins = filled(), outs = filled();
    static std::array<float, kPast> filled()    { std::array<float, kPast> all; all.fill (-66.0f); return all; }
    float reduction = 0.0f;
    int at = 0;
};

/** The sound drawn against itself a moment later, which turns movement into loops of light. */
class SwirlDisplay : public LiveDisplay
{
    using LiveDisplay::LiveDisplay;
    void draw (juce::Graphics& g, juce::Rectangle<float> area, bool big) override
    {
        const auto centre = area.getCentre();
        const float reach = area.getHeight() * 0.44f, wide = juce::jmin (area.getWidth() * 0.44f, reach * (big ? 2.4f : 2.0f));
        for (const float ring : { 0.33f, 0.66f, 1.0f })
        {
            g.setColour (juce::Colours::white.withAlpha (0.07f));
            g.drawEllipse (juce::Rectangle<float> (wide * 2.0f * ring, reach * 2.0f * ring).withCentre (centre), 1.0f);
        }
        float most = 0.05f;
        for (const float x : out)
            most = juce::jmax (most, std::abs (x));
        size += 0.15f * (0.95f / most - size);
        const auto trace = [&] (const auto& wave, int from, int count)
        {
            juce::Path path;
            for (int n = 0; n < count; n += 2)
            {
                const auto a = (size_t) (from + n);
                const juce::Point<float> point (centre.x + juce::jlimit (-1.0f, 1.0f, wave[a] * juce::jmin (size, 8.0f)) * wide, centre.y - juce::jlimit (-1.0f, 1.0f, wave[a - 55] * juce::jmin (size, 8.0f)) * reach);
                if (n == 0) path.startNewSubPath (point); else path.lineTo (point);
            }
            return path;
        };
        g.setColour (juce::Colours::white.withAlpha (0.18f));
        g.strokePath (trace (in, kFrames - 500, 498), juce::PathStrokeType (1.0f));
        g.setColour (colour().withMultipliedAlpha (0.35f));
        g.strokePath (trace (out, kFrames - 1300, 700), juce::PathStrokeType (1.0f));
        glass::drawGlow (g, trace (out, kFrames - 620, 618), colour(), 1.4f);
    }
    float size = 1.0f;
};

std::unique_ptr<DeviceDisplay> makeLiveDisplay (const DeviceInfo& info, const ModuleStyle& style, std::function<DeviceNodePtr()> source)
{
    const auto text = (info.category + " " + info.name + " " + info.blurb).toLowerCase();
    const auto any = [&] (std::initializer_list<const char*> words) { return std::any_of (words.begin(), words.end(), [&] (const char* word) { return text.contains (word); }); };
    if (info.kind == DeviceKind::instrument || info.kind == DeviceKind::notes)
        return std::make_unique<WaveDisplay> (style, std::move (source));
    if (any ({ "compress", "limiter", "gate", "expander", "leveler", "leveller", "de-ess", "transient", "ducker", "duck", "pump", "maximi" }))
        return std::make_unique<LevelDisplay> (style, std::move (source), true);
    if (any ({ "equal", " eq", "filter", "wah", "tone", "tilt", "exciter", "cabinet", "isolator" }))
        return std::make_unique<SpectrumDisplay> (style, std::move (source));
    if (any ({ "reverb", "delay", "echo", "room", "hall", "plate", "spring", "tremolo", "stutter", "chop", "freeze" }))
        return std::make_unique<LevelDisplay> (style, std::move (source), false);
    if (any ({ "chorus", "flang", "phas", "wide", "width", "stereo", "pan", "doubl", "rotary", "vibrato", "shift", "ring mod" }))
        return std::make_unique<SwirlDisplay> (style, std::move (source));
    if (any ({ "distort", "satur", "fuzz", "drive", "clip", "crush", "tape", "tube", "amp", "warm", "bit" }))
        return std::make_unique<WaveDisplay> (style, std::move (source));
    return std::make_unique<SpectrumDisplay> (style, std::move (source));
}

} // namespace root
