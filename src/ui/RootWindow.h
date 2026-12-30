#pragma once

#include "MainView.h"

namespace root
{

/** Root's own window. The others, Kiln's, Echo's and Stomp's, belong to what's in it. */
class RootWindow : public GlassWindow
{
public:
    RootWindow (juce::AudioDeviceManager& devices, juce::PropertiesFile& s, std::function<void()> onQuit)
        : GlassWindow ("Root", { 1160, 700 }), view (new MainView (devices, s)), settings (s), quit (std::move (onQuit))
    {
        const auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
        const auto room = display != nullptr ? display->userBounds.toNearestInt() : juce::Rectangle<int> (1480, 880);
        setSize (juce::jmin (1480, room.getWidth()), juce::jmin (880, room.getHeight()));
        setView (view, &view->getTitleBar());
        centreWithSize (getWidth(), getHeight());
        if (! restoreWindowStateFromString (settings.getValue ("window")))
            setFullScreen (false);
        setVisible (true);
        dress();
        view->attachTo (*this);
    }

    ~RootWindow() override
    {
        settings.setValue ("window", getWindowStateAsString());
    }

    void closeButtonPressed() override
    {
        view->leaveProject (quit);
    }

    MainView* const view;

private:
    juce::PropertiesFile& settings;
    const std::function<void()> quit;
};

} // namespace root
