#include "PluginWindows.h"
#include "devices/Plugins.h"

namespace root
{

class PluginWindows::Window : public juce::DocumentWindow
{
public:
    Window (PluginWindows& o, int id, DeviceNodePtr device, juce::AudioPluginInstance& instance, const juce::String& title)
        : DocumentWindow (title, Colours::panel, closeButton | minimiseButton), deviceId (id), node (std::move (device)), owner (o)
    {
        setUsingNativeTitleBar (true);
        std::unique_ptr<juce::AudioProcessorEditor> editor (instance.createEditorAndMakeActive());
        if (editor == nullptr)
            editor = std::make_unique<juce::GenericAudioProcessorEditor> (instance);
        setResizable (editor->isResizable(), false);
        setContentOwned (editor.release(), true);
        const auto place = owner.places.find (id);
        if (place != owner.places.end())
            setTopLeftPosition (place->second);
        else
            centreWithSize (getWidth(), getHeight());
        setVisible (true);
        darkenTitleBar (*this);
    }

    ~Window() override
    {
        owner.places[deviceId] = getPosition();
        clearContentComponent();   // the plugin's window goes before the plugin does
    }

    void closeButtonPressed() override
    {
        juce::MessageManager::callAsync ([safe = SafePointer<Window> (this)]
        {
            if (safe != nullptr)
                std::erase_if (safe->owner.windows, [&] (const auto& window) { return window.get() == safe.getComponent(); });
        });
    }

    const int deviceId;
    const DeviceNodePtr node;

private:
    PluginWindows& owner;
};

PluginWindows::PluginWindows (Context context) : c (context)
{
    c.session.addChangeListener (this);
    startTimerHz (3);
}

PluginWindows::~PluginWindows()
{
    c.session.removeChangeListener (this);
}

void PluginWindows::closeAll()    { windows.clear(); }

void PluginWindows::open (int deviceId)
{
    for (auto& window : windows)
        if (window->deviceId == deviceId)
            return window->toFront (true);

    const auto node = c.session.getDevice (deviceId);
    auto* plugin = node != nullptr ? dynamic_cast<PluginProcessor*> (node->getProcessor()) : nullptr;
    if (plugin == nullptr || plugin->getInstance() == nullptr)
        return c.session.onMessage ("This plugin isn't on this computer, or it couldn't be opened. Its settings are safe in the project.");

    const auto& p = c.session.getProject();
    juce::String where = "Master";
    for (const auto& track : p.tracks)
        for (const auto& device : track.devices)
            if (device.id == deviceId)
                where = track.name;
    windows.push_back (std::make_unique<Window> (*this, deviceId, node, *plugin->getInstance(), plugin->getInstance()->getName() + " on " + where));
}

void PluginWindows::changeListenerCallback (juce::ChangeBroadcaster*)
{
    // Gone from the song, or running afresh: this window shows one that's no longer heard.
    std::erase_if (windows, [this] (const auto& window) { return c.session.getDevice (window->deviceId) != window->node; });
}

void PluginWindows::timerCallback()
{
    // They stay above Root's own window, but not above other programs.
    const bool inFront = juce::Process::isForegroundProcess();
    for (auto& window : windows)
        if (window->isAlwaysOnTop() != inFront)
            window->setAlwaysOnTop (inFront);
}

} // namespace root
