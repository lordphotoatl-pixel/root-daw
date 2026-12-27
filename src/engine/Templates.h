#pragma once

#include "Project.h"
#include <functional>
#include <set>

namespace root
{

/** One entry in the list of templates: one that comes with Root, or one that was saved. */
struct TemplateInfo
{
    juce::String name, genre, blurb;
    double bpm = 120.0;
    int key = 0, scale = 0;
    int number = -1;                 // of one that comes with Root, or -1
    juce::File file;                 // of one that was saved: a song in the templates folder, or a file from before 0.8.4
    bool isOwn() const               { return file != juce::File(); }
    /** An own one that took the place of one that comes with Root. */
    bool isChanged() const           { return isOwn() && number >= 0; }
};

/** Something in a song that can be taken to another: a track, or a group with all that plays into it. */
struct SongPart
{
    juce::String name;
    juce::uint32 colour = 0;
    std::vector<int> tracks;         // everything but the group itself
    int group = 0;
    bool hasMusic = false;
};

namespace Templates
{
/** The ones that come with Root. */
const std::vector<TemplateInfo>& getBuiltIn();
Project makeBuiltIn (int number);

/** All of them: the ones in the folder first, then the ones that come with Root. An own one hides the one it was made from. */
std::vector<TemplateInfo> getAll (const juce::File& folder);
juce::Result read (const TemplateInfo&, Project& result);
/** Where a template with that name is kept. */
juce::File getFileFor (const juce::File& folder, const juce::String& name);

std::vector<SongPart> getParts (const Project&);
/** Whether its keys are drums, which stay where they are when a song changes key. */
bool playsDrums (const Project&, const Track&);
/** The tracks whose music belongs in a template. Recordings of a singer are left out, beats aren't. */
std::set<int> suggestKept (const Project&);
/** Empties every track that isn't kept, and leaves out what only belongs to this one song. */
void strip (Project&, const std::set<int>& kept);

/** Brings parts of one song into another, in its tempo and key. Parts with the same name make way if replace is set, unless something was
    recorded on them. Returns the new tracks. */
std::vector<int> addParts (Project& to, Project from, const std::vector<juce::String>& names, bool replace);
} // namespace Templates

} // namespace root
