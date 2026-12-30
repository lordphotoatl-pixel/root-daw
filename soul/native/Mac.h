#pragma once
// What Soul needs from macOS itself.
#include <juce_gui_extra/juce_gui_extra.h>

namespace soul::mac
{

/** Rounds the corners of a window that draws its own title bar, as other Mac windows have them. */
void roundCorners (juce::Component& window, float radius);
/** Moves the window with the mouse until the button is let go. Does nothing if it already was. */
void drag (juce::Component& window);
/** Cmd+W, Cmd+M and Ctrl+Cmd+F: "close", "min" and "max". True if it was used. */
void listenForKeys (std::function<bool (const juce::String& what)>);

/** Keeps macOS from slowing this program down while it's behind the DAW. Sound and the line to the plugins can't wait. */
void stayAwake();

/** The microphone for Soul's own page only, and files that people save from it. */
void setUpPage (juce::Component& page);

/** Where a program is, by its bundle id, or an empty file. */
juce::File findProgram (const juce::String& id);
bool openWith (const juce::File& program, const juce::File& file);

/** One key that is noticed while other programs are in front. macOS tells about nothing but this key. */
class TalkKey
{
public:
    TalkKey (const juce::String& name, std::function<void (bool down)>);
    ~TalkKey();

private:
    struct Inside;
    std::unique_ptr<Inside> inside;
};

} // namespace soul::mac
