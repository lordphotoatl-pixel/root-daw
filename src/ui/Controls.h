#pragma once

#include "Cursor.h"
#include "View.h"

namespace root
{

/** Where a value sits between the bottom and the top of its range, from 0 to 1. Volumes are spread the way a fader is. */
double toProportion (const Control& control, float value);
float fromProportion (const Control& control, double proportion);

/** Starts a line of automation for a control, if there's none yet, and brings it into view. */
void automate (Context& c, int trackId, const Control& control);
/** Everything on a track, or the master, that can be automated. */
juce::PopupMenu makeAutomationMenu (Context& c, int trackId);
/** Shows or hides a track's lines of automation. A track without any gets one for its volume. */
void toggleAutomation (Context& c, int trackId);

/** Where a track plays into: the master, a group, or a new group. */
juce::PopupMenu makeOutputMenu (Context& c, int trackId);
/** Makes a group and selects it. */
int addGroup (Context& c, const std::function<void (Project&, int group)>& then = {});
juce::String getOutputName (const Project& project, const Track& track);

/** Asks for a line of text. The callback only comes when something was typed. */
void askForText (juce::Component* parent, const juce::String& title, const juce::String& text, const juce::String& button,
                 std::function<void (const juce::String&)> then);

/** Puts a control's own menu on a right-click, and moves it through the session, so it's undone and automated properly. */
void connectSlider (Context& c, juce::Slider& slider, std::function<int()> trackId, const Control& control);

/** The chosen track's light and name. Click to choose another. */
class TrackPicker : public juce::Button, private juce::ChangeListener
{
public:
    /** With the master in the list if something there can be put on it. */
    TrackPicker (Context context, bool withMaster);
    ~TrackPicker() override;
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override    { repaint(); }
    void showTracks();
    Context c;
    const bool master;
};

/** A slider that opens a menu instead of moving when it's right-clicked. */
class MenuSlider : public juce::Slider
{
public:
    std::function<void()> onMenu;
    void mouseDown (const juce::MouseEvent& e) override
    {
        menuOpen = e.mods.isPopupMenu() && onMenu != nullptr;
        if (menuOpen)
            onMenu();
        else
            Slider::mouseDown (e);
    }
    void mouseDrag (const juce::MouseEvent& e) override    { if (! menuOpen) Slider::mouseDrag (e); }
    void mouseUp (const juce::MouseEvent& e) override      { if (! std::exchange (menuOpen, false)) Slider::mouseUp (e); }
    void mouseDoubleClick (const juce::MouseEvent& e) override    { if (! e.mods.isPopupMenu()) Slider::mouseDoubleClick (e); }

private:
    bool menuOpen = false;
};

} // namespace root
