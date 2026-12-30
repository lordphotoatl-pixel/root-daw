#include "Typing.h"
#include "devices/Chords.h"
#if JUCE_MAC
 #include "MacWindow.h"
#endif

namespace root
{

const DeviceInfo* getChosenInstrument (const Context& c)
{
    if (const auto* track = c.session.getProject().findTrack (c.view.selectedTrack))
        for (const auto& device : track->devices)
            if (const auto* info = findDevice (device.type); info != nullptr && info->kind == DeviceKind::instrument)
                return info;
    return nullptr;
}

PlayedOn getPlayedOn (const Context& c)
{
    const auto* instrument = getChosenInstrument (c);
    const auto surface = instrument != nullptr ? instrument->surface : juce::String();
    const auto pads = instrument != nullptr && instrument->id == "stomp.drums" ? PlayedOn::kit : PlayedOn::pads;
    switch (c.view.playOn)
    {
        case 1:   return PlayedOn::strings;
        case 2:   return PlayedOn::bass;
        case 3:   return PlayedOn::keys;
        case 4:   return pads;
        default:  break;
    }
    return surface == "strings" ? PlayedOn::strings : surface == "bass" ? PlayedOn::bass : surface == "pads" ? pads : PlayedOn::keys;
}

int pitchOfPad (const Context& c, int pad, bool kit)
{
    if (kit)
        return kKitPads[(size_t) pad].first;
    const auto& p = c.session.getProject();
    return stepInScale (12 * (c.view.playOctave + 1) + p.key, pad, p.key, p.scale);
}

//==============================================================================
char Typist::keyOfPitch (const Context& c, int pitch)
{
    const int step = pitch - 12 * (c.view.playOctave + 1);
    return c.view.typeToPlay && ! hasPads (getPlayedOn (c)) && juce::isPositiveAndBelow (step, (int) std::strlen (kPiano)) ? kPiano[step] : char (0);
}

std::vector<int> Typist::notesOf (char key) const
{
    std::vector<int> notes;
    const auto add = [&] (int pitch) { if (juce::isPositiveAndBelow (pitch, 128)) notes.push_back (pitch); };
    const auto on = getPlayedOn (c);
    if (hasPads (on))
    {
        if (const char* found = std::strchr (kPads, key))
            add (pitchOfPad (c, (int) (found - kPads), on == PlayedOn::kit));
        return notes;
    }
    const int base = 12 * (c.view.playOctave + 1);
    if (const char* found = std::strchr (kPiano, key))
        add (base + (int) (found - kPiano));
    else if (key >= '1' && key <= '7')
    {
        const auto& p = c.session.getProject();
        const auto chord = chordsOfKey (p.key, p.scale, (ChordStyle) c.view.chordStyle)[(size_t) (key - '1')];
        if (on == PlayedOn::strings)
        {
            const auto shape = shapeFor (chord, kGuitarStrings, chord.steps[2] < 0 ? 3 : 6);
            for (size_t s = 0; s < shape.size(); ++s)
                if (shape[s] >= 0)
                    add (kGuitarStrings[s] + shape[s]);
        }
        else if (on == PlayedOn::bass)
            add (kBassStrings[0] + ((chord.root - kBassStrings[0]) % 12 + 12) % 12);
        else
        {
            add (base - 12 + chord.root);    // the root below it
            for (const int step : chord.steps)
                if (step >= 0)
                    add (base + chord.root + step);
        }
    }
    return notes;
}

void Typist::start (char key)
{
    auto notes = notesOf (key);
    const bool accent = juce::ModifierKeys::currentModifiers.isShiftDown();
    const float velocity = juce::jlimit (0.05f, 1.0f, (accent ? 2.2f : 1.6f) * c.view.touch);
    for (const int pitch : notes)
    {
        if (c.view.typed[(size_t) pitch])
            c.engine.playKey (pitch, 0.0f);     // hit again
        ringing.reset ((size_t) pitch);
        c.engine.playKey (pitch, velocity);
    }
    down[key] = std::move (notes);
}

/** Lets go of a note, unless another key is still on it. */
void Typist::stop (int pitch)
{
    for (const auto& [key, notes] : down)
        if (std::find (notes.begin(), notes.end(), pitch) != notes.end())
            return;
    if (c.view.ring)
        ringing.set ((size_t) pitch);
    else
        c.engine.playKey (pitch, 0.0f);
}

void Typist::publish()
{
    c.view.typed = ringing;
    for (const auto& [key, notes] : down)
        for (const int pitch : notes)
            c.view.typed.set ((size_t) pitch);
}

void Typist::update()
{
    const auto mods = juce::ModifierKeys::currentModifiers;
    const bool shortcut = mods.isCtrlDown() || mods.isAltDown() || mods.isCommandDown();
    static const juce::String all = juce::String (kPiano) + "zxcvqr1234567";
    for (int i = 0; i < all.length(); ++i)
    {
        const char key = (char) all[i];
       #if JUCE_MAC
        const bool held = mac::isKeyHeld (key);
       #else
        const bool held = juce::KeyPress::isKeyCurrentlyDown (key) || (key >= 'a' && key <= 'z' && juce::KeyPress::isKeyCurrentlyDown (key - 32));
       #endif
        const auto found = down.find (key);
        if (held && found == down.end() && ! shortcut)
        {
            if (! notesOf (key).empty())
                start (key);
        }
        else if (! held && found != down.end())
        {
            const auto notes = std::move (found->second);
            down.erase (found);
            for (const int pitch : notes)
                stop (pitch);
        }
    }
    publish();
}

void Typist::releaseAll()
{
    for (const auto& [key, notes] : std::exchange (down, {}))
        for (const int pitch : notes)
            ringing.set ((size_t) pitch);
    releaseHeld();
}

void Typist::releaseHeld()
{
    for (int pitch = 0; pitch < 128; ++pitch)
        if (ringing[(size_t) pitch])
            c.engine.playKey (pitch, 0.0f);
    ringing.reset();
    publish();
}

bool Typist::keyPressed (const juce::KeyPress& press, const std::function<void (const juce::String&)>& say)
{
    const auto mods = press.getModifiers();
    if (mods.isCtrlDown() || mods.isAltDown() || mods.isCommandDown())
        return false;
    const int code = press.getKeyCode();
    const auto letter = (char) (code > 32 && code < 127 ? juce::CharacterFunctions::toLowerCase ((char) code) : 0);
    const bool pads = hasPads (getPlayedOn (c));
    const auto octave = [&] (int by)
    {
        if (getPlayedOn (c) == PlayedOn::kit)
            return say ("A drum kit has no octaves. Every pad is a drum.");
        c.view.setPlaying (c.view.playOctave + by, c.view.touch, c.view.ring);
        say ("Octave " + juce::String (c.view.playOctave) + ".");
    };
    const auto touch = [&] (float by)
    {
        c.view.setPlaying (c.view.playOctave, c.view.touch + by, c.view.ring);
        say ("Notes play at " + juce::String (juce::roundToInt (c.view.touch * 100.0f)) + "%. Hold Shift to hit one harder.");
    };
    if (code == juce::KeyPress::pageDownKey || (! pads && letter == 'z'))    return octave (-1), true;
    if (code == juce::KeyPress::pageUpKey || (! pads && letter == 'x'))      return octave (1), true;
    if (press.getTextCharacter() == '-' || (! pads && letter == 'c'))        return touch (-0.1f), true;
    if (press.getTextCharacter() == '=' || press.getTextCharacter() == '+' || (! pads && letter == 'v'))    return touch (0.1f), true;
    if (letter == 'b')
    {
        c.view.setPlaying (c.view.playOctave, c.view.touch, ! c.view.ring);
        say (c.view.ring ? "Hold is on: notes ring until you turn it off." : "Hold is off.");
        return true;
    }
    return letter != 0 && ! notesOf (letter).empty();
}

} // namespace root
