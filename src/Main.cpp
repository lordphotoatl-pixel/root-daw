#include "ui/MainView.h"

namespace root
{

class RootWindow : public juce::DocumentWindow
{
public:
    RootWindow (juce::AudioDeviceManager& devices, juce::PropertiesFile& s)
        : DocumentWindow ("Root", Colours::ground, allButtons), settings (s)
    {
        setUsingNativeTitleBar (true);
        view = new MainView (devices, settings);
        view->setSize (1440, 860);
        setContentOwned (view, true);
        setResizable (true, true);
        setResizeLimits (1120, 640, 10000, 10000);
        centreWithSize (getWidth(), getHeight());
        if (! restoreWindowStateFromString (settings.getValue ("window")))
            setFullScreen (false);
        setVisible (true);
    }

    ~RootWindow() override
    {
        settings.setValue ("window", getWindowStateAsString());
    }

    void closeButtonPressed() override
    {
        view->leaveProject ([] { juce::JUCEApplication::getInstance()->quit(); });
    }

    MainView* view = nullptr;

private:
    juce::PropertiesFile& settings;
};

class RootApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override       { return "Root"; }
    const juce::String getApplicationVersion() override    { return JUCE_APPLICATION_VERSION_STRING; }
    bool moreThanOneInstanceAllowed() override             { return false; }

    void initialise (const juce::String& commandLine) override
    {
        juce::LookAndFeel::setDefaultLookAndFeel (&theme);

        juce::PropertiesFile::Options options;
        options.applicationName = "Root";
        options.folderName = "Root";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
        settings = std::make_unique<juce::PropertiesFile> (options);

        const auto saved = settings->getXmlValue ("audioDevice");
        const auto error = devices.initialise (2, 2, saved.get(), true);

        window = std::make_unique<RootWindow> (devices, *settings);
        if (error.isNotEmpty() || devices.getCurrentAudioDevice() == nullptr)
            window->view->showMessage ("Root couldn't open an audio device. Open a project, then choose one in Audio settings."
                                         + (error.isNotEmpty() ? "\n" + error : juce::String()));
        anotherInstanceStarted (commandLine);
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        const auto path = commandLine.trim().unquoted();
        if (path.isNotEmpty() && juce::File::isAbsolutePath (path) && juce::File (path).hasFileExtension ("root"))
            window->view->openProject (juce::File (path));
    }

    void systemRequestedQuit() override    { window->closeButtonPressed(); }

    void shutdown() override
    {
        window.reset();
        devices.closeAudioDevice();
        settings.reset();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    }

private:
    Theme theme;
    juce::AudioDeviceManager devices;
    std::unique_ptr<juce::PropertiesFile> settings;
    std::unique_ptr<RootWindow> window;
};

} // namespace root

START_JUCE_APPLICATION (root::RootApplication)
