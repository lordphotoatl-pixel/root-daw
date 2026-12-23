#include "devices/Plugins.h"
#include "devices/RemotePlugin.h"
#include "ui/MainView.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
#elif JUCE_MAC
 #include "ui/MacWindow.h"
 #include <csignal>
 #include <unistd.h>
#endif

namespace root
{

/** Root's own window. The others, Kiln's, Echo's and Stomp's, belong to what's in it. */
class RootWindow : public GlassWindow
{
public:
    RootWindow (juce::AudioDeviceManager& devices, juce::PropertiesFile& s)
        : GlassWindow ("Root", { 1160, 700 }), view (new MainView (devices, s)), settings (s)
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
        view->leaveProject ([] { juce::JUCEApplication::getInstance()->quit(); });
    }

    MainView* const view;

private:
    juce::PropertiesFile& settings;
};

class RootApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override       { return "Root"; }
    const juce::String getApplicationVersion() override    { return JUCE_APPLICATION_VERSION_STRING; }
    /** Root starts a second copy of itself to look at a plugin, so a plugin that crashes can't take a song down with it. */
    bool isLookingAtPlugin() const                         { return getCommandLineParameterArray().contains (PluginStore::kScanArgument); }
    /** The same goes for running one. */
    bool isHostingPlugin() const                           { return PluginHostProcess::isWanted (getCommandLineParameterArray()); }
    bool moreThanOneInstanceAllowed() override             { return isLookingAtPlugin() || isHostingPlugin(); }

    void initialise (const juce::String& commandLine) override
    {
       #if JUCE_WINDOWS
        if (isLookingAtPlugin() || isHostingPlugin())
            SetErrorMode (SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);   // no messages about what goes wrong here
       #elif JUCE_MAC
        if (isLookingAtPlugin() || isHostingPlugin())
            for (const int crash : { SIGSEGV, SIGBUS, SIGILL, SIGABRT, SIGFPE, SIGTRAP })
                std::signal (crash, [] (int) { _exit (1); });   // no messages about what goes wrong here
       #endif
        if (isHostingPlugin())
        {
            PluginHostProcess::onWindow = [] (juce::TopLevelWindow& pluginWindow) { darkenTitleBar (pluginWindow); };
            host = std::make_unique<PluginHostProcess> (getCommandLineParameterArray());
            return;
        }
        if (isLookingAtPlugin())
        {
            setApplicationReturnValue (PluginStore::scanOne (getCommandLineParameterArray()) ? 0 : 1);
            return quit();
        }
        juce::LookAndFeel::setDefaultLookAndFeel (&theme);

        juce::PropertiesFile::Options options;
        options.applicationName = "Root";
        options.folderName = "Root";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
        settings = std::make_unique<juce::PropertiesFile> (options);

        const auto plugins = settings->getFile().getSiblingFile ("Plugins.xml");
        const bool firstTime = ! plugins.existsAsFile();
       #if JUCE_MAC
        // The same program again, in an app of its own that stays out of the Dock.
        const auto helper = juce::File::getSpecialLocation (juce::File::currentApplicationFile).getChildFile ("Contents/Helpers/Root Plugins.app/Contents/MacOS/Root Plugins");
        jassert (helper.existsAsFile());
        PluginStore::get().open (plugins, helper);
       #else
        PluginStore::get().open (plugins);
       #endif

       #if JUCE_MAC
        window = std::make_unique<RootWindow> (devices, *settings);
        mac::askForInputs ([this] (bool allowed)
        {
            if (window == nullptr)
                return;
            sayIfNoDevice (initialiseDevices());
            if (! allowed)
                window->view->showMessage ("macOS isn't letting Root hear your inputs, so recordings would be silent.\nAllow it in System Settings, Privacy & Security, Microphone.");
        });
       #else
        const auto error = initialiseDevices();
        window = std::make_unique<RootWindow> (devices, *settings);
        sayIfNoDevice (error);
       #endif
        anotherInstanceStarted (toOpen.isNotEmpty() ? toOpen : commandLine);
        if (firstTime)
            PluginStore::get().scan (false);
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        const auto path = commandLine.trim().unquoted();
        if (path.isEmpty() || ! juce::File::isAbsolutePath (path) || ! juce::File (path).hasFileExtension ("root"))
            return;
        if (window != nullptr)
            window->view->openProject (juce::File (path));
        else
            toOpen = path;    // a Mac hands over the song before Root has a window for it
    }

    void systemRequestedQuit() override
    {
        if (window != nullptr)
            window->closeButtonPressed();
        else
            quit();
    }

    void shutdown() override
    {
        host.reset();
        window.reset();
        PluginStore::get().close();
        devices.closeAudioDevice();
        settings.reset();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

private:
    juce::String initialiseDevices()
    {
        const auto saved = settings->getXmlValue ("audioDevice");
        return devices.initialise (Outside::kInterface, Outside::kInterface, saved.get(), true);   // every channel the interface has
    }

    void sayIfNoDevice (const juce::String& error)
    {
        if (error.isNotEmpty() || devices.getCurrentAudioDevice() == nullptr)
            window->view->showMessage ("Root couldn't open an audio device. Open a project, then choose one in Audio settings."
                                         + (error.isNotEmpty() ? "\n" + error : juce::String()));
    }

    Theme theme;
    juce::String toOpen;
    juce::AudioDeviceManager devices;
    std::unique_ptr<juce::PropertiesFile> settings;
    std::unique_ptr<RootWindow> window;
    std::unique_ptr<PluginHostProcess> host;
};

} // namespace root

START_JUCE_APPLICATION (root::RootApplication)
