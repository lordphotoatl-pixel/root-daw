#pragma once

#include "Session.h"

namespace root
{

/** What other programs on this computer send to Root, as Soul does with its takes and beats.

    Each send is a folder of its own in the inbox: the sound files, and send.json, which is written last. Root doesn't have to be
    open for it. Nothing in there is trusted: only plain WAV, FLAC and MIDI files that are in that very folder are taken. */
namespace Inbox
{
    static constexpr int kVersion = 1, kMostParts = 64;

    struct Send
    {
        juce::String id, from, name;
        bool hasTempo = false, hasKey = false;
        bool inSong = false;          // the parts were made to the open song and know their place in it
        Project song;                 // a track for each part, still pointing at the files in the inbox
    };

    juce::File getUsualFolder();
    /** The oldest one that has everything in it, or no file. */
    juce::File findNext (const juce::File& inbox);
    juce::Result read (const juce::File& folder, Send& send);
    /** Takes a send away once Root has it. */
    bool remove (const juce::File& inbox, const juce::File& folder);
    /** One that can't be used is kept, with the reason beside it, so nobody loses a take. */
    bool putAside (const juce::File& inbox, const juce::File& folder, const juce::String& reason);
}

} // namespace root
