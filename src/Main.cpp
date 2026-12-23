#include "devices/Plugins.h"
#include "devices/RemotePlugin.h"
#include "ui/MainView.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
#elif JUCE_MAC
 #include "ui/MacWindow.h"
 #include <csignal>
 #include <unistd.h>
#endif

namespace root
{

/** Root draws its whole window itself, title bar and all. */
class RootWindow : public juce::DocumentWindow
{
public:
    RootWindow (juce::AudioDeviceManager& devices, juce::PropertiesFile& s)
        : DocumentWindow ("Root", juce::Colours::black, 0), settings (s)
    {
        setUsingNativeTitleBar (false);
        setTitleBarHeight (0);
        setDropShadowEnabled (true);
        view = new MainView (devices, settings);
        const auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
        const auto room = display != nullptr ? display->userArea : juce::Rectangle<int> (1480, 880);
        view->setSize (juce::jlimit (1160, 1480, room.getWidth()), juce::jlimit (700, 880, room.getHeight()));
        setContentOwned (view, true);
        setResizable (true, false);
        setResizeLimits (1160, 700, 10000, 10000);
        centreWithSize (getWidth(), getHeight());
        if (! restoreWindowStateFromString (settings.getValue ("window")))
            setFullScreen (false);
        if (! juce::Desktop::getInstance().supportsBorderlessNonClientResize())   // then the system doesn't ask findControlAtPoint
        {
            edges = std::make_unique<juce::ResizableBorderComponent> (this, getConstrainer());
            edges->setBorderThickness (juce::BorderSize<int> (6));
            edges->setAlwaysOnTop (true);
            view->addAndMakeVisible (*edges);
        }
        setVisible (true);
        resized();
       #if JUCE_WINDOWS
        const int round = 2;    // DWMWCP_ROUND: Windows 11 rounds the corners, and older ones ignore it
        if (auto* handle = getWindowHandle())
            DwmSetWindowAttribute ((HWND) handle, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof (round));
       #endif
    }

    ~RootWindow() override
    {
        settings.setValue ("window", getWindowStateAsString());
    }

    juce::BorderSize<int> getBorderThickness() const override           { return {}; }
    juce::BorderSize<int> getContentComponentBorder() const override    { return {}; }

    int getDesktopWindowStyleFlags() const override
    {
        int flags = DocumentWindow::getDesktopWindowStyleFlags();
       #if JUCE_MAC
        // The dots are Root's own, but a Mac only minimises and fills the screen with windows that say they can.
        flags |= juce::ComponentPeer::windowHasMinimiseButton | juce::ComponentPeer::windowHasMaximiseButton;
       #endif
        return flags;
    }

    void resized() override
    {
        DocumentWindow::resized();
        if (edges != nullptr)
        {
            edges->setBounds (getLocalBounds());
            edges->setVisible (! isFullScreen());
        }
       #if JUCE_MAC
        mac::roundCorners (*this, isFullScreen() ? 0.0f : 12.0f);
       #endif
    }

    void closeButtonPressed() override
    {
        view->leaveProject ([] { juce::JUCEApplication::getInstance()->quit(); });
    }

    /** Tells Windows which part is which, so that snapping, tiling and resizing work as in any other window. */
    WindowControlKind findControlAtPoint (juce::Point<float> at) const override
    {
        using Kind = WindowControlKind;
        const auto size = getLocalBounds().toFloat();
        if (! isFullScreen())
        {
            constexpr float edge = 6.0f, corner = 14.0f;
            const bool left = at.x < edge, right = at.x > size.getWidth() - edge, top = at.y < edge, bottom = at.y > size.getHeight() - edge;
            const bool nearLeft = at.x < corner, nearRight = at.x > size.getWidth() - corner, nearTop = at.y < corner, nearBottom = at.y > size.getHeight() - corner;
            if ((top && nearLeft) || (left && nearTop))            return Kind::sizeTopLeft;
            if ((top && nearRight) || (right && nearTop))          return Kind::sizeTopRight;
            if ((bottom && nearLeft) || (left && nearBottom))      return Kind::sizeBottomLeft;
            if ((bottom && nearRight) || (right && nearBottom))    return Kind::sizeBottomRight;
            if (left)      return Kind::sizeLeft;
            if (right)     return Kind::sizeRight;
            if (top)       return Kind::sizeTop;
            if (bottom)    return Kind::sizeBottom;
        }
        if (view == nullptr || getNumCurrentlyModalComponents() > 0)
            return Kind::client;
        auto& bar = view->getTitleBar();
        const auto inside = at - (view->getPosition() + bar.getPosition()).toFloat();
        if (! bar.getLocalBounds().toFloat().contains (inside))
            return Kind::client;
        return bar.isEmptyAt (inside.toInt()) ? Kind::caption : Kind::client;
    }

    MainView* view = nullptr;

private:
    juce::PropertiesFile& settings;
    std::unique_ptr<juce::ResizableBorderComponent> edges;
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
       #if JUCE_MAC
        mac::letGoAfterResizing();
       #endif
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
