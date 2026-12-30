#include "Inbox.h"
#include "Programs.h"

namespace soul
{

static const char* const kList = "send.json";

static bool isId (const juce::String& id)       { return id.length() == 32 && id.containsOnly ("0123456789abcdef"); }
/** Only names that Soul's own page makes: a number first, and nothing a folder or a program could hide in. */
static bool isName (const juce::String& name)
{
    return name.length() <= 80 && juce::CharacterFunctions::isDigit (name[0]) && name.containsOnly ("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 -_.")
        && name.indexOfChar ('.') == name.lastIndexOfChar ('.') && (name.endsWith (".wav") || name.endsWith (".mid"));
}
static juce::File place (const juce::String& id)    { return Inbox::getFolder().getChildFile ("soul-" + id); }
static juce::File half (const juce::String& id)     { return Inbox::getFolder().getChildFile ("soul-" + id + ".part"); }

juce::File Inbox::getFolder()                       { return Programs::getNote().getSiblingFile ("Inbox"); }

juce::String Inbox::add (const juce::String& id, const juce::String& name, const juce::File& body)
{
    if (! isId (id) || ! isName (name) || body == juce::File() || place (id).exists())
        return "That didn't make sense.";
    const auto folder = half (id);
    if (folder.createDirectory().failed() || ! body.moveFileTo (folder.getChildFile (name)))
        return "The sound couldn't be put where Root looks for it. Is the disk full?";
    return {};
}

juce::String Inbox::finish (const juce::String& id, const juce::var& what)
{
    const auto folder = half (id);
    const auto* given = what["parts"].getArray();
    if (! isId (id) || given == nullptr || given->isEmpty() || ! folder.isDirectory())
        return "That didn't make sense.";
    const auto words = [] (const juce::var& v) { return v.toString().removeCharacters ("\r\n\t").trim().substring (0, 80); };
    const auto number = [] (const juce::var& v, double least, double most) { const auto n = (double) v; return std::isfinite (n) ? juce::jlimit (least, most, n) : least; };
    juce::Array<juce::var> parts;
    for (const auto& p : *given)
    {
        const auto file = p["file"].toString();
        if (! isName (file) || ! folder.getChildFile (file).existsAsFile())
            return "One of the sounds didn't arrive.";
        auto* part = new juce::DynamicObject();
        parts.add (part);
        part->setProperty ("file", file);
        part->setProperty ("name", words (p["name"]));
        part->setProperty ("start", number (p["start"], 0.0, 86400.0));
        if (const auto kind = p["kind"].toString(); juce::StringArray { "vocals", "instrument", "drums", "beat" }.contains (kind))
            part->setProperty ("kind", kind);
    }
    auto* all = new juce::DynamicObject();
    const juce::var list (all);
    all->setProperty ("version", 1);
    all->setProperty ("from", "Soul");
    all->setProperty ("id", id);
    all->setProperty ("name", words (what["name"]));
    if (const auto bpm = (double) what["bpm"]; bpm >= 20.0 && bpm <= 400.0)
        all->setProperty ("bpm", bpm);
    if (const auto key = words (what["key"]); key.isNotEmpty())
        all->setProperty ("key", key);
    if (what["inSong"])      // otherwise it goes wherever the person is in Root
        all->setProperty ("inSong", true);
    all->setProperty ("parts", parts);
    if (! folder.getChildFile (kList).replaceWithText (juce::JSON::toString (list), false, false, "\n") || ! folder.moveFileTo (place (id)))
        return "The sound couldn't be put where Root looks for it. Is the disk full?";
    // Whatever was left half done, by a Soul that was closed in the middle of it.
    for (const auto& old : getFolder().findChildFiles (juce::File::findDirectories, false, "soul-*.part"))
        if (old.getLastModificationTime() < juce::Time::getCurrentTime() - juce::RelativeTime::days (1))
            old.deleteRecursively();
    return {};
}

juce::var Inbox::look (const juce::var& ids)
{
    auto* out = new juce::DynamicObject();
    const juce::var answer (out);
    if (const auto* all = ids.getArray())
        for (const auto& one : *all)
            if (const auto id = one.toString(); isId (id))
            {
                const auto failed = getFolder().getChildFile ("Failed").getChildFile ("soul-" + id);
                // Its own place first: one that Root couldn't read is in Failed by the time it's gone from here.
                const auto waits = place (id).exists();
                out->setProperty (id, waits ? juce::String ("waiting") : ! failed.exists() ? juce::String ("in")
                    : "Root couldn't read it. " + failed.getChildFile ("error.txt").loadFileAsString().trim().substring (0, 300));
            }
    return answer;
}

} // namespace soul
