#pragma once

#include "Browser.h"

namespace root
{

/** Down the left of every page: the four programs, sounds to start with, files, and how loud it all is. */
class Sidebar : public juce::Component, private juce::Timer
{
public:
    explicit Sidebar (Context context);
    ~Sidebar() override;

    std::function<void (App)> onApp;
    /** Takes a program out of the window, or puts it back in. */
    std::function<void (App)> onPop;
    std::function<void()> onPopAll, onHelp;
    /** A program is being dragged out by its name, and then let go. */
    std::function<void (App, juce::Point<int> mouse)> onPull;
    std::function<void()> onPullEnd;
    void setApart (App, bool);
    void show (App);
    /** Help is open, in place of a program. */
    void showHelp();
    Browser& getBrowser()    { return browser; }
    static constexpr int kWidth = 188;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class Item;
    void timerCallback() override;
    void showSounds (int group, juce::Component& near);
    /** Puts an instrument on the chosen track, or on a new one if that track already has something to play. */
    void addSound (const DeviceInfo&);
    void useChain (const juce::String& name, bool builtIn, bool instrument);

    Context c;
    std::vector<std::unique_ptr<Item>> apps, sounds;
    std::unique_ptr<Item> help, popAll;
    Browser browser;
    juce::Rectangle<int> outputArea;
    std::array<float, 2> level { -60.0f, -60.0f }, held { -60.0f, -60.0f };
};

} // namespace root
