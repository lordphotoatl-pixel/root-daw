#include "devices/Plugins.h"
#include "devices/RemotePlugin.h"
#include "ui/RootWindow.h"

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
#endif

namespace root
{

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
       #endif
        if (isHostingPlugin())
        {
            PluginHostProcess::onWindow = [] (juce::TopLevelWindow& pluginWindow) { roundCorners (pluginWindow); };
            juce::LookAndFeel::setDefaultLookAndFeel (&theme);
            PluginHostProcess::onNewWindow = [] (juce::DocumentWindow& pluginWindow) { drawOwnTitleBar (pluginWindow); };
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
        PluginStore::get().open (plugins);

        const auto saved = settings->getXmlValue ("audioDevice");
        const auto error = devices.initialise (Outside::kInterface, Outside::kInterface, saved.get(), true);   // every channel the interface has

        window = std::make_unique<RootWindow> (devices, *settings, [] { juce::JUCEApplication::getInstance()->quit(); });
        if (error.isNotEmpty() || devices.getCurrentAudioDevice() == nullptr)
            window->view->showMessage ("Root couldn't open an audio device. Open a project, then choose one in Audio settings."
                                         + (error.isNotEmpty() ? "\n" + error : juce::String()));
        window->view->letOthersIn (Remote::getUsualFile());
        window->view->takeFrom (Inbox::getUsualFolder());
        anotherInstanceStarted (commandLine);
        if (firstTime)
            PluginStore::get().scan (false);
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        // "--program=kiln" opens in Kiln, and so for root, echo and stomp. A song can come after it.
        static const juce::String program ("--program=");
        juce::StringArray rest;
        std::optional<App> wanted;
        for (const auto& word : juce::StringArray::fromTokens (commandLine, true))
        {
            const auto plain = word.unquoted();
            if (! plain.startsWithIgnoreCase (program))
                rest.add (plain);
            for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
                if (plain.equalsIgnoreCase (program + lookOf (app).name))
                    wanted = app;
        }
        const auto path = rest.joinIntoString (" ").trim();
        const bool song = path.isNotEmpty() && juce::File::isAbsolutePath (path) && juce::File (path).hasFileExtension ("root");
        if (wanted.has_value())
            window->view->startIn (*wanted, song);
        if (song)
            window->view->openProject (juce::File (path));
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
    Theme theme;
    juce::AudioDeviceManager devices;
    std::unique_ptr<juce::PropertiesFile> settings;
    std::unique_ptr<RootWindow> window;
    std::unique_ptr<PluginHostProcess> host;
};

} // namespace root

START_JUCE_APPLICATION (root::RootApplication)
