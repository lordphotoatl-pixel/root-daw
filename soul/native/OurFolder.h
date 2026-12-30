#pragma once
#include <juce_core/juce_core.h>

namespace soul
{
/** Soul's own folder inside one of the user's folders. Earlier versions kept it under another name: what's there moves along, so nobody has to sign in again. */
inline juce::File ourFolder (const juce::File& place)
{
    const auto now = place.getChildFile ("Shenaniganz").getChildFile ("Soul");
    if (now.exists())
        return now;
    const auto before = place.getChildFile ("Dark Tools").getChildFile ("Soul");
    if (! before.isDirectory())
        return now;
    now.getParentDirectory().createDirectory();
    if (! before.moveFileTo (now))
        return now.exists() ? now : before;      // the app and a plugin may both try, and an open copy keeps it where it is until next time
    if (const auto left = before.getParentDirectory(); left.getNumberOfChildFiles (juce::File::findFilesAndDirectories) == 0)
        left.deleteFile();
    return now;
}
inline juce::File ourFolder (juce::File::SpecialLocationType place)    { return ourFolder (juce::File::getSpecialLocation (place)); }
}
