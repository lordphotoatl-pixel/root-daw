#pragma once
#include <juce_core/juce_core.h>

/** Soul's own folder inside one of the user's. The first betas kept it under another name: what's there moves along. */
inline juce::File ourFolder (juce::File::SpecialLocationType place)
{
    const auto base = juce::File::getSpecialLocation (place);
    const auto now = base.getChildFile ("Shenaniganz").getChildFile ("Soul"), before = base.getChildFile ("Dark Tools").getChildFile ("Soul");
    if (now.exists() || ! before.isDirectory())
        return now;
    now.getParentDirectory().createDirectory();
    if (! before.moveFileTo (now))
        return now.exists() ? now : before;     // still in use by an open copy: next time
    before.getParentDirectory().deleteFile();   // only goes when it's empty
    return now;
}
