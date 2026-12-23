#pragma once

#include "View.h"

namespace root
{

/** The windows other companies' plugins draw themselves in. */
class PluginWindows : private juce::ChangeListener,
                      private juce::Timer
{
public:
    explicit PluginWindows (Context context);
    ~PluginWindows() override;

    void open (int deviceId);
    void closeAll();

private:
    class Window;
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;

    Context c;
    std::vector<std::unique_ptr<Window>> windows;
    std::map<int, juce::Point<int>> places;    // where each was last
    std::set<int> elsewhere;                   // devices whose windows are in processes of their own
};

} // namespace root
