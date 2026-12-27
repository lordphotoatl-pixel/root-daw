#include "Inbox.h"
#include "Remote.h"
#include "devices/Ranges.h"
#include "devices/Scales.h"

namespace root
{

namespace
{

constexpr const char* kList = "send.json";
constexpr const char* kAside = "Failed";

/** A length of text to show or name something with. */
juce::String tidy (const juce::var& text, const juce::String& otherwise)
{
    const auto clean = text.isString() ? text.toString().removeCharacters ("\r\n\t").trim().substring (0, 80) : juce::String();
    return clean.isNotEmpty() ? clean : otherwise;
}

bool isNumber (const juce::var& v)    { return (v.isInt() || v.isInt64() || v.isDouble()) && std::isfinite ((double) v); }

bool readKey (const juce::String& text, Project& song)
{
    const auto words = juce::StringArray::fromTokens (text.trim(), " ", {});
    if (words.isEmpty())
        return false;
    static const std::map<juce::String, juce::String> flats { { "Db", "C#" }, { "Eb", "D#" }, { "Gb", "F#" }, { "Ab", "G#" }, { "Bb", "A#" }, { "Cb", "B" }, { "Fb", "E" } };
    const auto found = flats.find (words[0]);
    const int key = juce::StringArray::fromTokens (kKeyNames, "|", {}).indexOf (found != flats.end() ? found->second : words[0], true);
    const int scale = words.size() > 1 ? juce::StringArray::fromTokens (kScaleNames, "|", {}).indexOf (words[1], true) : 0;
    if (key < 0 || scale < 0)
        return false;
    song.key = key;
    song.scale = scale;
    return true;
}

juce::Result readNotes (const juce::File& file, Clip& clip, double bpm)
{
    juce::FileInputStream stream (file);
    juce::MidiFile midi;
    if (! stream.openedOk() || ! midi.readFrom (stream) || midi.getTimeFormat() <= 0)
        return juce::Result::fail (file.getFileName() + " isn't a MIDI file Root can read.");
    const double perBeat = midi.getTimeFormat();
    double last = 0.0;
    for (int t = 0; t < midi.getNumTracks(); ++t)
    {
        juce::MidiMessageSequence track (*midi.getTrack (t));
        track.updateMatchedPairs();
        for (const auto* event : track)
            if (event->message.isNoteOn() && clip.notes.size() < 100000)
            {
                Note note;
                note.start = event->message.getTimeStamp() / perBeat;
                note.length = event->noteOffObject != nullptr ? juce::jmax (0.02, event->noteOffObject->message.getTimeStamp() / perBeat - note.start) : 0.25;
                note.pitch = event->message.getNoteNumber();
                note.velocity = event->message.getFloatVelocity();
                last = juce::jmax (last, note.start + note.length);
                clip.notes.push_back (note);
            }
    }
    if (clip.notes.empty())
        return juce::Result::fail (file.getFileName() + " has no notes in it.");
    std::stable_sort (clip.notes.begin(), clip.notes.end(), [] (const Note& a, const Note& b) { return a.start < b.start; });
    clip.isNotes = true;
    clip.length = std::ceil (last) * 60.0 / bpm;
    return juce::Result::ok();
}

} // namespace

juce::File Inbox::getUsualFolder()    { return Remote::getUsualFile().getSiblingFile ("Inbox"); }

juce::File Inbox::findNext (const juce::File& inbox)
{
    juce::File oldest;
    juce::Time when;
    for (const auto& entry : juce::RangedDirectoryIterator (inbox, false, "*", juce::File::findDirectories))
    {
        const auto folder = entry.getFile();
        if (folder.isSymbolicLink() || folder.getFileName().endsWithIgnoreCase (".part") || folder.getFileName() == kAside)
            continue;
        const auto list = folder.getChildFile (kList);
        if (! list.existsAsFile())
            continue;
        if (const auto at = list.getLastModificationTime(); oldest == juce::File() || at < when || (at == when && folder < oldest))
        {
            oldest = folder;
            when = at;
        }
    }
    return oldest;
}

juce::Result Inbox::read (const juce::File& folder, Send& send)
{
    const auto list = folder.getChildFile (kList);
    if (list.isSymbolicLink() || list.getSize() > 1 << 20)
        return juce::Result::fail ("The list of what's in it is too long.");
    juce::var saved;
    if (const auto result = juce::JSON::parse (list.loadFileAsString(), saved); result.failed() || ! saved.isObject())
        return juce::Result::fail ("The list of what's in it can't be read.");
    if (! isNumber (saved["version"]) || (int) saved["version"] != kVersion)
        return juce::Result::fail ("It was made for another version of Root.");
    const auto* parts = saved["parts"].getArray();
    if (parts == nullptr || parts->isEmpty() || parts->size() > kMostParts)
        return juce::Result::fail ("There has to be something in it, and no more than " + juce::String (kMostParts) + " parts.");

    send = {};
    send.from = tidy (saved["from"], "Another program");
    send.name = tidy (saved["name"], "From " + send.from);
    send.id = tidy (saved["id"], folder.getFileName());
    send.song.name = send.name;
    send.inSong = saved["inSong"].isBool() && (bool) saved["inSong"];
    if (const auto bpm = saved["bpm"]; isNumber (bpm) && (double) bpm >= 20.0 && (double) bpm <= 300.0)
    {
        send.song.bpm = bpm;
        send.hasTempo = true;
    }
    send.hasKey = saved["key"].isString() && readKey (saved["key"].toString(), send.song);

    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    for (const auto& part : *parts)
    {
        const auto name = part["file"].toString();
        const auto file = name.isNotEmpty() && name == juce::File::createLegalFileName (name) && ! name.startsWithChar ('.') ? folder.getChildFile (name) : juce::File();
        if (file == juce::File() || file.getParentDirectory() != folder || file.isSymbolicLink() || ! file.existsAsFile() || ! file.hasFileExtension ("wav;flac;mid;midi"))
            return juce::Result::fail ("A file is missing, or isn't a kind Root takes from others: " + name.substring (0, 80));
        Clip clip;
        clip.name = tidy (part["name"], file.getFileNameWithoutExtension());
        clip.start = isNumber (part["start"]) ? juce::jlimit (0.0, 36000.0, (double) part["start"]) : 0.0;
        const bool drums = part["kind"].toString() == "drums";
        if (file.hasFileExtension ("mid;midi"))
        {
            if (const auto result = readNotes (file, clip, send.song.bpm); result.failed())
                return result;
        }
        else
        {
            const std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
            if (reader == nullptr || reader->sampleRate <= 0.0 || reader->lengthInSamples <= 0)
                return juce::Result::fail (file.getFileName() + " can't be read, or there's nothing in it.");
            clip.file = file;
            clip.length = (double) reader->lengthInSamples / reader->sampleRate;
        }
        const int id = send.song.addTrack (clip.name).id;
        if (clip.isNotes)
            send.song.addDevice (id, drums ? "stomp.drums" : "stomp.keys");    // or there'd be nothing to hear
        send.song.placeClip (*send.song.findTrack (id), std::move (clip));
    }
    return juce::Result::ok();
}

bool Inbox::remove (const juce::File& inbox, const juce::File& folder)
{
    return folder.getParentDirectory() == inbox && folder != inbox && ! folder.isSymbolicLink() && folder.deleteRecursively();
}

bool Inbox::putAside (const juce::File& inbox, const juce::File& folder, const juce::String& reason)
{
    const auto aside = inbox.getChildFile (kAside);
    if (folder.getParentDirectory() != inbox || aside.createDirectory().failed())
        return false;
    const auto target = aside.getNonexistentChildFile (folder.getFileName(), {}, true);
    if (! folder.moveFileTo (target))
        return false;
    target.getChildFile ("error.txt").replaceWithText (reason + "\n");
    return true;
}

} // namespace root
