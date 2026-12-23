// Soul's own window. The page inside it is the studio; this gives it a frame, the DAW's sound and a place beside the clock.
#include "Companion.h"
#include "Look.h"
#include <SoulPages.h>

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
#endif

/** What's shown when there's no page in the window: on computers without WebView2, or while testing on Linux. */
class Without : public juce::Component
{
public:
    explicit Without (const juce::String& a) : address (a)
    {
        addAndMakeVisible (open);
        open.setLit (true);
        open.onClick = [this] { juce::URL (address).launchInDefaultBrowser(); };
    }
    void paint (juce::Graphics& g) override
    {
        soul::paintSky (g, getLocalBounds());
        auto area = getLocalBounds().withSizeKeepingCentre (420, 300);
        soul::paintGlass (g, area.toFloat(), 18.0f);
        soul::paintLogo (g, area.removeFromTop (110).withSizeKeepingCentre (64, 64).toFloat());
        g.setColour (soul::colour::text);
        g.setFont (soul::font (20.0f, true));
        g.drawText ("Soul is running", area.removeFromTop (30), juce::Justification::centred);
        g.setColour (soul::colour::soft);
        g.setFont (soul::font (13.5f));
        g.drawFittedText ("This computer has no Microsoft Edge WebView2, so the studio opens in your browser instead. Your DAW still reaches it while this window is open.", area.removeFromTop (70).reduced (34, 6), juce::Justification::centredTop, 4);
    }
    void resized() override    { open.setBounds (getLocalBounds().withSizeKeepingCentre (200, 36).translated (0, 100)); }

private:
    const juce::String address;
    soul::GlassButton open { "Open in my browser" };
};

class Tray : public juce::SystemTrayIconComponent
{
public:
    Tray()
    {
        juce::Image image (juce::Image::ARGB, 64, 64, true);
        juce::Graphics g (image);
        soul::paintLogo (g, { 0.0f, 0.0f, 64.0f, 64.0f });
        setIconImage (image, image);
        setIconTooltip ("Soul");
    }
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (! e.mods.isPopupMenu())
            return open();
        juce::PopupMenu menu;
        menu.addItem ("Open Soul", open);
        menu.addItem ("Quit", quit);
        menu.showMenuAsync ({});
    }
    std::function<void()> open, quit;
};

class Window : public juce::ResizableWindow
{
public:
    explicit Window (const juce::String& address) : ResizableWindow ("Soul", juce::Colour (0xff343c43), false)
    {
        juce::Component* content = nullptr;
       #if JUCE_WEB_BROWSER
        if (auto page = soul::PageView::create (address, "Window"))
        {
            content = page.release();
            hasOwnBar = true;
        }
       #endif
        if (content == nullptr)
            content = new Without (address);
        inside.reset (content);
        frame.addAndMakeVisible (*inside);
        setUsingNativeTitleBar (! hasOwnBar);
        setContentNonOwned (&frame, false);
        setResizable (true, false);
        setResizeLimits (940, 600, 10000, 10000);
        const auto screen = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userBounds.toNearestInt();
        centreWithSize (juce::jmin (1440, screen.getWidth() - 60), juce::jmin (900, screen.getHeight() - 60));
        addToDesktop (getDesktopWindowStyleFlags());
        setVisible (true);
       #if JUCE_WINDOWS
        const int round = 2, dark = 1;       // Windows 11 rounds the corners; Windows 10 doesn't know these and ignores them
        DwmSetWindowAttribute ((HWND) getWindowHandle(), 33, &round, sizeof (round));
        DwmSetWindowAttribute ((HWND) getWindowHandle(), 20, &dark, sizeof (dark));
       #endif
        restored = getBounds();
    }
    ~Window() override    { clearContentComponent(); }

    int getDesktopWindowStyleFlags() const override
    {
        auto style = ResizableWindow::getDesktopWindowStyleFlags() | juce::ComponentPeer::windowAppearsOnTaskbar | juce::ComponentPeer::windowHasMinimiseButton;
        return hasOwnBar ? style : style | juce::ComponentPeer::windowHasCloseButton | juce::ComponentPeer::windowHasTitleBar;
    }
    void resized() override
    {
        ResizableWindow::resized();
        // The page covers its whole area, so the edges that resize the window stay outside it.
        inside->setBounds (frame.getLocalBounds().reduced (hasOwnBar && ! filled ? 3 : 0));
    }
    void userTriedToCloseWindow() override    { close(); }
    void act (const juce::String& what)
    {
        if (what == "close")      close();
        else if (what == "min")   setMinimised (true);
        else if (what == "max")   fill (! filled);
        else if (what == "show")
        {
            setVisible (true);
            setMinimised (false);
            toFront (true);
        }
       #if JUCE_WINDOWS
        else if (what == "drag")
        {
            if (filled)
                return;
            ReleaseCapture();
            if (GetAsyncKeyState (GetSystemMetrics (SM_SWAPBUTTON) != 0 ? VK_RBUTTON : VK_LBUTTON) & 0x8000)
                PostMessageW ((HWND) getWindowHandle(), WM_NCLBUTTONDOWN, HTCAPTION, 0);
        }
       #endif
    }
    std::function<void()> close;

private:
    void fill (bool on)
    {
        if (filled == on)
            return;
        if (on)
            restored = getBounds();
        filled = on;
        setBounds (on ? juce::Desktop::getInstance().getDisplays().getDisplayForRect (getBounds())->userBounds.toNearestInt() : restored);
        resized();
    }

    juce::Component frame;
    std::unique_ptr<juce::Component> inside;
    juce::Rectangle<int> restored;
    bool hasOwnBar = false, filled = false;
};

//==============================================================================
class SoulApp : public juce::JUCEApplication, private juce::Timer
{
public:
    const juce::String getApplicationName() override       { return "Soul"; }
    const juce::String getApplicationVersion() override    { return JUCE_APPLICATION_VERSION_STRING; }
    bool moreThanOneInstanceAllowed() override             { return juce::SystemStats::getEnvironmentVariable ("SOUL_LINK", {}).isNotEmpty(); }
    void anotherInstanceStarted (const juce::String&) override    { if (window != nullptr) window->act ("show"); }

    void initialise (const juce::String&) override
    {
        soul::Companion::Shell shell;
        shell.window = [] (const juce::String& what) { juce::MessageManager::callAsync ([what] { if (auto* w = self().window.get()) w->act (what); }); };
        shell.talkKey = [] (const juce::String& key) { juce::MessageManager::callAsync ([key] { self().setTalkKey (key); }); };
        shell.chooseFolder = [] (std::function<void (juce::File)> done)
        {
            juce::MessageManager::callAsync ([done]
            {
                auto& app = self();
                if (app.chooser != nullptr)
                    return done ({});
                app.chooser = std::make_unique<juce::FileChooser> ("Pick the folder of a Root project", app.lastFolder);
                app.chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories, [done] (const juce::FileChooser& c)
                {
                    const auto picked = c.getResult();
                    if (picked != juce::File())
                        self().lastFolder = picked.getParentDirectory();
                    done (picked);
                    juce::MessageManager::callAsync ([] { self().chooser.reset(); });
                });
            });
        };
        shell.openInRoot = [] (const juce::File& song)
        {
           #if JUCE_WINDOWS
            // Only through the entry that Root's installer makes, so that a .root file can't start anything else.
            for (const auto* root : { "HKEY_CURRENT_USER\\Software\\Classes\\", "HKEY_LOCAL_MACHINE\\Software\\Classes\\" })
                if (juce::WindowsRegistry::getValue (juce::String (root) + "RootAudio.Song\\shell\\open\\command\\").isNotEmpty())
                    return song.hasFileExtension ("root") && song.startAsProcess();
           #endif
            juce::ignoreUnused (song);
            return false;
        };
        companion = std::make_unique<soul::Companion> (soul::Companion::getSettingsFolder(), juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Soul"), std::move (shell));
        if (! companion->start())
        {
            juce::NativeMessageBox::showAsync (juce::MessageBoxOptions().withTitle ("Soul").withMessage ("Soul couldn't start. If it's already open, look beside the clock.").withButton ("OK"), [] (int) { quit(); });
            return;
        }
        const bool testing = juce::SystemStats::getEnvironmentVariable ("SOUL_LINK", {}).isNotEmpty();
        window = std::make_unique<Window> (companion->getAddress() + (testing ? "?test" : ""));
        window->close = [this]
        {
            // While a DAW has Soul plugins, closing the window leaves the session running beside the clock.
            if (companion->countPlugins() > 0 && tray != nullptr)
                window->setVisible (false);
            else
                quit();
        };
        if (! testing)
        {
            tray = std::make_unique<Tray>();
            tray->open = [this] { window->act ("show"); };
            tray->quit = [] { quit(); };
        }
    }
    void shutdown() override
    {
        stopTimer();
        tray.reset();
        chooser.reset();
        window.reset();
        companion.reset();
    }
    void systemRequestedQuit() override    { quit(); }

private:
    static SoulApp& self()    { return *static_cast<SoulApp*> (getInstance()); }

    /** One key that works while the DAW is in front. It's only watched while the page asks for it, and no other key ever is. */
    void setTalkKey (const juce::String& name)
    {
        static const std::map<juce::String, int> keys { { "F13", 0x7c }, { "F8", 0x77 }, { "F9", 0x78 }, { "ScrollLock", 0x91 }, { "Pause", 0x13 }, { "RightControl", 0xa3 } };
        const auto found = keys.find (name);
        talkKey = found == keys.end() ? 0 : found->second;
        if (talkKey != 0)
            startTimer (25);
        else
        {
            stopTimer();
            if (std::exchange (isDown, false))
                companion->talk (false);
        }
    }
    void timerCallback() override
    {
       #if JUCE_WINDOWS
        if (const bool now = (GetAsyncKeyState (talkKey) & 0x8000) != 0; now != isDown)
            companion->talk (isDown = now);
       #endif
    }

    std::unique_ptr<soul::Companion> companion;
    std::unique_ptr<Window> window;
    std::unique_ptr<Tray> tray;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::File lastFolder { juce::File::getSpecialLocation (juce::File::userDocumentsDirectory) };
    int talkKey = 0;
    bool isDown = false;
};

START_JUCE_APPLICATION (SoulApp)
