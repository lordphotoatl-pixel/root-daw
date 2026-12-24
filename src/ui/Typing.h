#pragma once

#include "View.h"

namespace root
{

/** What the chosen track's instrument is played on. */
enum class PlayedOn { keys, strings, bass, pads, kit };
/** The one picked on Stomp's page, or else what suits the first instrument on the track. */
PlayedOn getPlayedOn (const Context&);
/** The first instrument on the chosen track, or null. */
const DeviceInfo* getChosenInstrument (const Context&);

/** The sixteen pieces of a drum kit, from the bottom left pad up. */
inline constexpr std::array<std::pair<int, const char*>, 16> kKitPads {{ { 36, "Kick" }, { 38, "Snare" }, { 37, "Rim" }, { 39, "Clap" }, { 42, "Hat" }, { 44, "Hat foot" }, { 46, "Open hat" }, { 54, "Tambourine" },
                                                                          { 41, "Low tom" }, { 45, "Mid tom" }, { 48, "High tom" }, { 50, "Top tom" }, { 49, "Crash" }, { 51, "Ride" }, { 53, "Ride bell" }, { 56, "Cowbell" } }};
/** The note of a pad: a piece of the kit, or a step of the song's key. */
int pitchOfPad (const Context&, int pad, bool kit);

/** Plays the chosen track from the computer's keyboard: a piano, sixteen pads, and chords on the numbers. */
class Typist
{
public:
    explicit Typist (Context context) : c (context)    {}

    /** The bottom two rows as a piano, as most music software lays them out, from the left. */
    static constexpr const char* kPiano = "awsedftgyhujkolp;'";
    /** Four rows of four, from the bottom left. */
    static constexpr const char* kPads = "zxcvasdfqwer1234";
    /** The letter that plays this note now, or 0. */
    static char keyOfPitch (const Context&, int pitch);
    static char keyOfPad (const Context& context, int pad)    { return context.view.typeToPlay ? kPads[pad] : char (0); }

    /** Looks at which keys are down, and plays or lets go of their notes. */
    void update();
    /** Changes the octave, how hard it plays or whether notes hold. True for these and for every key that plays, so none of them does something else as well. */
    bool keyPressed (const juce::KeyPress&, const std::function<void (const juce::String&)>& say);
    void releaseAll();
    /** After Hold was turned off. */
    void releaseHeld();
    bool isPlaying() const    { return ! down.empty(); }

private:
    std::vector<int> notesOf (char key) const;
    void start (char key);
    void stop (int pitch);
    void publish();
    static bool hasPads (PlayedOn on)    { return on == PlayedOn::pads || on == PlayedOn::kit; }

    Context c;
    std::map<char, std::vector<int>> down;    // computer key to the notes it's playing
    std::bitset<128> ringing;                 // let go of, and held by Hold
};

} // namespace root
