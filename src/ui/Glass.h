#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <vector>

namespace root
{

/** The four Wordsmith programs in here. Each has its own logo and its own light. */
enum class App { root, kiln, echo, stomp };

/** What a program looks like: the colour of its light, and the dark glass its panels are made of. */
struct Look
{
    const char* name;
    juce::Colour accent, tile, dark, darkest;
};
const Look& lookOf (App);

/** The program whose page is open. Everything made of glass takes its light from it. */
App currentApp();
void setCurrentApp (App);
inline juce::Colour accent()    { return lookOf (currentApp()).accent; }

/** A program's logo, filled with one colour. */
void drawLogo (juce::Graphics&, App, juce::Rectangle<float> area, juce::Colour);
/** The logo on its own square of coloured glass, as on the launcher. */
void drawLogoTile (juce::Graphics&, App, juce::Rectangle<float> area, float margin = 0.235f);

namespace glass
{

/** The big sheets that make up a window. They really bend and blur what's behind them, so they're worked out
    once for each size of window and kept as a picture. */
struct Slab
{
    enum Kind { window, panel, pill, well } kind;
    juce::Rectangle<float> area;
    float radius;
    bool operator== (const Slab&) const = default;
};

class Backdrop
{
public:
    /** Draws the sheets on the current program's background. A coarse picture is much quicker, for while things
        are being resized: paint again afterwards for the sharp one. */
    void paint (juce::Graphics&, juce::Rectangle<int> area, const std::vector<Slab>& slabs, bool coarse = false);
    void clear()    { pictures.clear(); }

private:
    struct Picture { App app; juce::Rectangle<int> area; float scale; std::vector<Slab> slabs; juce::Image image; };
    std::vector<Picture> pictures;    // the last used is last
};

/** Works out one picture. Used by Backdrop, and on its own for the logo sheet and the installer. */
juce::Image renderBackdrop (App, int width, int height, float scale, const std::vector<Slab>&);

/** Small things made of glass. They're lit the same way as the sheets but let what's under them show straight through,
    so they can lie on anything that moves. */
enum class Piece { button, on, pill, knob, cap, well, tube, light, clip, pedal, card, key };

/** Draws one. The tint is the colour of the glass itself, and body how much of it there is (negative: as usual for the piece). */
void draw (juce::Graphics&, juce::Rectangle<float>, float radius, Piece, juce::Colour tint = juce::Colours::white, float body = -1.0f);

/** A glass dome with a ring of light round it, from `from` to `to` (0 to 1), and a bright dot where it points. */
void drawKnob (juce::Graphics&, juce::Rectangle<float> area, float position, float from, juce::Colour ring, float startAngle, float endAngle, bool enabled = true, bool over = false);

/** A light under a glass bead: on, off, or part way. */
void drawLight (juce::Graphics&, juce::Point<float> centre, float size, juce::Colour, float level);

/** A line with light coming off it. */
void drawGlow (juce::Graphics&, const juce::Path&, juce::Colour, float width);

/** A glass tube with light standing in it, level 0 to 1 and a line at hold. */
void drawTube (juce::Graphics&, juce::Rectangle<float>, float level, float hold, juce::Colour);

/** Drops of clear liquid that run together and bend the picture under them. */
struct Drop { juce::Point<float> centre; float radius; };
/** What's under the drops comes in `behind`, the same size as the result will be. merge says from how far drops pull at each other. */
juce::Image bendThroughDrops (const juce::Image& behind, const std::vector<Drop>& drops, float merge, float scale, juce::Colour tint = juce::Colours::white, float body = 0.08f);

/** Whether moving things made of liquid are drawn. A choice in the settings, for slow computers. */
bool isLively();
void setLively (bool);

} // namespace glass
} // namespace root
