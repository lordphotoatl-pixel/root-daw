#include "Stomp.h"
#include "Display.h"
#include "devices/Chords.h"
#include "devices/Ranges.h"

namespace root
{

static constexpr int kBar = 36, kChordWidth = 168;
static void setUpTouch (juce::Slider& touch, LetterButton& ring);

/** Something to play on. Notes it starts keep sounding until it lets them go. */
class PlayView::Surface : public juce::Component,
                          public juce::SettableTooltipClient
{
public:
    explicit Surface (Context context) : c (context)    {}
    ~Surface() override    { releaseAll(); }

    /** How hard the keys are hit, from 0 to 1, and whether notes ring on after they're let go. */
    void setTouch (float newStrength, bool ringOn)
    {
        strength = newStrength;
        if (std::exchange (sustain, ringOn) && ! ringOn)
            releaseAll();
    }

    /** A chord button was pressed, or let go of. */
    virtual void chord (const Chord& chord, bool down) = 0;
    /** The chord to keep ready, or null for none. */
    virtual void hold (const Chord*)    {}
    virtual void setOctave (int)        {}
    virtual bool usesOctave() const     { return false; }
    virtual bool keepsChord() const     { return false; }
    virtual juce::String getHint() const = 0;
    virtual void tick()                 {}

    void releaseAll()
    {
        for (int pitch = 0; pitch < 128; ++pitch)
            if (held[(size_t) pitch])
                c.engine.playKey (pitch, 0.0f);
        held.reset();
    }

    /** Lights the notes the song is playing on this track right now. */
    void update()
    {
        auto next = c.view.typed;
        const auto& p = c.session.getProject();
        if (const auto* track = p.findTrack (c.view.selectedTrack); track != nullptr && c.engine.isPlaying())
        {
            const double now = c.playheadSeconds(), beat = 60.0 / p.bpm;
            for (const auto& clip : track->clips)
                if (clip.isNotes && now >= clip.start && now < clip.end())
                    for (const auto& note : clip.notes)
                        if (const double at = (now - clip.start + clip.offset) / beat - note.start; at >= 0.0 && at < note.length && juce::isPositiveAndBelow (note.pitch, 128))
                            next.set ((size_t) note.pitch);
        }
        if (next != song)
        {
            const auto fresh = next & ~song;
            song = next;
            started (fresh);
            repaint();
        }
        tick();
    }

protected:
    virtual void started (const std::bitset<128>&)    {}
    void press (int pitch, float velocity)
    {
        if (! juce::isPositiveAndBelow (pitch, 128))
            return;
        if (held[(size_t) pitch])
            c.engine.playKey (pitch, 0.0f);
        held.set ((size_t) pitch);
        c.engine.playKey (pitch, juce::jlimit (0.05f, 1.0f, velocity * 2.0f * strength));
        repaint();
    }
    void release (int pitch)
    {
        if (sustain)
            return;
        if (juce::isPositiveAndBelow (pitch, 128) && held[(size_t) pitch])
        {
            held.reset ((size_t) pitch);
            c.engine.playKey (pitch, 0.0f);
            repaint();
        }
    }
    bool isLit (int pitch) const    { return juce::isPositiveAndBelow (pitch, 128) && (held[(size_t) pitch] || song[(size_t) pitch]); }
    /** The key that plays something here, while the computer's keyboard does. */
    void drawLetter (juce::Graphics& g, char letter, juce::Rectangle<float> area, juce::Colour ink) const
    {
        if (letter == 0)
            return;
        const float size = juce::jmin (20.0f, area.getWidth() - 3.0f);
        const auto cap = area.withSizeKeepingCentre (size, juce::jmin (20.0f, size + 4.0f));
        if (size > 15.0f)
        {
            g.setColour (ink.withAlpha (0.16f));
            g.fillRoundedRectangle (cap, 5.0f);
            g.setColour (ink);
            g.drawRoundedRectangle (cap, 5.0f, 1.0f);
        }
        g.setColour (ink);
        g.setFont (font (juce::jlimit (9.0f, 13.0f, size), Weight::semibold));
        g.drawText (juce::String::charToString ((juce::juce_wchar) letter).toUpperCase(), cap.expanded (4.0f), juce::Justification::centred, false);
    }
    bool inKey (int pitch) const    { const auto& p = c.session.getProject(); return inScale (pitch, p.key, p.scale); }
    bool isKeyNote (int pitch) const    { return ((pitch - c.session.getProject().key) % 12 + 12) % 12 == 0; }

    Context c;
    std::bitset<128> held, song;
    float strength = 0.5f;
    bool sustain = false;
};

namespace
{

const juce::Colour kAccent { 0xffffc46b };    // the warm light behind the notes

//==============================================================================
/** The neck of a guitar or a bass, and the body end of it to strum on. */
class Strings : public PlayView::Surface
{
public:
    Strings (Context context, bool isBass, const juce::String& deviceId) : Surface (context), bass (isBass), hollow (deviceId == "stomp.acoustic")
    {
        if (bass)
            open.assign (kBassStrings.begin(), kBassStrings.end());
        else
            open.assign (kGuitarStrings.begin(), kGuitarStrings.end());
        frets.assign (open.size(), 0);
        sounding.assign (open.size(), -1);
        swing.assign (open.size(), 0.0f);
        setTooltip (bass ? "Click a fret to play it" : "Click a fret to play it. Drag up or down over the right-hand end to strum");
    }

    juce::String getHint() const override    { return bass ? "Pick a chord for its notes, or click the frets." : "Pick a chord, then drag across the strings on the right to strum it."; }
    bool keepsChord() const override         { return true; }

    void hold (const Chord* chord) override
    {
        if (chord == nullptr)
            frets.assign (open.size(), 0);
        else if (bass)
            frets = shapeFor (Chord { chord->root, { 0, 7, -1, -1 }, {} }, open, 3);
        else
            frets = shapeFor (*chord, open, chord->steps[2] < 0 ? 3 : 6);
        shaped = chord != nullptr;
        repaint();
    }
    void chord (const Chord& chord, bool down) override
    {
        if (! down)
            return;
        hold (&chord);
        // On a bass a chord button plays the root, on a guitar the whole chord. The instrument does the strumming.
        bool first = true;
        for (int s = 0; s < count(); ++s)
        {
            if (frets[(size_t) s] < 0 || (bass && ! first))
                quiet (s);
            else
            {
                pluck (s, frets[(size_t) s], 0.72f);
                first = false;
            }
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        lastY = e.y;
        lastTime = juce::Time::getMillisecondCounterHiRes();
        strumming = e.x >= bodyLeft();
        const int s = stringAt (e.y);
        if (strumming)
            strum (s, 0.7f);
        else if (s >= 0)
            pluck (pressed = s, fretAt (e.x), 0.78f);
    }
    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (strumming)
        {
            // Every string the mouse has crossed since last time sounds, harder the faster it went.
            const double now = juce::Time::getMillisecondCounterHiRes(), speed = std::abs (e.y - lastY) / std::max (4.0, now - lastTime);   // pixels per ms
            const float velocity = juce::jlimit (0.4f, 1.0f, 0.45f + 0.3f * (float) speed);
            for (int step = 0; step < count(); ++step)
            {
                const int s = e.y < lastY ? step : count() - 1 - step;   // the lowest string is at the bottom
                const float y = yOf (s);
                if ((y > (float) lastY && y <= (float) e.y) || (y < (float) lastY && y >= (float) e.y))
                    strum (s, velocity);
            }
            lastY = e.y;
            lastTime = now;
            return;
        }
        const int s = stringAt (e.y), fret = fretAt (e.x);
        if (s < 0 || pressed < 0)
            return;
        if (s != pressed)
        {
            quiet (pressed);
            pluck (pressed = s, fret, 0.7f);
        }
        else if (sounding[(size_t) s] != open[(size_t) s] + fret)
            pluck (s, fret, 0.6f);
    }
    void mouseUp (const juce::MouseEvent&) override
    {
        if (pressed >= 0)
            quiet (pressed);
        pressed = -1;
        strumming = false;
    }
    void mouseMove (const juce::MouseEvent& e) override
    {
        const juce::Point<int> now (e.x < bodyLeft() ? fretAt (e.x) : -1, stringAt (e.y));
        if (std::exchange (hovered, now) != now)
            repaint();
    }
    void mouseExit (const juce::MouseEvent&) override    { hovered = { -1, -1 }; repaint(); }

    void tick() override
    {
        bool moving = false;
        const auto now = juce::Time::getMillisecondCounter();
        for (int s = 0; s < count(); ++s)
        {
            auto& amount = swing[(size_t) s];
            moving = moving || amount > 0.02f;
            amount *= sounding[(size_t) s] >= 0 ? 0.985f : 0.86f;
            if (sounding[(size_t) s] >= 0 && s != pressed && now - pluckedAt[(size_t) s] > 6000)   // nobody's hand stays on the strings for ever
                quiet (s);
        }
        if (moving)
            repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat();
        const float neckEnd = (float) bodyLeft();
        // The body: dark glass, with the wood of the instrument glowing up through it
        const auto body = area.withLeft (neckEnd);
        const auto wood = hollow ? juce::Colour (0xffd08a3c) : bass ? juce::Colour (0xff9a5a2c) : juce::Colour (0xffc8402a);
        juce::Path outline;
        outline.addRoundedRectangle (body.getX(), body.getY(), body.getWidth(), body.getHeight(), 16.0f, 16.0f, false, true, false, true);
        g.setGradientFill (juce::ColourGradient (wood.withAlpha (0.55f), body.getCentreX(), body.getBottom(), wood.withMultipliedBrightness (0.25f).withAlpha (0.55f), body.getCentreX(), body.getY(), false));
        g.fillPath (outline);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.16f), 0.0f, body.getY(), juce::Colours::white.withAlpha (0.0f), 0.0f, body.getY() + body.getHeight() * 0.45f, false));
        g.fillPath (outline);
        if (hollow)
        {
            const auto hole = juce::Rectangle<float> (body.getHeight() * 0.84f, body.getHeight() * 0.84f).withCentre ({ body.getX() + body.getWidth() * 0.46f, body.getCentreY() });
            glass::draw (g, hole, hole.getWidth() * 0.5f, glass::Piece::well, juce::Colours::white, 0.8f);
            g.setColour (juce::Colours::white.withAlpha (0.25f));
            g.drawEllipse (hole.expanded (5.0f), 1.2f);
        }
        else
            for (const float x : { 0.26f, 0.66f })
            {
                const auto pickup = juce::Rectangle<float> (juce::jmin (34.0f, body.getWidth() * 0.2f), body.getHeight() * 0.88f).withCentre ({ body.getX() + body.getWidth() * x, body.getCentreY() });
                glass::draw (g, pickup, 12.0f, glass::Piece::card, juce::Colours::black, 0.55f);
                for (int s = 0; s < count(); ++s)
                    glass::drawLight (g, { pickup.getCentreX(), yOf (s) }, 7.0f, juce::Colours::white, 0.15f + 0.85f * juce::jmin (1.0f, swing[(size_t) s] * 1.6f));
            }

        // The neck: a long piece of dark glass, with bright frets and inlays
        const auto neck = area.withRight (neckEnd);
        juce::Path board;
        board.addRoundedRectangle (neck.getX(), neck.getY(), neck.getWidth(), neck.getHeight(), 16.0f, 16.0f, true, false, true, false);
        g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.62f), 0.0f, 0.0f, juce::Colours::black.withAlpha (0.34f), 0.0f, neck.getBottom(), false));
        g.fillPath (board);
        g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.10f), 0.0f, 0.0f, juce::Colours::white.withAlpha (0.0f), 0.0f, neck.getHeight() * 0.4f, false));
        g.fillPath (board);
        g.setColour (juce::Colours::white.withAlpha (0.85f));
        g.fillRoundedRectangle ((float) kNut - 4.0f, 0.0f, 5.0f, area.getHeight(), 2.0f);
        for (int fret = 1; fret <= kFrets; ++fret)
        {
            const float x = xOfFret (fret);
            g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.10f), x - 1.5f, 0.0f, juce::Colours::white.withAlpha (0.55f), x + 0.5f, 0.0f, false));
            g.fillRect (x - 1.5f, 0.0f, 2.5f, area.getHeight());
            const float middle = 0.5f * (x + xOfFret (fret - 1));
            if (fret == 12)
                for (const float y : { 0.25f, 0.75f })
                    glass::drawLight (g, { middle, area.getHeight() * y }, 9.0f, juce::Colours::white, 0.35f);
            else if (fret == 3 || fret == 5 || fret == 7 || fret == 9 || fret == 15)
                glass::drawLight (g, { middle, area.getHeight() * 0.5f }, 9.0f, juce::Colours::white, 0.35f);
        }

        const double time = juce::Time::getMillisecondCounterHiRes() * 0.001;
        for (int s = 0; s < count(); ++s)
        {
            const float y = yOf (s), thickness = bass ? 4.2f - 0.6f * (float) s : 2.9f - 0.36f * (float) s, wobble = swing[(size_t) s] * 3.4f;
            const int fret = sounding[(size_t) s] >= 0 ? sounding[(size_t) s] - open[(size_t) s] : 0;
            const float from = fret > 0 ? xOfFret (fret) : (float) kNut;
            const bool wound = bass || s < 3;
            g.setColour (juce::Colours::black.withAlpha (0.45f));
            g.fillRect (0.0f, y + thickness * 0.5f + 1.0f, area.getWidth(), 2.0f);
            const auto metal = wound ? juce::Colour (0xffd9c39a) : juce::Colour (0xffe9edf0);
            if (wobble > 0.15f)
            {
                g.setColour (metal.withAlpha (0.28f));
                juce::Path blur;
                blur.startNewSubPath (from, y);
                blur.quadraticTo ((from + area.getWidth()) * 0.5f, y - wobble * 2.0f, area.getWidth(), y);
                blur.quadraticTo ((from + area.getWidth()) * 0.5f, y + wobble * 2.0f, from, y);
                g.fillPath (blur);
            }
            juce::Path line;
            line.startNewSubPath (0.0f, y);
            line.lineTo (from, y);
            line.quadraticTo ((from + area.getWidth()) * 0.5f, y + wobble * (float) std::sin (time * 70.0 + s), area.getWidth(), y);
            g.setColour (metal);
            g.strokePath (line, juce::PathStrokeType (thickness));
            g.setColour (juce::Colours::white.withAlpha (0.35f));
            g.strokePath (line, juce::PathStrokeType (juce::jmax (0.6f, thickness * 0.3f)), juce::AffineTransform::translation (0.0f, -thickness * 0.25f));
        }

        // Where the notes of the song's key are
        for (int s = 0; s < count(); ++s)
            for (int fret = 1; fret <= kFrets; ++fret)
                if (const int pitch = open[(size_t) s] + fret; inKey (pitch) && c.session.getProject().scale != 4)
                {
                    g.setColour (kAccent.withAlpha (isKeyNote (pitch) ? 0.95f : 0.5f));
                    const float size = isKeyNote (pitch) ? 8.0f : 6.0f;
                    g.fillEllipse (juce::Rectangle<float> (size, size).withCentre ({ middleOf (fret), yOf (s) }));
                }

        // Fingers: the chord being held, what's sounding, and where the mouse is
        for (int s = 0; s < count(); ++s)
        {
            const int fret = frets[(size_t) s];
            if (shaped && fret < 0)
            {
                const auto cross = juce::Rectangle<float> (8.0f, 8.0f).withCentre ({ 13.0f, yOf (s) });
                g.setColour (juce::Colours::black.withAlpha (0.6f));
                g.fillEllipse (cross.expanded (4.0f));
                g.setColour (Colours::text.withAlpha (0.7f));
                g.drawLine ({ cross.getTopLeft(), cross.getBottomRight() }, 1.8f);
                g.drawLine ({ cross.getTopRight(), cross.getBottomLeft() }, 1.8f);
            }
            else if (shaped)
                finger (g, s, fret, isLit (open[(size_t) s] + fret) ? kAccent.brighter (0.5f) : kAccent, 1.0f);
        }
        for (int s = 0; s < count(); ++s)
            if (const int pitch = sounding[(size_t) s]; pitch >= 0 && ! (shaped && pitch - open[(size_t) s] == frets[(size_t) s]))
                finger (g, s, pitch - open[(size_t) s], juce::Colours::white, 1.0f);
        for (int pitch = 0; pitch < 128; ++pitch)
            if (song[(size_t) pitch] && std::find (sounding.begin(), sounding.end(), pitch) == sounding.end())
                for (int s = count() - 1; s >= 0; --s)   // the lowest place on the neck that has it
                    if (const int fret = pitch - open[(size_t) s]; fret >= 0 && fret <= kFrets)
                    {
                        finger (g, s, fret, juce::Colour (0xffffe2a8), 1.0f);
                        break;
                    }
        if (hovered.x >= 0 && hovered.y >= 0 && pressed < 0)
            finger (g, hovered.y, hovered.x, juce::Colours::white, 0.45f);
    }

private:
    static constexpr int kNut = 30, kFrets = 15;

    int count() const           { return (int) open.size(); }
    int bodyLeft() const        { return getWidth() - juce::jlimit (90, 250, getWidth() / 5); }
    float yOf (int s) const     { return (float) getHeight() * (1.0f - ((float) s + 0.5f) / (float) count()); }
    int stringAt (int y) const  { return juce::jlimit (0, count() - 1, (int) ((1.0f - (float) y / (float) getHeight()) * (float) count())); }
    /** Frets get closer together towards the body, though not as much as on a real neck, so the high ones can still be clicked. */
    float xOfFret (int fret) const
    {
        const auto place = [] (double f) { return 1.0 - std::exp2 (-f / 26.0); };
        return (float) kNut + (float) (place (fret) / place (kFrets)) * (float) (bodyLeft() - kNut - 6);
    }
    float middleOf (int fret) const    { return fret <= 0 ? 13.0f : 0.5f * (xOfFret (fret) + xOfFret (fret - 1)) + 2.0f; }
    int fretAt (int x) const
    {
        for (int fret = 1; fret <= kFrets; ++fret)
            if (x < (int) xOfFret (fret))
                return x < kNut ? 0 : fret;
        return kFrets;
    }
    void finger (juce::Graphics& g, int s, int fret, juce::Colour colour, float alpha) const
    {
        const auto dot = juce::Rectangle<float> (23.0f, 23.0f).withCentre ({ middleOf (fret), yOf (s) });
        g.setColour (juce::Colours::black.withAlpha (0.45f * alpha));
        g.fillEllipse (dot.translated (0.0f, 1.5f));
        g.setColour (colour.withAlpha (alpha));
        if (fret == 0)
        {
            g.setColour (juce::Colours::black.withAlpha (0.75f * alpha));
            g.fillEllipse (dot);
            g.setColour (colour.withAlpha (alpha));
            g.drawEllipse (dot.reduced (1.0f), 1.8f);
        }
        else
            g.fillEllipse (dot);
        g.setColour (fret == 0 ? colour.withAlpha (alpha) : juce::Colours::black.withAlpha (0.85f * alpha));
        g.setFont (font (12.0f, Weight::semibold));
        g.drawText (noteName (open[(size_t) s] + fret).retainCharacters ("ABCDEFG#"), dot, juce::Justification::centred, false);
    }

    void pluck (int s, int fret, float velocity)
    {
        const int pitch = open[(size_t) s] + fret;
        quiet (s);
        for (int other = 0; other < count(); ++other)   // the same note on two strings is one note to the instrument
            if (sounding[(size_t) other] == pitch)
                sounding[(size_t) other] = -1;
        press (pitch, velocity);
        sounding[(size_t) s] = pitch;
        swing[(size_t) s] = velocity;
        pluckedAt[(size_t) s] = juce::Time::getMillisecondCounter();
    }
    void strum (int s, float velocity)
    {
        if (s >= 0 && frets[(size_t) s] >= 0)
            pluck (s, frets[(size_t) s], velocity);
    }
    void quiet (int s)
    {
        if (sounding[(size_t) s] >= 0)
            release (std::exchange (sounding[(size_t) s], -1));
    }
    void started (const std::bitset<128>& fresh) override
    {
        for (int s = count() - 1; s >= 0; --s)
            for (int fret = 0; fret <= 4; ++fret)
                if (const auto pitch = (size_t) (open[(size_t) s] + fret); fresh[pitch])
                    swing[(size_t) s] = 0.7f;
    }

    const bool bass, hollow;
    std::vector<int> open, frets, sounding;   // the open strings, where the fingers are, and the pitch each string is playing
    std::vector<float> swing;
    std::array<std::uint32_t, 6> pluckedAt {};
    juce::Point<int> hovered { -1, -1 };
    int pressed = -1, lastY = 0;
    double lastTime = 0.0;
    bool strumming = false, shaped = false;
};

//==============================================================================
/** A piano keyboard. The further down a key it's clicked, the harder it plays. */
class Keys : public PlayView::Surface
{
public:
    using Surface::Surface;
    juce::String getHint() const override    { return "Click nearer the front of a key to play harder. Drag to slide along."; }
    bool usesOctave() const override         { return true; }
    void setOctave (int o) override
    {
        if (const int now = juce::jlimit (0, 108 - 12 * kOctaves + 12, 12 * (o + 1) - 12); std::exchange (first, now) != now)
        {
            releaseAll();
            repaint();
        }
    }

    void chord (const Chord& chord, bool down) override
    {
        for (const int pitch : std::exchange (chordNotes, {}))
            release (pitch);
        if (! down)
            return;
        for (const int step : chord.steps)
            if (step >= 0)
                press (first + 12 + chord.root + step, 0.72f), chordNotes.push_back (first + 12 + chord.root + step);
        press (first + chord.root, 0.7f);   // and the root below it
        chordNotes.push_back (first + chord.root);
    }

    void mouseDown (const juce::MouseEvent& e) override    { play (e); }
    void mouseDrag (const juce::MouseEvent& e) override    { play (e); }
    void mouseUp (const juce::MouseEvent&) override        { release (std::exchange (sounding, -1)); }

    void paint (juce::Graphics& g) override
    {
        const auto light = accent() == lookOf (App::stomp).accent ? kAccent : accent();
        for (const bool black : { false, true })
            for (int pitch = first; pitch <= last(); ++pitch)
                if (isBlack (pitch) == black)
                {
                    const auto key = keyArea (pitch).reduced (1.0f, 0.0f).withTrimmedTop (-8.0f).withTrimmedBottom (2.0f);
                    const bool lit = isLit (pitch);
                    const float round = black ? 6.0f : 9.0f;
                    const auto shade = black ? juce::Colour (0xff0a0c0d) : juce::Colour (0xffe9f0ee);
                    const auto top = lit ? shade.interpolatedWith (light, 0.55f) : shade.withAlpha (black ? 0.86f : 0.42f), bottom = lit ? light : shade.withAlpha (black ? 0.70f : 0.86f);
                    if (black)
                    {
                        g.setColour (juce::Colours::black.withAlpha (0.4f));
                        g.fillRoundedRectangle (key.translated (2.0f, 3.0f), round);
                    }
                    g.setGradientFill (juce::ColourGradient (top, 0.0f, 0.0f, bottom, 0.0f, key.getBottom(), false));
                    g.fillRoundedRectangle (key, round);
                    glass::draw (g, key, round, glass::Piece::key, juce::Colours::white, 0.0f);
                    mark (g, pitch, keyArea (pitch), black ? light : light.withMultipliedBrightness (0.7f));
                    const auto letter = Typist::keyOfPitch (c, pitch);
                    const bool low = getHeight() < 110;    // then there's only room for one line at the front of the keys
                    drawLetter (g, letter, keyArea (pitch).withTrimmedBottom (black ? (low ? 4.0f : 26.0f) : low ? 6.0f : 48.0f).removeFromBottom (low ? 18.0f : 24.0f), black ? juce::Colours::white : juce::Colours::black.withAlpha (0.75f));
                    if (! black && pitch % 12 == 0 && ! (low && letter != 0))
                    {
                        g.setColour (juce::Colours::black.withAlpha (0.6f));
                        g.setFont (font (12.5f, Weight::medium));
                        g.drawText (noteName (pitch), keyArea (pitch).withTrimmedBottom (8.0f).removeFromBottom (16.0f), juce::Justification::centred, false);
                    }
                }
    }

private:
    static constexpr int kOctaves = 4;
    static bool isBlack (int pitch)    { return (0b010101001010 >> (pitch % 12)) & 1; }
    int last() const                   { return juce::jmin (127, first + 12 * kOctaves); }
    static int whiteBefore (int pitch)
    {
        static constexpr std::array<int, 12> kWhite { 0, 1, 1, 2, 2, 3, 4, 4, 5, 5, 6, 6 };
        return pitch / 12 * 7 + kWhite[(size_t) (pitch % 12)];
    }
    juce::Rectangle<float> keyArea (int pitch) const
    {
        const float width = (float) getWidth() / (float) (7 * kOctaves + 1), x = (float) (whiteBefore (pitch) - whiteBefore (first)) * width;
        return isBlack (pitch) ? juce::Rectangle<float> (x - width * 0.3f, 0.0f, width * 0.6f, (float) getHeight() * 0.62f) : juce::Rectangle<float> (x, 0.0f, width, (float) getHeight());
    }
    void mark (juce::Graphics& g, int pitch, juce::Rectangle<float> key, juce::Colour colour) const
    {
        if (! inKey (pitch) || c.session.getProject().scale == 4)
            return;
        const float size = isKeyNote (pitch) ? 8.0f : 5.0f;
        g.setColour (colour.withAlpha (isKeyNote (pitch) ? 0.9f : 0.45f));
        g.fillEllipse (juce::Rectangle<float> (size, size).withCentre ({ key.getCentreX(), key.getBottom() - (isBlack (pitch) ? 12.0f : 32.0f) }));
    }
    void play (const juce::MouseEvent& e)
    {
        const auto at = e.position;
        int pitch = -1;
        for (int k = first; k <= last(); ++k)
            if (keyArea (k).contains (at) && (pitch < 0 || isBlack (k)))
                pitch = k;
        if (pitch < 0 || pitch == sounding)
            return;
        release (sounding);
        press (sounding = pitch, juce::jlimit (0.3f, 1.0f, 0.3f + 0.75f * at.y / keyArea (pitch).getHeight()));
    }

    int first = 48, sounding = -1;
    std::vector<int> chordNotes;
};

//==============================================================================
/** Sixteen rubber pads: the pieces of a drum kit, or the notes of the song's key. */
class Pads : public PlayView::Surface
{
public:
    Pads (Context context, bool isKit) : Surface (context), kit (isKit)    {}
    juce::String getHint() const override    { return "Click nearer the middle of a pad to hit it harder."; }
    bool usesOctave() const override         { return ! kit; }
    void setOctave (int o) override
    {
        if (std::exchange (octave, o) != o)
        {
            releaseAll();
            repaint();
        }
    }

    void chord (const Chord& chord, bool down) override
    {
        for (const int pitch : std::exchange (chordNotes, {}))
            release (pitch);
        if (down && ! kit)
            for (const int step : chord.steps)
                if (step >= 0)
                    press (12 * (octave + 1) + chord.root + step, 0.72f), chordNotes.push_back (12 * (octave + 1) + chord.root + step);
    }

    void mouseDown (const juce::MouseEvent& e) override    { hit (e); }
    void mouseDrag (const juce::MouseEvent& e) override    { hit (e); }
    void mouseUp (const juce::MouseEvent&) override        { sounding = -1; releaseAll(); }

    void started (const std::bitset<128>& fresh) override
    {
        for (int i = 0; i < 16; ++i)
            if (const int pitch = pitchOf (i); juce::isPositiveAndBelow (pitch, 128) && fresh[(size_t) pitch])
                glow[(size_t) i] = 0.8f;
    }
    void tick() override
    {
        for (auto& level : glow)
            if (level > 0.01f)
            {
                level *= 0.88f;
                repaint();
            }
    }

    void paint (juce::Graphics& g) override
    {
        for (int i = 0; i < 16; ++i)
        {
            const auto pad = padArea (i).reduced (4.0f);
            const int pitch = pitchOf (i);
            const float level = juce::jmax (glow[(size_t) i], isLit (pitch) && ! kit ? 0.7f : 0.0f);
            const auto family = kit ? juce::Colour (std::array { 0xffff6a4du, 0xffffb340u, 0xff8fd44au, 0xff6fb7ffu }[(size_t) (i / 4)]) : isKeyNote (pitch) ? kAccent : Colours::stomp;
            const float round = juce::jmin (18.0f, pad.getHeight() * 0.3f);
            g.setGradientFill (juce::ColourGradient (family.withAlpha (0.07f + 0.35f * level), 0.0f, pad.getY(), family.withAlpha (0.24f + 0.7f * level), 0.0f, pad.getBottom(), false));
            g.fillRoundedRectangle (pad, round);
            if (level > 0.02f)
            {
                g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.7f * level), pad.getCentre(), family.withAlpha (0.0f), pad.getCentre().translated (pad.getWidth() * 0.5f, 0.0f), true));
                g.fillRoundedRectangle (pad, round);
            }
            glass::draw (g, pad, round, glass::Piece::button, juce::Colours::white, 0.05f);
            g.setColour (Colours::text);
            g.setFont (font (14.0f, Weight::medium));
            g.drawText (kit ? juce::String (kKitPads[(size_t) i].second) : noteName (pitch), pad.reduced (14.0f, 4.0f).withTrimmedRight (c.view.typeToPlay ? 18.0f : 0.0f), juce::Justification::centredLeft, true);
            drawLetter (g, Typist::keyOfPad (c, i), pad.withTrimmedRight (8.0f).removeFromRight (24.0f), Colours::text);
        }
    }

private:
    int pitchOf (int i) const    { return pitchOfPad (c, i, kit); }
    /** The first pad is at the bottom left, as on every pad controller. */
    juce::Rectangle<float> padArea (int i) const
    {
        const float width = (float) getWidth() / 4.0f, height = (float) getHeight() / 4.0f;
        return { (float) (i % 4) * width, (float) (3 - i / 4) * height, width, height };
    }
    void hit (const juce::MouseEvent& e)
    {
        for (int i = 0; i < 16; ++i)
            if (const auto pad = padArea (i); pad.contains (e.position) && i != sounding)
            {
                releaseAll();
                sounding = i;
                const float away = juce::jmin (1.0f, juce::jmax (std::abs (e.position.x - pad.getCentreX()) / pad.getWidth(), std::abs (e.position.y - pad.getCentreY()) / pad.getHeight()) * 2.0f);
                press (pitchOf (i), 1.0f - 0.55f * away);
                glow[(size_t) i] = 1.0f;
            }
    }

    const bool kit;
    int octave = 3, sounding = -1;
    std::array<float, 16> glow {};
    std::vector<int> chordNotes;
};

} // namespace

//==============================================================================
PlayView::PlayView (Context context) : c (context)
{
    setTitle ("Play it here");
    setHelpText ("Strum the strings, press the keys or hit the pads with the mouse. The chord buttons stay in the key of the song");
    kind.addItemList ({ "Best fit", "Guitar", "Bass", "Keys", "Pads" }, 1);
    kind.setSelectedId (1, juce::dontSendNotification);
    kind.setTooltip ("What to play on. Best fit goes by the instrument on the track");
    kind.onChange = [this] { c.view.playOn = kind.getSelectedItemIndex(); chooseSurface(); c.view.sendChangeMessage(); };
    style.addItemList ({ "Chords", "Sevenths", "Power chords" }, 1);
    style.setSelectedId (1, juce::dontSendNotification);
    style.setTooltip ("Which chords the buttons play");
    style.onChange = [this] { c.view.chordStyle = juce::jmax (0, style.getSelectedItemIndex()); updateChords(); };
    key.addItemList (juce::StringArray::fromTokens (kKeyNames, "|", {}), 1);
    key.setTooltip ("The key of the song. The chords and the marked notes follow it");
    key.onChange = [this] { c.session.edit ([this] (Project& p) { p.key = key.getSelectedItemIndex(); }); };
    scale.addItemList (juce::StringArray::fromTokens (kScaleNames, "|", {}), 1);
    scale.setTooltip ("The scale of the song");
    scale.onChange = [this] { c.session.edit ([this] (Project& p) { p.scale = scale.getSelectedItemIndex(); }); };
    lower.setTooltip ("An octave lower");
    higher.setTooltip ("An octave higher");
    lower.onClick = [this] { c.view.setPlaying (c.view.playOctave - 1, c.view.touch, c.view.ring); };
    higher.onClick = [this] { c.view.setPlaying (c.view.playOctave + 1, c.view.touch, c.view.ring); };
    find.onClick = [this] { onFindInstrument(); };
    setUpTouch (touch, ring);
    touch.onValueChange = ring.onClick = [this] { c.view.setPlaying (c.view.playOctave, (float) touch.getValue(), ring.getToggleState()); surface->setTouch (c.view.touch, c.view.ring); };
    for (auto* child : std::initializer_list<juce::Component*> { &picker, &kind, &style, &key, &scale, &lower, &higher, &touch, &ring })
        addAndMakeVisible (child);
    addChildComponent (find);
    for (int i = 0; i < 8; ++i)
    {
        struct ChordButton : juce::TextButton
        {
            std::function<void (bool)> onHold;
            bool down = false;
            void buttonStateChanged() override
            {
                if (std::exchange (down, isDown()) != down)
                    onHold (down);
            }
        };
        auto button = std::make_unique<ChordButton>();
        button->setColour (juce::TextButton::buttonOnColourId, kAccent.withAlpha (0.55f));
        button->setColour (juce::TextButton::textColourOnId, Colours::text);
        button->onHold = [this, i] (bool down)
        {
            const auto& p = c.session.getProject();
            const auto all = chordsOfKey (p.key, p.scale, (ChordStyle) juce::jmax (0, style.getSelectedItemIndex()));
            if (i < 7)
                surface->chord (all[(size_t) i], down);
            else if (down)
            {
                surface->releaseAll();
                surface->hold (nullptr);
            }
            if (down)
                chosenChord = surface->keepsChord() && i < 7 ? i : -1;
            for (int k = 0; k < 7; ++k)
                chords[(size_t) k]->setToggleState (k == chosenChord, juce::dontSendNotification);
        };
        addAndMakeVisible (*button);
        chords.push_back (std::move (button));
    }
    chords[7]->setButtonText ("None");
    chords[7]->setTooltip ("Let go of the chord");
    c.session.addChangeListener (this);
    c.view.addChangeListener (this);
    chooseSurface();
    keepKeyboardFree (*this);
    startTimerHz (40);
}

PlayView::~PlayView()
{
    c.view.removeChangeListener (this);
    c.session.removeChangeListener (this);
}

void PlayView::visibilityChanged()
{
    if (isVisible())
        changeListenerCallback (nullptr);
    else
        surface->releaseAll();
}

void PlayView::changeListenerCallback (juce::ChangeBroadcaster*)
{
    if (! isVisible())
        return;
    chooseSurface();
    surface->setOctave (c.view.playOctave);
    surface->setTouch (c.view.touch, c.view.ring);
    touch.setValue (c.view.touch, juce::dontSendNotification);
    ring.setToggleState (c.view.ring, juce::dontSendNotification);
    updateChords();
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    find.setVisible (track != nullptr && ! track->hasInstrument());
    resized();
    repaint();
    surface->repaint();
}

void PlayView::chooseSurface()
{
    const auto* instrument = getChosenInstrument (c);
    const auto device = instrument != nullptr ? instrument->id : juce::String();
    const auto on = getPlayedOn (c);
    const juce::String wanted = on == PlayedOn::strings ? "strings" : on == PlayedOn::bass ? "bass" : on == PlayedOn::keys ? "keys" : "pads";
    const bool sameTrack = std::exchange (shownTrack, c.view.selectedTrack) == shownTrack;
    if (surface != nullptr && ! sameTrack)
        surface->releaseAll();
    if (surface != nullptr && wanted == shownKind && device == shownDevice)
        return;
    shownKind = wanted;
    shownDevice = device;
    surface.reset();   // lets go of its notes first
    if (wanted == "strings" || wanted == "bass")
        surface = std::make_unique<Strings> (c, wanted == "bass", device);
    else if (wanted == "pads")
        surface = std::make_unique<Pads> (c, on == PlayedOn::kit);
    else
        surface = std::make_unique<Keys> (c);
    surface->setOctave (c.view.playOctave);
    surface->setTouch (c.view.touch, c.view.ring);
    addAndMakeVisible (*surface);
    keepKeyboardFree (*surface);
    chosenChord = -1;
    chordNames.clear();
    updateChords();
    resized();
    repaint();
}

void PlayView::updateChords()
{
    const auto& p = c.session.getProject();
    const auto all = chordsOfKey (p.key, p.scale, (ChordStyle) juce::jmax (0, style.getSelectedItemIndex()));
    key.setSelectedItemIndex (p.key, juce::dontSendNotification);
    scale.setSelectedItemIndex (p.scale, juce::dontSendNotification);
    juce::String names;
    for (int i = 0; i < 7; ++i)
    {
        chords[(size_t) i]->setButtonText (all[(size_t) i].name);
        names << all[(size_t) i].name << "|";
    }
    if (std::exchange (chordNames, names) != names)   // another key, or other chords: the fingers come off
    {
        chosenChord = -1;
        surface->hold (nullptr);
    }
    const bool drums = shownDevice == "stomp.drums" && shownKind == "pads";
    for (int i = 0; i < 8; ++i)
    {
        chords[(size_t) i]->setToggleState (i == chosenChord, juce::dontSendNotification);
        chords[(size_t) i]->setVisible (! drums && (i < 7 || surface->keepsChord()));
    }
    style.setVisible (! drums);
    for (auto* button : { &lower, &higher })
        button->setVisible (surface->usesOctave());
}

void PlayView::timerCallback()
{
    if (isShowing())
        surface->update();
}

void PlayView::paint (juce::Graphics& g)
{
    const auto* track = c.session.getProject().findTrack (c.view.selectedTrack);
    auto heading = getLocalBounds().removeFromTop (kBar).withLeft (picker.getRight() + 8).withRight (find.isVisible() ? find.getX() - 10 : touch.isVisible() ? touch.getX() - 52 : getWidth() - 6);
    if (track == nullptr)
    {
        g.setColour (Colours::muted);
        g.setFont (font (15.0f));
        g.drawText ("Pick a track to play.", heading, juce::Justification::centredRight, true);
        return;
    }
    if (surface->usesOctave() && octaveArea.getWidth() > 60)
    {
        g.setColour (Colours::muted);
        g.setFont (font (14.0f));
        g.drawText ("Octave " + juce::String (c.view.playOctave), octaveArea, juce::Justification::centred, false);
    }
    if (touch.isVisible())
    {
        g.setFont (font (13.5f));
        g.setColour (Colours::muted);
        g.drawText ("Touch", touch.getBounds().withX (touch.getX() - 46).withWidth (44), juce::Justification::centredLeft, false);
    }
    if (heading.getWidth() < 130)
        return;    // a word or two of it helps nobody
    g.setFont (font (14.0f));
    g.setColour (find.isVisible() ? kAccent : Colours::muted);
    g.drawText (find.isVisible() ? juce::String ("Nothing here plays notes yet") : surface->getHint(), heading, juce::Justification::centredRight, true);
}

void PlayView::resized()
{
    auto area = getLocalBounds();
    auto top = area.removeFromTop (kBar).reduced (0, 3);
    picker.setBounds (top.removeFromLeft (juce::jmin (220, top.getWidth() / 2)));
    find.setBounds (top.withLeft (top.getRight() - 160));
    const bool room = ! find.isVisible() && top.getWidth() >= 200;
    touch.setVisible (room);
    ring.setVisible (room);
    ring.setBounds (top.removeFromRight (58).withSizeKeepingCentre (58, 26));
    top.removeFromRight (6);
    touch.setBounds (top.removeFromRight (86));
    auto bar = area.removeFromTop (kBar).reduced (0, 4);
    const int spare = juce::jmax (0, bar.getWidth() - 460);
    kind.setBounds (bar.removeFromLeft (100 + juce::jmin (30, spare / 3)));
    bar.removeFromLeft (8);
    key.setBounds (bar.removeFromLeft (62));
    bar.removeFromLeft (4);
    scale.setBounds (bar.removeFromLeft (112));
    higher.setBounds (bar.removeFromRight (28));
    octaveArea = bar.removeFromRight (bar.getWidth() >= 110 ? 76 : bar.getWidth() >= 32 ? 4 : 0);
    lower.setBounds (bar.removeFromRight (28));

    if (! (shownDevice == "stomp.drums" && shownKind == "pads"))
    {
        // In a row when it's wide enough to read them.
        auto row = area.removeFromTop (juce::jlimit (32, 44, area.getHeight() / 6)).reduced (0, 2);
        style.setBounds (row.getWidth() < 470 ? juce::Rectangle<int>() : row.removeFromLeft (112).withSizeKeepingCentre (112, 28));
        if (style.getWidth() > 0)
            row.removeFromLeft (6);
        const int count = surface != nullptr && surface->keepsChord() ? 8 : 7;
        for (int i = 0; i < 8; ++i)
            chords[(size_t) i]->setBounds (juce::Rectangle<int>::leftTopRightBottom (row.getX() + row.getWidth() * juce::jmin (i, count - 1) / count, row.getY(), row.getX() + row.getWidth() * juce::jmin (i + 1, count) / count, row.getBottom()).reduced (2, 0));
    }
    area.removeFromTop (4);
    if (surface != nullptr)
        surface->setBounds (area);
}

//==============================================================================
/** The two controls for how keys are hit. */
static void setUpTouch (juce::Slider& touch, LetterButton& ring)
{
    touch.setSliderStyle (juce::Slider::LinearHorizontal);
    touch.setTextBoxStyle (juce::Slider::NoTextBox, true, 0, 0);
    touch.setRange (0.1, 1.0);
    touch.setValue (0.5, juce::dontSendNotification);
    touch.setDoubleClickReturnValue (true, 0.5);
    touch.setTitle ("Touch");
    touch.textFromValueFunction = [] (double value) { return juce::String (juce::roundToInt (value * 100.0)) + "%"; };
    touch.setTooltip ("How hard the notes are played, here and from the computer's keyboard");
    ring.setClickingTogglesState (true);
}

/** Keys all along the bottom of a page, playing the selected track. */
class KeyStrip : public juce::Component, private juce::Timer, private juce::ChangeListener
{
public:
    explicit KeyStrip (Context context) : keys (context), c (context)
    {
        setTitle ("Keys");
        setHelpText ("Play the chosen track with the mouse. F2 lets the computer keyboard play it too");
        for (auto* button : { &lower, &higher })
            addAndMakeVisible (button);
        lower.onClick = [this] { c.view.setPlaying (c.view.playOctave - 1, c.view.touch, c.view.ring); };
        higher.onClick = [this] { c.view.setPlaying (c.view.playOctave + 1, c.view.touch, c.view.ring); };
        addAndMakeVisible (keys);
        setUpTouch (touch, ring);
        touch.onValueChange = ring.onClick = [this] { c.view.setPlaying (c.view.playOctave, (float) touch.getValue(), ring.getToggleState()); keys.setTouch (c.view.touch, c.view.ring); };
        addAndMakeVisible (touch);
        addAndMakeVisible (ring);
        keepKeyboardFree (*this);
        c.view.addChangeListener (this);
        changeListenerCallback (nullptr);
        startTimerHz (40);
    }
    ~KeyStrip() override    { c.view.removeChangeListener (this); }
    void resized() override
    {
        auto area = getLocalBounds();
        auto side = area.removeFromLeft (128);
        auto top = side.removeFromTop (side.getHeight() / 2);
        lower.setBounds (top.removeFromLeft (32).withSizeKeepingCentre (30, 30));
        higher.setBounds (top.removeFromLeft (32).withSizeKeepingCentre (30, 30));
        ring.setBounds (top.withTrimmedLeft (4).withSizeKeepingCentre (54, 26));
        side.removeFromLeft (2);
        caption = side.removeFromLeft (42);
        touch.setBounds (side);
        keys.setBounds (area.withTrimmedLeft (4));
    }

    void paint (juce::Graphics& g) override
    {
        g.setFont (font (13.5f));
        g.setColour (Colours::muted);
        g.drawText ("Touch", caption, juce::Justification::centredLeft, false);
    }

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        keys.setOctave (c.view.playOctave);
        keys.setTouch (c.view.touch, c.view.ring);
        touch.setValue (c.view.touch, juce::dontSendNotification);
        ring.setToggleState (c.view.ring, juce::dontSendNotification);
        keys.repaint();
    }
    void timerCallback() override
    {
        if (isShowing())
            keys.update();
        else
            keys.releaseAll();
    }
    Keys keys;
    Context c;
    IconButton lower { Icon::back, "An octave lower" }, higher { Icon::forward, "An octave higher" };
    juce::Slider touch;
    LetterButton ring { "Hold", "Notes ring on until they're played again, or this is off", Colours::text };
    juce::Rectangle<int> caption;
};

std::unique_ptr<juce::Component> makeKeyStrip (Context context)    { return std::make_unique<KeyStrip> (context); }

} // namespace root
