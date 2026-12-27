#pragma once
// What goes from Soul to Root on this computer. Root looks in this folder by itself, also at what came while it was closed.
#include <juce_core/juce_core.h>

namespace soul
{

/** One send is a folder of its own: its files, and send.json with what they are. It's called .part until it's complete, so Root never sees half of one. */
struct Inbox
{
    static juce::File getFolder();
    /** Puts one file into a send. Says what's wrong, or nothing. */
    static juce::String add (const juce::String& id, const juce::String& name, const juce::File& body);
    /** Everything's there: from now on it's Root's. */
    static juce::String finish (const juce::String& id, const juce::var& what);
    /** How each of these is doing: "waiting", "in", or why Root couldn't read it. */
    static juce::var look (const juce::var& ids);
};

} // namespace soul
