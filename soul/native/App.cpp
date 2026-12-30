// Soul's own window. The page inside it is the studio; this gives it a frame, the DAW's sound and a place beside the clock.
#include "Companion.h"
#include "Look.h"
#include <SoulPages.h>
#include <utility>

#if JUCE_MAC
 #include "Mac.h"
#endif
#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
 #include <dwmapi.h>
#endif

#if JUCE_MAC
 #define SOUL_BESIDE "in the menu bar"
#else
 #define SOUL_BESIDE "beside the clock"
#endif

/** What's shown when there's no page in the window: on computers without WebView2, or while testing on Linux. */
class Without : public juce::Component
{
public:
    Without (const juce::String& a, bool crashed) : address (a), why (crashed
        ? "The studio's window keeps crashing. An overlay such as RivaTuner or MSI Afterburner can do that. Turn it off for Soul, or use your browser. Your DAW still reaches Soul."
        : "This computer has no Microsoft Edge WebView2, so the studio opens in your browser instead. Your DAW still reaches it while this window is open.")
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
        g.drawFittedText (why, area.removeFromTop (76).reduced (34, 6), juce::Justification::centredTop, 4);
    }
    void resized() override    { open.setBounds (getLocalBounds().withSizeKeepingCentre (200, 36).translated (0, 100)); }

private:
    const juce::String address, why;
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
       #if JUCE_MAC
        // The menu bar draws only a shape, in black or white.
        juce::Image shape (juce::Image::ARGB, 64, 64, true);
        juce::Graphics s (shape);
        soul::paintLogoShape (s, juce::Rectangle<float> (64.0f, 64.0f).expanded (12.0f), juce::Colours::black);
        setIconImage (image, shape);
       #else
        setIconImage (image, image);
       #endif
        setIconTooltip ("Soul");
    }
   #if JUCE_MAC
    void mouseDown (const juce::MouseEvent&) override    { showDropdownMenu (makeMenu()); }
   #else
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (! e.mods.isPopupMenu())
            return open();
        makeMenu().showMenuAsync ({});
    }
   #endif
    juce::PopupMenu makeMenu() const
    {
        juce::PopupMenu menu;
        menu.addItem ("Open Soul", open);
        menu.addItem ("Quit", quit);
        return menu;
    }
    std::function<void()> open, quit;
};

class Window : public juce::ResizableWindow
{
public:
    explicit Window (const juce::String& a) : ResizableWindow ("Soul", juce::Colour (0xff343c43), false), address (a)
    {
        fillIt (false);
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
       #if JUCE_MAC
        soul::mac::roundCorners (*this, 12.0f);
        soul::mac::setUpPage (*this);
        soul::mac::listenForKeys ([this] (const juce::String& what) { return isActiveWindow() && (act (what), true); });
       #endif
        restored = getBounds();
    }
    ~Window() override    { full (false); clearContentComponent(); }

    int getDesktopWindowStyleFlags() const override
    {
        auto style = ResizableWindow::getDesktopWindowStyleFlags() | juce::ComponentPeer::windowAppearsOnTaskbar | juce::ComponentPeer::windowHasMinimiseButton;
        return hasOwnBar ? style : style | juce::ComponentPeer::windowHasCloseButton | juce::ComponentPeer::windowHasTitleBar;
    }
    /** Nothing shows around the page where the window has no edges to pull at. */
    juce::BorderSize<int> getBorderThickness() const override    { return filled || isFull() ? juce::BorderSize<int>() : ResizableWindow::getBorderThickness(); }
    void resized() override
    {
        ResizableWindow::resized();
        // The page covers its whole area, so the edges that resize the window stay outside it.
        inside->setBounds (frame.getLocalBounds().reduced (hasOwnBar && ! filled && ! isFull() ? 3 : 0));
       #if JUCE_MAC
        if (isOnDesktop())
            soul::mac::roundCorners (*this, filled || isFull() ? 0.0f : 12.0f);
       #endif
    }
    void userTriedToCloseWindow() override    { close(); }
    void act (const juce::String& what)
    {
        if (what == "close")      close();
        else if (what == "min")   setMinimised (true);
        else if (what == "full")      full (true);
        else if (what == "unfull")    full (false);
        else if (isFull() && (what == "max" || what == "drag"))    return;       // it covers the whole screen
        else if (what == "max")
        {
           #if JUCE_MAC
            if (juce::Time::getMillisecondCounter() - lastFill < 700)
                return;
           #endif
            fill (! filled);
        }
        else if (what == "show")
        {
            setVisible (true);
            setMinimised (false);
           #if JUCE_MAC
            juce::Process::makeForegroundProcess();
           #endif
            toFront (true);
           #if JUCE_WINDOWS
            // JUCE only moves a window up among a program's own, unless that program is in front already.
            if (auto* peer = getPeer())
                SetForegroundWindow ((HWND) peer->getNativeHandle());
           #endif
        }
       #if JUCE_MAC
        else if (what == "drag")
        {
            // The window follows the mouse until it's let go, so the page never sees the second click of a double click.
            const auto now = juce::Time::getMillisecondCounter();
            const auto at = juce::Desktop::getMousePosition();
            if (now - lastPress < (juce::uint32) juce::MouseEvent::getDoubleClickTimeout() && at.getDistanceFrom (lastPlace) < 4)
            {
                lastPress = 0;
                lastFill = now;
                fill (! filled);
                return;
            }
            lastPress = now;
            lastPlace = at;
            if (! filled)
                soul::mac::drag (*this);
        }
       #endif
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
   #if JUCE_WEB_BROWSER
    soul::PageView* page = nullptr;
   #endif

private:
    /** Puts the studio in the window, or what's said when it can't be shown. */
    void fillIt (bool crashed)
    {
        inside.reset();
        hasOwnBar = false;
       #if JUCE_WEB_BROWSER
        page = nullptr;
        if (auto made = crashed ? nullptr : soul::PageView::create (address, "Window"))
        {
            made->onGone = [safe = juce::Component::SafePointer<Window> (this)] { if (safe != nullptr) safe->comeBack(); };
            page = made.get();
            inside = std::move (made);
            hasOwnBar = true;
        }
       #endif
        if (inside == nullptr)
            inside = std::make_unique<Without> (address, crashed);
        frame.addAndMakeVisible (*inside);
    }
   #if JUCE_WEB_BROWSER
    /** The page crashed: opens it again, and gives up when it happens a third time within two minutes. */
    void comeBack()
    {
        full (false);       // the new page knows nothing about it
        const auto now = juce::Time::getMillisecondCounter();
        crashes.removeIf ([now] (juce::uint32 then) { return now - then > 120000; });
        crashes.add (now);
        fillIt (crashes.size() > 2);
        if (! hasOwnBar)
            setUsingNativeTitleBar (true);
        resized();
    }
    juce::Array<juce::uint32> crashes;
   #endif
    bool isFull() const    { return juce::Desktop::getInstance().getKioskModeComponent() == this; }
    /** Over the whole screen, taskbar and all, and back to where the window was. */
    void full (bool on)
    {
        if (isFull() == on || ! isOnDesktop())
            return;
       #if JUCE_MAC
        // Otherwise JUCE keeps the window's top edge out from under the menu bar, also when that isn't there.
        on ? getConstrainer()->setMinimumOnscreenAmounts (0, 0, 0, 0) : getConstrainer()->setMinimumOnscreenAmounts (0x10000, 16, 24, 16);
       #endif
        juce::Desktop::getInstance().setKioskModeComponent (on ? this : nullptr, false);
       #if JUCE_MAC
        // While the menu bar is still going away, a Mac keeps the window below where it was.
        for (const int soon : { 150, 600, 1500 })
            juce::Timer::callAfterDelay (soon, [safe = juce::Component::SafePointer<Window> (this)]
            {
                if (safe != nullptr && safe->isFull())
                    safe->setBounds (juce::Desktop::getInstance().getDisplays().getDisplayForRect (safe->getBounds())->logicalBounds.getSmallestIntegerContainer());
            });
       #endif
       #if JUCE_WINDOWS
        const int corners = on ? 1 : 2;
        DwmSetWindowAttribute ((HWND) getWindowHandle(), 33, &corners, sizeof (corners));
       #endif
        resized();
    }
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

    const juce::String address;
    juce::Component frame;
    std::unique_ptr<juce::Component> inside;
    juce::Rectangle<int> restored;
    bool hasOwnBar = false, filled = false;
   #if JUCE_MAC
    juce::uint32 lastPress = 0, lastFill = 0;
    juce::Point<int> lastPlace;
   #endif
};

#if JUCE_MAC && JUCE_WEB_BROWSER
/** Takes a line of script from a test, runs it in the window's page and gives back what came of it, one line for each. */
class Wheel : private juce::Thread
{
public:
    Wheel (int port, std::function<soul::PageView*()> p) : Thread ("Steering"), page (std::move (p))
    {
        if (listener.createListener (port, "127.0.0.1"))
            startThread();
    }
    ~Wheel() override
    {
        signalThreadShouldExit();
        listener.close();
        stopThread (4000);
    }

private:
    struct Question { juce::WaitableEvent done; juce::String answer; };
    void run() override
    {
        while (! threadShouldExit())
            if (std::unique_ptr<juce::StreamingSocket> line { listener.waitForNextConnection() })
                for (juce::MemoryOutputStream said; ! threadShouldExit();)
                {
                    const int ready = line->waitUntilReady (true, 200);
                    char part[65536];
                    const int n = ready > 0 ? line->read (part, sizeof (part), false) : 0;
                    if (ready < 0 || (ready > 0 && n <= 0))
                        break;
                    for (int i = 0; i < n; ++i)
                        if (part[i] != '\n')
                            said.writeByte (part[i]);
                        else
                        {
                            const auto answer = ask (said.toUTF8()) + "\n";
                            const auto* rest = answer.toRawUTF8();
                            for (int left = (int) answer.getNumBytesAsUTF8(), sent = 0; left > 0 && line->waitUntilReady (false, 5000) > 0; rest += sent, left -= sent)
                                if (sent = line->write (rest, left); sent < 0)
                                    break;
                            said.reset();
                        }
                }
    }
    juce::String ask (const juce::String& script)
    {
        auto question = std::make_shared<Question>();
        juce::MessageManager::callAsync ([question, script, where = page]
        {
            if (auto* p = where())
                p->evaluateJavascript (script, [question] (const juce::WebBrowserComponent::EvaluationResult& r)
                {
                    question->answer = r.getResult() != nullptr ? r.getResult()->toString() : juce::String();
                    question->done.signal();
                });
        });
        return question->done.wait (20000) ? question->answer : juce::String();
    }
    std::function<soul::PageView*()> page;
    juce::StreamingSocket listener;
};
#endif

//==============================================================================
class SoulApp : public juce::JUCEApplication, private juce::Timer
{
public:
    const juce::String getApplicationName() override       { return "Soul"; }
    const juce::String getApplicationVersion() override    { return JUCE_APPLICATION_VERSION_STRING; }
    /** Soul opens once. A second start brings the window that's already there to the front, and ends. Tests run beside a Soul that's in use, except the one that tests this. */
    bool moreThanOneInstanceAllowed() override
    {
        const auto has = [] (const char* name) { return juce::SystemStats::getEnvironmentVariable (name, {}).isNotEmpty(); };
        if (has ("SOUL_LINK") && ! has ("SOUL_ONCE"))
            return true;
        // One that's still opening can't be asked for anything yet, and one that's closing is about to be gone.
        isComing = comingOrGoing().enter (20000);
       #if JUCE_WINDOWS
        // Windows lets only the program that was just started come to the front. It passes that on to the one that's already open.
        AllowSetForegroundWindow (ASFW_ANY);
       #endif
        return false;
    }
    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        if (companion != nullptr)
            companion->invite (commandLine);
        if (window != nullptr)
            window->act ("show");
    }

    void initialise (const juce::String& commandLine) override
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
           #elif JUCE_MAC
            if (song.hasFileExtension ("root"))
                return soul::mac::openWith (soul::mac::findProgram ("audio.root.daw"), song);
           #endif
            juce::ignoreUnused (song);
            return false;
        };
        companion = std::make_unique<soul::Companion> (soul::Companion::getSettingsFolder(), juce::File::getSpecialLocation (juce::File::userDocumentsDirectory).getChildFile ("Soul"), std::move (shell));
        if (! companion->start())
        {
            juce::NativeMessageBox::showAsync (juce::MessageBoxOptions().withTitle ("Soul").withMessage ("Soul couldn't start. If it's already open, look " SOUL_BESIDE ".").withButton ("OK"), [] (int) { quit(); });
            return;
        }
        companion->invite (commandLine);
        juce::MessageManager::callAsync ([] { if (std::exchange (isComing, false)) comingOrGoing().exit(); });    // by then JUCE listens for others
        const bool testing = juce::SystemStats::getEnvironmentVariable ("SOUL_LINK", {}).isNotEmpty();
       #if JUCE_MAC
        soul::mac::stayAwake();
       #endif
        window = std::make_unique<Window> (companion->getAddress() + (testing ? "?test" : ""));
        window->close = [this]
        {
            // While a DAW has Soul plugins, closing the window leaves the session running beside the clock.
            if (companion->countPlugins() > 0 && tray != nullptr)
               #if JUCE_MAC
                juce::Process::hide();      // and a click on the Dock brings it back
               #else
                window->setVisible (false);
               #endif
            else
                quit();
        };
        if (! testing)
        {
            tray = std::make_unique<Tray>();
            tray->open = [this] { window->act ("show"); };
            tray->quit = [] { quit(); };
        }
       #if JUCE_MAC && JUCE_WEB_BROWSER
        // Tests steer the page in this window through here, as they do in Edge on Windows. Only a Soul that was started for a test listens.
        if (const int port = juce::SystemStats::getEnvironmentVariable ("SOUL_STEER", {}).getIntValue(); testing && port > 0)
            wheel = std::make_unique<Wheel> (port, [this] { return window != nullptr ? window->page : nullptr; });
       #endif
    }
    void shutdown() override
    {
        if (window != nullptr)
            comingOrGoing().enter (0);    // until the very end: one that's started now waits for it, and then opens
        stopTimer();
       #if JUCE_MAC
        talkKey.reset();
        wheel.reset();
       #endif
        tray.reset();
        chooser.reset();
        window.reset();
        companion.reset();
    }
    void systemRequestedQuit() override    { quit(); }

private:
    static SoulApp& self()    { return *static_cast<SoulApp*> (getInstance()); }

    /** Held while Soul opens and while it closes. It outlives the application, and with it JUCE's own lock. */
    static juce::InterProcessLock& comingOrGoing()
    {
        static juce::InterProcessLock lock ("Soul is opening or closing");
        return lock;
    }
    static inline bool isComing = false;

    /** One key that works while the DAW is in front. It's only watched while the page asks for it, and no other key ever is. */
    void setTalkKey (const juce::String& name)
    {
       #if JUCE_MAC
        if (name == talkKeyName)
            return;
        talkKeyName = name;
        talkKey.reset();
        companion->talk (false);
        if (name.isNotEmpty())
            talkKey = std::make_unique<soul::mac::TalkKey> (name, [this] (bool down) { companion->talk (down); });
       #else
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
       #endif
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
   #if JUCE_MAC
    std::unique_ptr<soul::mac::TalkKey> talkKey;
    juce::String talkKeyName;
    std::unique_ptr<Wheel> wheel;
   #else
    int talkKey = 0;
    bool isDown = false;
   #endif
};

START_JUCE_APPLICATION (SoulApp)
