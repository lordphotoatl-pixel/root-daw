#include "Glass.h"
#include <cmath>
#include <list>
#include <map>
#include <thread>

namespace root
{

const Look& lookOf (App app)
{
    static const Look looks[] = {
        { "Root",  juce::Colour (0xff43eda0), juce::Colour (0xff0aa566), juce::Colour (0xff031a12), juce::Colour (0xff010c08) },
        { "Kiln",  juce::Colour (0xffff8b3d), juce::Colour (0xffc8500a), juce::Colour (0xff200a03), juce::Colour (0xff0e0401) },
        { "Echo",  juce::Colour (0xff45e6d8), juce::Colour (0xff0b9d9a), juce::Colour (0xff03191c), juce::Colour (0xff010c0e) },
        { "Stomp", juce::Colour (0xfff2f4f7), juce::Colour (0xff18191c), juce::Colour (0xff08080a), juce::Colour (0xff020203) }
    };
    return looks[(int) app];
}

static App openApp = App::root;
App currentApp()               { return openApp; }
void setCurrentApp (App app)   { openApp = app; }

//==============================================================================
/** The marks are on a 100 x 100 square. */
static const juce::Path& logoPath (App app)
{
    static const auto paths = []
    {
        std::array<juce::Path, 4> p;
        const auto stroke = [] (juce::Path& into, const char* line, float width)
        {
            juce::Path made;
            juce::PathStrokeType (width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded).createStrokedPath (made, juce::Drawable::parseSVGPath (line), {}, 8.0f);
            into.addPath (made);
        };
        stroke (p[0], "M50 14V46", 15.0f);
        stroke (p[0], "M50 44C50 66 24 62 18 86", 13.0f);
        stroke (p[0], "M50 44V88", 13.0f);
        stroke (p[0], "M50 44C50 66 76 62 82 86", 13.0f);
        p[1] = juce::Drawable::parseSVGPath ("M52 6C58 24 84 34 84 62a34 34 0 0 1-68 0C16 44 30 38 33 22C42 28 44 36 44 42C52 34 55 20 52 6Z M50 52C48 62 37 64 37 75a13.5 13.5 0 0 0 27 0C64 64 54 62 50 52Z");
        p[1].setUsingNonZeroWinding (false);
        const auto ring = [&p] (float x, float y, float radius, float width)
        {
            juce::Path circle, made;
            circle.addEllipse (x - radius, y - radius, radius * 2.0f, radius * 2.0f);
            juce::PathStrokeType (width).createStrokedPath (made, circle, {}, 8.0f);
            p[2].addPath (made);
        };
        ring (50.0f, 50.0f, 40.0f, 10.0f);
        ring (39.0f, 50.0f, 22.5f, 9.0f);
        p[2].addEllipse (22.5f, 42.5f, 15.0f, 15.0f);
        p[3] = juce::Drawable::parseSVGPath ("M50 8C66 8 80 11 88 17C95 23 93 34 88 45C80 63 69 80 59 90C54 95 46 95 41 90C31 80 20 63 12 45C7 34 5 23 12 17C20 11 34 8 50 8Z M56 20L34 51H48L43 77L67 43H52Z");
        p[3].setUsingNonZeroWinding (false);
        return p;
    }();
    return paths[(size_t) app];
}

void drawLogo (juce::Graphics& g, App app, juce::Rectangle<float> area, juce::Colour colour)
{
    const float size = juce::jmin (area.getWidth(), area.getHeight());
    g.setColour (colour);
    g.fillPath (logoPath (app), juce::AffineTransform::scale (size / 100.0f).translated (area.getCentreX() - size * 0.5f, area.getCentreY() - size * 0.5f));
}

void drawLogoTile (juce::Graphics& g, App app, juce::Rectangle<float> area, float margin)
{
    const auto& look = lookOf (app);
    const float radius = area.getWidth() * margin;
    {
        juce::Graphics::ScopedSaveState state (g);
        juce::Path tile;
        tile.addRoundedRectangle (area.reduced (0.5f), radius);
        g.setGradientFill (juce::ColourGradient (look.tile.brighter (app == App::stomp ? 0.35f : 0.25f), area.getTopLeft(), look.tile.darker (0.75f), area.getBottomRight(), false));
        g.fillPath (tile);
        g.reduceClipRegion (tile);
        g.setGradientFill (juce::ColourGradient (look.accent.withAlpha (0.55f), area.getCentreX(), area.getBottom(), look.accent.withAlpha (0.0f), area.getCentreX(), area.getY() + area.getHeight() * 0.35f, true));
        g.fillRect (area);
    }
    glass::draw (g, area, radius, glass::Piece::knob, look.accent, 0.04f);
    drawLogo (g, app, area.reduced (area.getWidth() * margin).translated (0.0f, area.getHeight() * 0.015f), juce::Colours::black.withAlpha (0.35f));
    drawLogo (g, app, area.reduced (area.getWidth() * margin), juce::Colours::white);
}

//==============================================================================
namespace glass
{

static bool lively = true;
bool isLively()               { return lively; }
void setLively (bool on)      { lively = on; }

/** Runs something for every row of a picture, on a few threads at once. */
template <typename Row>
static void forRows (int from, int to, Row&& row)
{
    const int count = to - from, workers = juce::jlimit (1, 6, juce::jmin (juce::SystemStats::getNumCpus() - 1, count / 24));
    if (workers <= 1)
    {
        for (int y = from; y < to; ++y)
            row (y);
        return;
    }
    std::vector<std::thread> threads;
    for (int i = 0; i < workers; ++i)
        threads.emplace_back ([&, i]
        {
            for (int y = from + count * i / workers, end = from + count * (i + 1) / workers; y < end; ++y)
                row (y);
        });
    for (auto& thread : threads)
        thread.join();
}

/** Colours as plain numbers: 8 bits would leave steps in the dark, smooth parts. */
struct Rgb
{
    float r = 0.0f, g = 0.0f, b = 0.0f;
    Rgb operator+ (Rgb o) const    { return { r + o.r, g + o.g, b + o.b }; }
    Rgb operator* (float k) const  { return { r * k, g * k, b * k }; }
};
static Rgb rgbOf (juce::Colour c)            { return { c.getFloatRed(), c.getFloatGreen(), c.getFloatBlue() }; }
static Rgb mix (Rgb a, Rgb b, float amount)  { return a * (1.0f - amount) + b * amount; }

struct Picture
{
    int width = 0, height = 0;
    std::vector<Rgb> pixels;
    Picture() = default;
    Picture (int w, int h) : width (w), height (h), pixels ((size_t) (w * h)) {}
    Rgb& at (int x, int y)                { return pixels[(size_t) (y * width + x)]; }
    const Rgb& at (int x, int y) const    { return pixels[(size_t) (y * width + x)]; }
    Rgb sample (float x, float y) const
    {
        x = juce::jlimit (0.0f, (float) width - 1.001f, x);
        y = juce::jlimit (0.0f, (float) height - 1.001f, y);
        const int left = (int) x, top = (int) y;
        const float fx = x - (float) left, fy = y - (float) top;
        const auto* row = pixels.data() + top * width + left;
        const auto* below = top + 1 < height ? row + width : row;
        return mix (mix (row[0], row[1], fx), mix (below[0], below[1], fx), fy);
    }
};

/** Three passes of a running average each way come out as a soft round blur. */
static void blur (Picture& p, float sigma)
{
    const int radius = juce::roundToInt (sigma * 0.98f);
    if (radius < 1)
        return;
    const float share = 1.0f / (float) (2 * radius + 1);
    const auto smooth = [&] (Rgb* line, int length, int stride, std::vector<Rgb>& copy)
    {
        for (int pass = 0; pass < 3; ++pass)
        {
            for (int i = 0; i < length; ++i)
                copy[(size_t) i] = line[i * stride];
            const auto get = [&] (int i) { return copy[(size_t) juce::jlimit (0, length - 1, i)]; };
            Rgb sum;
            for (int i = -radius; i <= radius; ++i)
                sum = sum + get (i);
            for (int i = 0; i < length; ++i)
            {
                line[i * stride] = sum * share;
                sum = sum + get (i + radius + 1) + get (i - radius) * -1.0f;
            }
        }
    };
    std::vector<Rgb> copy ((size_t) juce::jmax (p.width, p.height));
    for (int y = 0; y < p.height; ++y)
        smooth (&p.at (0, y), p.width, 1, copy);
    for (int x = 0; x < p.width; ++x)
        smooth (&p.at (x, 0), p.height, p.width, copy);
}

//==============================================================================
struct Ribbon { juce::uint32 colour; float place, width, strength; };
struct Wall { juce::uint32 base; std::array<Ribbon, 8> ribbons; Rgb fold; int seed; };

static const Wall& wallOf (App app)
{
    static const Wall walls[] = {
        { 0xff02160f, {{ { 0xff04573a, 0.35f, 0.32f, 0.95f }, { 0xff12c57e, 0.64f, 0.17f, 0.95f }, { 0xff067a4f, 0.95f, 0.24f, 0.95f }, { 0xff7df5b8, 1.20f, 0.10f, 0.75f },
                         { 0xff0a9c66, 1.42f, 0.18f, 0.95f }, { 0xff024a3c, 1.66f, 0.18f, 0.90f }, { 0xff2fdc93, 1.93f, 0.13f, 0.85f }, { 0xff02241a, 2.30f, 0.25f, 0.90f } }}, { 0.40f, 0.80f, 0.55f }, 4 },
        { 0xff1c0702, {{ { 0xff6b1f05, 0.35f, 0.32f, 0.95f }, { 0xffd9580c, 0.64f, 0.18f, 0.95f }, { 0xff8f2f06, 0.95f, 0.24f, 0.95f }, { 0xffff9445, 1.20f, 0.12f, 0.90f },
                         { 0xffbf4a08, 1.42f, 0.18f, 0.95f }, { 0xff4f1404, 1.66f, 0.18f, 0.90f }, { 0xffef7420, 1.93f, 0.14f, 0.85f }, { 0xff260a03, 2.30f, 0.25f, 0.90f } }}, { 0.85f, 0.50f, 0.25f }, 35 },
        { 0xff021719, {{ { 0xff04545c, 0.35f, 0.32f, 0.95f }, { 0xff14c4bd, 0.64f, 0.18f, 0.95f }, { 0xff077f86, 0.95f, 0.24f, 0.95f }, { 0xff96fff0, 1.20f, 0.10f, 0.75f },
                         { 0xff0ba3a3, 1.42f, 0.18f, 0.95f }, { 0xff054a5e, 1.66f, 0.18f, 0.90f }, { 0xff35ded0, 1.93f, 0.14f, 0.85f }, { 0xff021f24, 2.30f, 0.25f, 0.90f } }}, { 0.40f, 0.80f, 0.78f }, 66 },
        { 0xff040405, {{ { 0xff16171a, 0.35f, 0.32f, 0.95f }, { 0xff4a4d54, 0.64f, 0.15f, 0.90f }, { 0xff0c0d0f, 0.95f, 0.24f, 0.95f }, { 0xff8d9199, 1.20f, 0.08f, 0.75f },
                         { 0xff24262a, 1.42f, 0.18f, 0.95f }, { 0xff070708, 1.66f, 0.18f, 0.95f }, { 0xff5b5f67, 1.93f, 0.11f, 0.80f }, { 0xff050506, 2.30f, 0.25f, 0.95f } }}, { 0.50f, 0.52f, 0.56f }, 97 }
    };
    return walls[(int) app];
}

/** Smooth hills: random heights on a grid with curves drawn between them. */
static float hills (float u, float v, int rows, int seed)
{
    const int columns = rows * 8 / 5 + 1;
    const auto height = [&] (int x, int y)
    {
        x = juce::jlimit (0, columns - 1, x);
        y = juce::jlimit (0, rows - 1, y);
        auto h = (juce::uint32) (x * 374761393 + y * 668265263 + seed * 1274126177);
        h = (h ^ (h >> 13)) * 1274126177u;
        return (float) ((h ^ (h >> 16)) & 0xffff) / 65535.0f;
    };
    const float x = u * (float) columns - 0.5f, y = v * (float) rows - 0.5f;
    const int left = (int) std::floor (x), top = (int) std::floor (y);
    const auto curve = [] (float a, float b, float c, float d, float t)
    {
        return b + 0.5f * t * (c - a + t * (2.0f * a - 5.0f * b + 4.0f * c - d + t * (3.0f * (b - c) + d - a)));
    };
    std::array<float, 4> across;
    for (int i = 0; i < 4; ++i)
        across[(size_t) i] = curve (height (left - 1, top - 1 + i), height (left, top - 1 + i), height (left + 1, top - 1 + i), height (left + 2, top - 1 + i), x - (float) left);
    return curve (across[0], across[1], across[2], across[3], y - (float) top);
}

/** Folds of coloured silk, out of focus. The same for every size of window. */
static const Picture& wallpaper (App app)
{
    static std::array<Picture, 4> made;
    auto& p = made[(size_t) app];
    if (p.width > 0)
        return p;
    p = Picture (480, 300);
    const auto& wall = wallOf (app);
    std::array<Rgb, 8> colours;
    for (size_t i = 0; i < 8; ++i)
        colours[i] = rgbOf (juce::Colour (wall.ribbons[i].colour));
    forRows (0, p.height, [&] (int y)
    {
        for (int x = 0; x < p.width; ++x)
        {
            const float u = (float) x / (float) p.width, v = (float) y / (float) p.height;
            const float n1 = hills (u, v, 3, wall.seed) - 0.5f, n2 = hills (u, v, 4, wall.seed + 5) - 0.5f, n3 = hills (u, v, 7, wall.seed + 8) - 0.5f;
            const float f = v * 1.5f + u * 0.75f + n1 * 0.9f + 0.16f * n3, q = u * 1.3f - v * 0.5f + n2 * 0.8f;
            auto colour = rgbOf (juce::Colour (wall.base));
            for (size_t i = 0; i < 8; ++i)
            {
                const auto& ribbon = wall.ribbons[i];
                const float away = (f + (i % 2 == 1 ? 0.22f : -0.05f) * q - ribbon.place) / ribbon.width;
                colour = mix (colour, colours[i], std::exp (-away * away) * ribbon.strength);
            }
            colour = colour * (0.72f + 0.42f * (0.5f + 0.5f * std::sin ((f * 5.2f + q * 2.0f) * 3.1f)));
            colour = colour + wall.fold * (2.0f * juce::jlimit (0.0f, 1.0f, std::sin ((f * 7.0f + q * 3.0f) * 3.1f) - 0.86f));
            p.at (x, y) = colour;
        }
    });
    blur (p, 3.0f);
    return p;
}

//==============================================================================
/** How a kind of glass is made. Sizes are in points. */
struct Recipe { float blur, bend, bevel, body, gloss, rim, shadow, saturation; };

/** Where a point is against the edge of a rounded shape: how far outside (negative inside), and which way is out. */
struct Edge { float distance, x, y; };
static Edge edgeOf (float px, float py, float halfWidth, float halfHeight, float radius)
{
    const float qx = std::abs (px) - halfWidth + radius, qy = std::abs (py) - halfHeight + radius;
    const float sx = px < 0.0f ? -1.0f : 1.0f, sy = py < 0.0f ? -1.0f : 1.0f;
    if (qx > 0.0f && qy > 0.0f)
    {
        const float length = std::sqrt (qx * qx + qy * qy);
        return { length - radius, sx * qx / length, sy * qy / length };
    }
    return qx > qy ? Edge { qx - radius, sx, 0.0f } : Edge { qy - radius, 0.0f, sy };
}

static float square (float x)     { return x * x; }
static float unit (float x)       { return juce::jlimit (0.0f, 1.0f, x); }
/** The slope of a rounded edge: steep at the rim, flat from the bevel in. */
static float slopeOf (float distance, float bevel)
{
    return 1.0f - std::sqrt (juce::jmax (0.0f, 1.0f - square (1.0f - unit (-distance / bevel))));
}
/** The lamp is up and to the left: the light it leaves on the rim. */
static float rimLight (float distance, float nx, float ny, float slope, float rim)
{
    const float facing = -0.52f * nx - 0.854f * ny, lit = juce::jmax (0.0f, facing), away = juce::jmax (0.0f, -facing);
    const float line = std::exp (-square ((-distance - 1.6f) / 1.5f));
    return rim * (line * (0.22f + 0.9f * std::pow (lit, 1.6f) + 0.55f * away * away * away) + std::pow (slope, 1.4f) * (0.42f * lit * lit * lit + 0.30f * square (away * away)));
}
/** Light that gathered inside on the side away from the lamp. */
static float caustic (float distance, float nx, float ny, float bevel, float rim)
{
    const float away = juce::jmax (0.0f, 0.52f * nx + 0.854f * ny);
    return away <= 0.0f ? 0.0f : std::exp (-square ((-distance - bevel * 0.62f) / (bevel * 0.3f + 1.0f))) * away * away * 0.22f * rim;
}

static void layOn (Picture& p, const Slab& slab, float scale, const Look& look)
{
    static constexpr Recipe recipes[] = { { 26, 46, 30, 0.42f, 0.10f, 0.95f, 34, 1.25f }, { 14, 26, 16, 0.30f, 0.07f, 0.75f, 16, 1.2f },
                                          { 8, 20, 14, 0.12f, 0.10f, 0.80f, 14, 1.25f }, { 10, 8, 8, 0.52f, 0.0f, 0.35f, 0, 1.1f } };
    const auto& recipe = recipes[(int) slab.kind];
    const auto tint = rgbOf (slab.kind == Slab::pill ? juce::Colours::white : slab.kind == Slab::well ? look.darkest : look.dark);
    const float body = slab.kind == Slab::pill ? 0.06f : recipe.body;
    const float halfWidth = slab.area.getWidth() * 0.5f, halfHeight = slab.area.getHeight() * 0.5f, radius = juce::jmin (slab.radius, halfWidth, halfHeight);
    const float centreX = slab.area.getCentreX(), centreY = slab.area.getCentreY(), bevel = juce::jmin (recipe.bevel, halfWidth, halfHeight);
    const auto reach = slab.area.expanded (recipe.shadow + 2.0f) * scale;
    const int left = juce::jmax (0, (int) reach.getX()), top = juce::jmax (0, (int) reach.getY()), right = juce::jmin (p.width, (int) reach.getRight()), bottom = juce::jmin (p.height, (int) reach.getBottom());
    if (right - left < 8 || bottom - top < 8 || halfWidth < 2.0f || halfHeight < 2.0f)
        return;

    // The shadow first, so that the glass takes in its own.
    if (recipe.shadow > 0.0f)
        forRows (top, bottom, [&] (int y)
        {
            for (int x = left; x < right; ++x)
            {
                const float px = ((float) x + 0.5f) / scale - centreX, py = ((float) y + 0.5f) / scale - centreY;
                if (edgeOf (px, py, halfWidth, halfHeight, radius).distance > -1.0f)
                {
                    const float d = edgeOf (px, py - recipe.shadow * 0.35f, halfWidth, halfHeight, radius).distance;
                    p.at (x, y) = p.at (x, y) * (1.0f - 0.55f * square (unit (1.0f - d / recipe.shadow)));
                }
            }
        });

    // What's behind, small and blurred: there's nothing fine left to see in it.
    const int step = juce::jmax (1, juce::roundToInt (recipe.blur * scale / 3.0f));
    Picture behind ((right - left) / step + 2, (bottom - top) / step + 2);
    forRows (0, behind.height, [&] (int y)
    {
        for (int x = 0; x < behind.width; ++x)
        {
            Rgb sum;
            for (int i = 0; i < 4; ++i)
                sum = sum + p.at (juce::jmin (p.width - 1, left + x * step + (i % 2) * step / 2), juce::jmin (p.height - 1, top + y * step + (i / 2) * step / 2));
            behind.at (x, y) = sum * 0.25f;
        }
    });
    blur (behind, recipe.blur * scale / (float) step);

    forRows (top, bottom, [&] (int y)
    {
        const float py = ((float) y + 0.5f) / scale - centreY, down = unit ((py + halfHeight) / (2.0f * halfHeight));
        const float gloss = recipe.gloss * std::pow (unit (1.0f - down * 2.1f), 1.4f);
        for (int x = left; x < right; ++x)
        {
            const float px = ((float) x + 0.5f) / scale - centreX;
            const auto edge = edgeOf (px, py, halfWidth, halfHeight, radius);
            const float cover = unit (0.5f - edge.distance * scale);
            if (cover <= 0.0f)
                continue;
            const float slope = slopeOf (edge.distance, bevel);
            const auto from = [&] (float spread)
            {
                const float bend = slope * recipe.bend * scale * spread;
                return behind.sample (((float) (x - left) - edge.x * bend) / (float) step, ((float) (y - top) - edge.y * bend) / (float) step);
            };
            auto colour = from (1.09f);
            if (slope > 0.01f)   // red and blue bend a little less and a little more
            {
                colour.r = from (1.0f).r;
                colour.b = from (1.2f).b;
            }
            const float grey = (colour.r + colour.g + colour.b) / 3.0f;
            colour = Rgb { grey, grey, grey } * (1.0f - recipe.saturation) + colour * recipe.saturation;
            colour = mix (colour, tint, body);
            float light = gloss * (0.55f + 0.45f * unit ((px + halfWidth) / (2.0f * halfWidth)));
            if (-edge.distance < bevel * 1.7f + 6.0f)
            {
                const float hit = rimLight (edge.distance, edge.x, edge.y, slope, recipe.rim) * (slab.kind == Slab::well ? 0.45f : 0.72f);
                light += hit;
                if (slab.kind != Slab::well)
                {
                    const float most = juce::jmax (colour.r, colour.g, colour.b) + 0.15f;
                    colour = colour + colour * (caustic (edge.distance, edge.x, edge.y, bevel, recipe.rim) * 1.6f / most);
                }
            }
            colour = { colour.r + light * 0.95f, colour.g + light * 0.98f, colour.b + light };
            colour = { unit (colour.r), unit (colour.g), unit (colour.b) };
            auto& pixel = p.at (x, y);
            pixel = cover >= 1.0f ? colour : mix (pixel, colour, cover);
        }
    });
}

juce::Image renderBackdrop (App app, int width, int height, float scale, const std::vector<Slab>& slabs)
{
    const int w = juce::jmax (1, juce::roundToInt ((float) width * scale)), h = juce::jmax (1, juce::roundToInt ((float) height * scale));
    Picture p (w, h);
    const auto& wall = wallpaper (app);
    forRows (0, h, [&] (int y)
    {
        for (int x = 0; x < w; ++x)
            p.at (x, y) = wall.sample ((float) x / (float) w * (float) wall.width, (float) y / (float) h * (float) wall.height);
    });
    for (const auto& slab : slabs)
        layOn (p, slab, scale, lookOf (app));

    juce::Image image (juce::Image::RGB, w, h, false, juce::SoftwareImageType());
    {
        const juce::Image::BitmapData data (image, juce::Image::BitmapData::writeOnly);
        forRows (0, h, [&] (int y)
        {
            auto noise = (juce::uint32) (y * 7919 + 17);
            auto* line = data.getLinePointer (y);
            for (int x = 0; x < w; ++x, line += data.pixelStride)
            {
                noise = noise * 1664525u + 1013904223u;
                const float grain = (float) (noise >> 24) / 255.0f * 1.6f;    // hides the steps between one dark colour and the next
                const auto& c = p.at (x, y);
                const auto byte = [grain] (float v) { return (juce::uint8) juce::jlimit (0, 255, (int) (v * 254.0f + grain)); };
                reinterpret_cast<juce::PixelRGB*> (line)->setARGB (255, byte (c.r), byte (c.g), byte (c.b));
            }
        });
    }
    return juce::NativeImageType().convert (image);
}

void Backdrop::paint (juce::Graphics& g, juce::Rectangle<int> area, const std::vector<Slab>& slabs, bool coarse)
{
    const float wanted = juce::jlimit (1.0f, 2.0f, g.getInternalContext().getPhysicalPixelScaleFactor()), scale = coarse ? 0.4f : wanted;
    const auto app = currentApp();
    auto found = std::find_if (pictures.begin(), pictures.end(), [&] (const Picture& p)
    {
        return p.app == app && p.area == area && p.scale >= scale - 0.001f && p.slabs == slabs;
    });
    if (found == pictures.end())
    {
        if (pictures.size() >= 6)
            pictures.erase (pictures.begin());
        pictures.push_back ({ app, area, scale, slabs, renderBackdrop (app, area.getWidth(), area.getHeight(), scale, slabs) });
    }
    else
        std::rotate (found, found + 1, pictures.end());
    const auto& picture = pictures.back();
    g.setImageResamplingQuality (coarse ? juce::Graphics::mediumResamplingQuality : juce::Graphics::lowResamplingQuality);
    g.drawImageTransformed (picture.image, juce::AffineTransform::scale ((float) area.getWidth() / (float) picture.image.getWidth(), (float) area.getHeight() / (float) picture.image.getHeight())
                                               .translated ((float) area.getX(), (float) area.getY()));
    g.setImageResamplingQuality (juce::Graphics::mediumResamplingQuality);
}

//==============================================================================
static const Recipe& recipeOf (Piece piece)
{
    static constexpr Recipe recipes[] = {
        /* button */ { 0, 0, 12, 0.10f, 0.26f, 1.15f, 7, 0 }, /* on     */ { 0, 0, 11, 0.50f, 0.24f, 1.15f, 9, 0 }, /* pill  */ { 0, 0, 11, 0.09f, 0.15f, 0.95f, 7, 0 },
        /* knob   */ { 0, 0, 17, 0.12f, 0.22f, 1.25f, 9, 0 }, /* cap    */ { 0, 0, 8, 0.42f, 0.40f, 1.40f, 5, 0 },  /* well  */ { 0, 0, 7, 0.46f, 0.0f, 0.36f, 0, 0 },
        /* tube   */ { 0, 0, 5, 0.42f, 0.05f, 0.55f, 0, 0 },  /* light  */ { 0, 0, 6, 0.85f, 0.45f, 1.30f, 3, 0 },  /* clip  */ { 0, 0, 7, 0.42f, 0.14f, 0.90f, 4, 0 },
        /* pedal  */ { 0, 0, 22, 0.30f, 0.14f, 1.15f, 20, 0 }, /* card  */ { 0, 0, 14, 0.07f, 0.08f, 0.80f, 10, 0 }, /* key   */ { 0, 0, 9, 0.34f, 0.10f, 0.95f, 3, 0 } };
    return recipes[(int) piece];
}

/** One piece as a picture to lay over anything: light as white, shadow as black, glass as its colour. */
static juce::Image renderPiece (int width, int height, float radius, Piece piece, juce::Colour tint, float body, float scale, int margin)
{
    const auto& recipe = recipeOf (piece);
    const int w = width + margin * 2, h = height + margin * 2;
    juce::Image image (juce::Image::ARGB, w, h, true, juce::SoftwareImageType());
    const juce::Image::BitmapData data (image, juce::Image::BitmapData::writeOnly);
    const float halfWidth = (float) width * 0.5f / scale, halfHeight = (float) height * 0.5f / scale;
    radius = juce::jmin (radius, halfWidth, halfHeight);
    const float bevel = juce::jmin (recipe.bevel, halfWidth, halfHeight);
    const auto glass = rgbOf (piece == Piece::well || piece == Piece::tube ? lookOf (currentApp()).darkest : tint);
    const auto gathered = mix (rgbOf (tint), rgbOf (lookOf (currentApp()).accent), tint == juce::Colours::white ? 0.7f : 0.0f);
    const bool sunk = recipe.shadow <= 0.0f;
    for (int y = 0; y < h; ++y)
    {
        auto* line = reinterpret_cast<juce::PixelARGB*> (data.getLinePointer (y));
        const float py = ((float) (y - margin) + 0.5f) / scale - halfHeight, down = unit ((py + halfHeight) / (2.0f * halfHeight));
        const float gloss = recipe.gloss * std::pow (unit (1.0f - down * 2.1f), 1.4f);
        for (int x = 0; x < w; ++x)
        {
            const float px = ((float) (x - margin) + 0.5f) / scale - halfWidth;
            const auto edge = edgeOf (px, py, halfWidth, halfHeight, radius);
            const float cover = unit (0.5f - edge.distance * scale);
            Rgb colour;       // already multiplied by alpha
            float alpha = 0.0f;
            const auto over = [&] (Rgb c, float a)    { a = unit (a); colour = colour * (1.0f - a) + c * a; alpha = alpha * (1.0f - a) + a; };
            if (recipe.shadow > 0.0f && edge.distance > -1.0f)
            {
                const float d = edgeOf (px, py - recipe.shadow * 0.35f, halfWidth, halfHeight, radius).distance;
                over ({}, 0.5f * square (unit (1.0f - d / recipe.shadow)));
            }
            if (cover > 0.0f)
            {
                const float slope = slopeOf (edge.distance, bevel);
                Rgb inside = glass * body;
                float solid = body;
                const auto add = [&] (Rgb c, float a)    { a = unit (a); inside = inside * (1.0f - a) + c * a; solid = solid * (1.0f - a) + a; };
                if (sunk)
                    add ({}, 0.30f * unit (1.0f - (py + halfHeight) / 7.0f) * (piece == Piece::well ? 1.0f : 0.6f));      // the shade of the upper lip
                else
                    add ({}, 0.22f * slope * unit (0.35f + 0.65f * edge.y));                                              // thick glass is darker where it turns away
                add (gathered, caustic (edge.distance, edge.x, edge.y, bevel, recipe.rim) * (sunk ? 0.0f : 1.7f));
                add ({ 1.0f, 1.0f, 1.0f }, gloss * (0.65f + 0.35f * unit ((px + halfWidth) / (2.0f * halfWidth))));
                add ({ 0.97f, 0.99f, 1.0f }, rimLight (edge.distance, edge.x, edge.y, slope, recipe.rim) * (sunk ? 0.40f : 0.66f));
                colour = colour * (1.0f - cover * solid) + inside * cover;
                alpha = alpha * (1.0f - cover * solid) + solid * cover;
            }
            const auto byte = [] (float v) { return (juce::uint8) juce::jlimit (0, 255, juce::roundToInt (v * 255.0f)); };
            const auto a = byte (alpha);
            line[x].setARGB (a, juce::jmin (a, byte (colour.r)), juce::jmin (a, byte (colour.g)), juce::jmin (a, byte (colour.b)));
        }
    }
    return juce::NativeImageType().convert (image);
}

struct PieceKey
{
    int width, height, radius, piece, body, scale, app;
    juce::uint32 tint;
    auto operator<=> (const PieceKey&) const = default;
};

/** Pictures of pieces, the ones used longest ago given up first. Only the message thread draws. */
static const juce::Image& pictureOf (const PieceKey& key, float radius, Piece piece, juce::Colour tint, float body, float scale, int margin)
{
    struct Entry { PieceKey key; juce::Image image; };
    struct Store : juce::DeletedAtShutdown    // the pictures live on the graphics card, which goes away before statics do
    {
        explicit Store (Store*& p) : self (p)    {}
        ~Store() override                        { self = nullptr; }
        Store*& self;
        std::list<Entry> kept;
        std::map<PieceKey, std::list<Entry>::iterator> index;
        size_t pixels = 0;
    };
    static Store* store = nullptr;
    if (store == nullptr)
        store = new Store (store);
    auto& kept = store->kept;
    auto& index = store->index;
    auto& pixels = store->pixels;
    if (const auto found = index.find (key); found != index.end())
    {
        kept.splice (kept.begin(), kept, found->second);
        return found->second->image;
    }
    kept.push_front ({ key, renderPiece (key.width, key.height, radius, piece, tint, body, scale, margin) });
    index[key] = kept.begin();
    const auto sizeOf = [] (const juce::Image& image) { return (size_t) (image.getWidth() * image.getHeight()); };
    pixels += sizeOf (kept.front().image);
    while (pixels > 12'000'000 && kept.size() > 1)
    {
        pixels -= sizeOf (kept.back().image);
        index.erase (kept.back().key);
        kept.pop_back();
    }
    return kept.front().image;
}

void draw (juce::Graphics& g, juce::Rectangle<float> area, float radius, Piece piece, juce::Colour tint, float body)
{
    const auto& recipe = recipeOf (piece);
    if (body < 0.0f)
        body = recipe.body;
    const float scale = juce::jlimit (1.0f, 4.0f, g.getInternalContext().getPhysicalPixelScaleFactor());
    const int width = juce::roundToInt (area.getWidth() * scale), height = juce::roundToInt (area.getHeight() * scale);
    if (width < 2 || height < 2)
        return;
    const int margin = (int) std::ceil (recipe.shadow * 1.4f * scale) + 1;
    radius = juce::jmin (radius, area.getWidth() * 0.5f, area.getHeight() * 0.5f);

    // A long piece is the same all along its middle, so only its ends are kept, and the middle is stretched.
    const int ends = (int) std::ceil (juce::jmax (radius, recipe.bevel, 6.0f) * scale) + 2;
    const bool stretched = width > ends * 2 + 24;
    const int kept = stretched ? ends * 2 + 8 : width;
    const bool ownLight = piece == Piece::well || piece == Piece::tube || tint == juce::Colours::white;
    const auto& image = pictureOf ({ kept, height, juce::roundToInt (radius * 8.0f), (int) piece, juce::roundToInt (body * 255.0f), juce::roundToInt (scale * 100.0f), ownLight ? (int) currentApp() : -1, tint.getARGB() },
                                   radius, piece, tint, body, scale, margin);

    juce::Graphics::ScopedSaveState state (g);
    g.setOpacity (1.0f);
    const float small = 1.0f / scale;
    const float left = std::round (area.getX() * scale) * small, top = std::round (area.getY() * scale) * small;
    if (! stretched)
    {
        g.drawImageTransformed (image, juce::AffineTransform::translation ((float) -margin, (float) -margin).scaled (small).translated (left, top));
        return;
    }
    const auto part = [&] (int from, int size, float to, float wide)
    {
        const auto target = juce::Rectangle<float> (left + to * small, top - (float) margin * small, wide * small, (float) image.getHeight() * small);
        if (! g.clipRegionIntersects (target.getSmallestIntegerContainer()))
            return;
        g.drawImageTransformed (image.getClippedImage ({ from, 0, size, image.getHeight() }),
                                juce::AffineTransform::scale (wide / (float) size * small, small).translated (target.getX(), target.getY()));
    };
    const int side = margin + ends;
    part (0, side, (float) -margin, (float) side);
    part (side + 2, 4, (float) ends, (float) (width - ends * 2));
    part (image.getWidth() - side, side, (float) (width - ends), (float) side);
}

//==============================================================================
void drawGlow (juce::Graphics& g, const juce::Path& path, juce::Colour colour, float width)
{
    g.setColour (colour.withMultipliedAlpha (0.10f));
    g.strokePath (path, juce::PathStrokeType (width * 5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (colour.withMultipliedAlpha (0.22f));
    g.strokePath (path, juce::PathStrokeType (width * 2.6f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (colour);
    g.strokePath (path, juce::PathStrokeType (width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void drawKnob (juce::Graphics& g, juce::Rectangle<float> area, float position, float from, juce::Colour ring, float startAngle, float endAngle, bool enabled, bool over)
{
    const float size = juce::jmin (area.getWidth(), area.getHeight()), radius = size * 0.5f - 2.0f;
    const auto centre = area.getCentre();
    const float width = juce::jlimit (1.8f, 3.2f, size * 0.05f);
    const auto arc = [&] (float a, float b)
    {
        juce::Path path;
        path.addCentredArc (centre.x, centre.y, radius - width * 0.5f, radius - width * 0.5f, 0.0f, startAngle + juce::jmin (a, b) * (endAngle - startAngle), startAngle + juce::jmax (a, b) * (endAngle - startAngle), true);
        return path;
    };
    g.setColour (juce::Colours::white.withAlpha (0.16f));
    g.strokePath (arc (0.0f, 1.0f), juce::PathStrokeType (width, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    if (enabled && std::abs (position - from) > 0.002f)
        drawGlow (g, arc (from, position), over ? ring.brighter (0.25f) : ring, width);

    const float body = radius - width - juce::jmax (1.5f, size * 0.05f);
    const auto dome = juce::Rectangle<float> (body * 2.0f, body * 2.0f).withCentre (centre);
    // The ball itself: dark at its edge, with the page's light caught in the lower half.
    g.setGradientFill (juce::ColourGradient (ring.interpolatedWith (juce::Colours::white, 0.25f).withAlpha (enabled ? over ? 0.50f : 0.40f : 0.15f), centre.x + body * 0.15f, centre.y + body * 0.45f,
                                             lookOf (currentApp()).darkest.withAlpha (0.55f), centre.x - body * 0.6f, centre.y - body * 0.9f, true));
    g.fillEllipse (dome.reduced (0.5f));
    draw (g, dome, body, Piece::knob, juce::Colours::white, over ? 0.14f : 0.07f);
    const float angle = startAngle + position * (endAngle - startAngle);
    const auto dot = centre + juce::Point<float> (std::sin (angle), -std::cos (angle)) * (body * 0.60f);
    const float dotSize = juce::jlimit (3.0f, 7.0f, size * 0.085f);
    if (enabled)
    {
        g.setColour (juce::Colours::white.withAlpha (0.22f));
        g.fillEllipse (juce::Rectangle<float> (dotSize * 2.0f, dotSize * 2.0f).withCentre (dot));
    }
    g.setColour (juce::Colours::white.withAlpha (enabled ? 1.0f : 0.4f));
    g.fillEllipse (juce::Rectangle<float> (dotSize, dotSize).withCentre (dot));
}

void drawLight (juce::Graphics& g, juce::Point<float> centre, float size, juce::Colour colour, float level)
{
    level = unit (level);
    if (level > 0.02f)
    {
        const float reach = size * 1.5f;
        g.setGradientFill (juce::ColourGradient (colour.withAlpha (0.55f * level), centre, colour.withAlpha (0.0f), centre.translated (reach, 0.0f), true));
        g.fillEllipse (juce::Rectangle<float> (reach * 2.0f, reach * 2.0f).withCentre (centre));
    }
    const int step = juce::roundToInt (level * 8.0f);    // few enough pictures to keep them all
    draw (g, juce::Rectangle<float> (size, size).withCentre (centre), size * 0.5f, Piece::light, colour.withMultipliedBrightness (0.22f).interpolatedWith (colour, (float) step / 8.0f), 0.55f + 0.04f * (float) step);
}

void drawTube (juce::Graphics& g, juce::Rectangle<float> area, float level, float hold, juce::Colour colour)
{
    const float radius = area.getWidth() * 0.5f;
    draw (g, area, radius, Piece::tube);
    const auto inside = area.reduced (juce::jmin (1.5f, area.getWidth() * 0.18f));
    level = unit (level);
    if (level > 0.004f)
    {
        const auto lit = inside.withTop (inside.getBottom() - inside.getHeight() * level);
        const float r = juce::jmin (lit.getWidth(), lit.getHeight()) * 0.5f;
        g.setGradientFill (juce::ColourGradient (colour.brighter (0.55f), 0.0f, lit.getY(), colour.withMultipliedBrightness (0.55f), 0.0f, inside.getBottom(), false));
        g.fillRoundedRectangle (lit, r);
        g.setColour (juce::Colours::white.withAlpha (0.85f));
        g.fillRoundedRectangle (lit.withHeight (juce::jmin (lit.getHeight(), 2.0f)).reduced (lit.getWidth() * 0.12f, 0.0f), 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.22f));
        g.fillRoundedRectangle (lit.withWidth (lit.getWidth() * 0.32f).translated (lit.getWidth() * 0.14f, 0.0f).withTrimmedTop (r).withTrimmedBottom (r), 1.0f);
    }
    if (hold > 0.004f)
    {
        g.setColour (juce::Colours::white.withAlpha (0.75f));
        g.fillRect (inside.getX(), inside.getBottom() - inside.getHeight() * unit (hold), inside.getWidth(), 1.0f);
    }
}

//==============================================================================
juce::Image bendThroughDrops (const juce::Image& behind, const std::vector<Drop>& drops, float merge, float scale, juce::Colour tint, float body)
{
    auto source = juce::SoftwareImageType().convert (behind).convertedToFormat (juce::Image::ARGB);
    const int w = source.getWidth(), h = source.getHeight();
    juce::Image image (juce::Image::ARGB, w, h, true, juce::SoftwareImageType());
    if (drops.empty() || w < 2 || h < 2)
        return image;
    const juce::Image::BitmapData in (source, juce::Image::BitmapData::readOnly), out (image, juce::Image::BitmapData::writeOnly);
    const auto glass = rgbOf (tint);

    /** How far from the surface of the liquid, and which way is out: circles that flow into each other when they're near. */
    const auto surface = [&] (float x, float y)
    {
        Edge result { 1.0e6f, 0.0f, 0.0f };
        for (const auto& drop : drops)
        {
            const float dx = x - drop.centre.x, dy = y - drop.centre.y, length = std::sqrt (dx * dx + dy * dy) + 1.0e-4f, d = length - drop.radius;
            if (d > result.distance + merge)
                continue;
            if (result.distance > d + merge)
            {
                result = { d, dx / length, dy / length };
                continue;
            }
            const float q = unit (0.5f + 0.5f * (result.distance - d) / merge);
            result.distance = result.distance * (1.0f - q) + d * q - merge * q * (1.0f - q);
            result.x += (dx / length - result.x) * q;
            result.y += (dy / length - result.y) * q;
        }
        const float length = std::sqrt (result.x * result.x + result.y * result.y);
        if (length > 1.0e-3f)
        {
            result.x /= length;
            result.y /= length;
        }
        return result;
    };
    float biggest = 1.0f;
    juce::Rectangle<float> reach;
    for (const auto& drop : drops)
    {
        const auto box = juce::Rectangle<float> (drop.radius * 2.0f, drop.radius * 2.0f).withCentre (drop.centre);
        reach = reach.isEmpty() ? box : reach.getUnion (box);
        biggest = juce::jmax (biggest, drop.radius);
    }
    const auto box = (reach.expanded (merge * 0.5f + 8.0f) * scale).getSmallestIntegerContainer().getIntersection (image.getBounds());
    const float bevel = biggest * 0.95f, bend = biggest * 1.15f;
    const auto pick = [&] (float x, float y, int channel)
    {
        const int px = juce::jlimit (0, w - 1, juce::roundToInt (x)), py = juce::jlimit (0, h - 1, juce::roundToInt (y));
        const auto& c = *reinterpret_cast<const juce::PixelARGB*> (in.getPixelPointer (px, py));
        return (float) (channel == 0 ? c.getRed() : channel == 1 ? c.getGreen() : c.getBlue()) / 255.0f;
    };
    forRows (box.getY(), box.getBottom(), [&] (int y)
    {
        auto* line = reinterpret_cast<juce::PixelARGB*> (out.getLinePointer (y));
        for (int x = box.getX(); x < box.getRight(); ++x)
        {
            const float px = ((float) x + 0.5f) / scale, py = ((float) y + 0.5f) / scale;
            const auto edge = surface (px, py);
            const auto byte = [] (float v) { return (juce::uint8) juce::jlimit (0, 255, juce::roundToInt (v * 255.0f)); };
            const float cover = unit (0.5f - edge.distance * scale);
            const float shade = 0.42f * square (unit (1.0f - (edge.distance - 1.0f) / 8.0f)) * unit (0.45f + 0.55f * edge.y);
            if (cover <= 0.0f)
            {
                if (shade > 0.004f && edge.distance < 9.0f)
                    line[x].setARGB (byte (shade), 0, 0, 0);
                continue;
            }
            const float slope = slopeOf (edge.distance, bevel);
            const auto from = [&] (float spread, int channel) { return pick ((float) x - edge.x * slope * bend * spread * scale, (float) y - edge.y * slope * bend * spread * scale, channel); };
            Rgb colour { from (1.0f, 0), from (1.1f, 1), from (1.22f, 2) };
            colour = mix (colour * (1.0f - 0.35f * slope), glass, body);
            const float most = juce::jmax (colour.r, colour.g, colour.b) + 0.15f;
            colour = colour + (colour * (1.0f / most) + glass * 0.25f) * (caustic (edge.distance, edge.x, edge.y, bevel, 1.35f) * 1.5f);
            float light = rimLight (edge.distance, edge.x, edge.y, slope, 1.3f) * 0.72f;
            for (const auto& drop : drops)
                if (const float r = drop.radius; r > 2.5f)
                {
                    const float dx = (px - drop.centre.x + r * 0.36f) / 1.5f, dy = py - drop.centre.y + r * 0.46f, far = (dx * dx + dy * dy) / square (r * 0.13f);
                    if (far < 9.0f)
                        light += 0.8f * std::exp (-far);
                }
            colour = { unit (colour.r + light), unit (colour.g + light), unit (colour.b + light) };
            line[x].setARGB (byte (cover), byte (colour.r * cover), byte (colour.g * cover), byte (colour.b * cover));
        }
    });
    return image;
}

} // namespace glass
} // namespace root
