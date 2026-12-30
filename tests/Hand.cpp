#include "Hand.h"
#include <map>

#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <windows.h>
#elif JUCE_MAC
 #include <ApplicationServices/ApplicationServices.h>
#elif JUCE_LINUX
 #include <dlfcn.h>
#endif

#if JUCE_WINDOWS
struct Hand::Native
{
    static void send (INPUT input)    { SendInput (1, &input, sizeof (input)); }
    bool ok = GetSystemMetrics (SM_CXSCREEN) > 0;
};

void Hand::postMove (juce::Point<int> to)
{
    const auto p = juce::Desktop::getInstance().getDisplays().logicalToPhysical (to);
    INPUT input {};
    input.type = INPUT_MOUSE;
    const int left_ = GetSystemMetrics (SM_XVIRTUALSCREEN), top = GetSystemMetrics (SM_YVIRTUALSCREEN), width = GetSystemMetrics (SM_CXVIRTUALSCREEN), height = GetSystemMetrics (SM_CYVIRTUALSCREEN);
    input.mi.dx = (LONG) (((double) (p.x - left_) + 0.5) * 65536.0 / width);
    input.mi.dy = (LONG) (((double) (p.y - top) + 0.5) * 65536.0 / height);
    input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    Native::send (input);
}

void Hand::postButton (Button button, bool down)
{
    INPUT input {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = button == left ? (down ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_LEFTUP) : (down ? MOUSEEVENTF_RIGHTDOWN : MOUSEEVENTF_RIGHTUP);
    Native::send (input);
}

void Hand::postWheel (int notches)
{
    INPUT input {};
    input.type = INPUT_MOUSE;
    input.mi.dwFlags = MOUSEEVENTF_WHEEL;
    input.mi.mouseData = (DWORD) (notches * WHEEL_DELTA);
    Native::send (input);
}

void Hand::postKey (int code, bool down)
{
    using K = juce::KeyPress;
    INPUT input {};
    input.type = INPUT_KEYBOARD;
    const std::pair<int, WORD> special[] = { { K::spaceKey, VK_SPACE }, { K::returnKey, VK_RETURN }, { K::escapeKey, VK_ESCAPE }, { K::deleteKey, VK_DELETE }, { K::backspaceKey, VK_BACK }, { K::homeKey, VK_HOME },
                                             { K::leftKey, VK_LEFT }, { K::rightKey, VK_RIGHT }, { K::upKey, VK_UP }, { K::downKey, VK_DOWN }, { K::F1Key, VK_F1 }, { K::F2Key, VK_F2 }, { K::F3Key, VK_F3 }, { K::F4Key, VK_F4 }, { K::F5Key, VK_F5 }, { K::F6Key, VK_F6 }, { K::F7Key, VK_F7 }, { K::F8Key, VK_F8 }, { K::F9Key, VK_F9 }, { K::F10Key, VK_F10 }, { K::F11Key, VK_F11 },
                                             { K::pageUpKey, VK_PRIOR }, { K::pageDownKey, VK_NEXT }, { K::endKey, VK_END }, { K::tabKey, VK_TAB },
                                             { ',', VK_OEM_COMMA }, { '.', VK_OEM_PERIOD }, { '-', VK_OEM_MINUS }, { '=', VK_OEM_PLUS }, { -1, VK_CONTROL }, { -2, VK_SHIFT }, { -3, VK_MENU } };
    input.ki.wVk = (WORD) juce::CharacterFunctions::toUpperCase ((juce::juce_wchar) code);
    if (code > 32 && code < 127 && ! juce::CharacterFunctions::isLetterOrDigit ((juce::juce_wchar) code))
        input.ki.wVk = (WORD) (VkKeyScanW ((WCHAR) code) & 0xff);
    for (const auto& [from, to] : special)
        if (from == code)
        {
            input.ki.wVk = to;
            if (to == VK_DELETE || to == VK_HOME || (to >= VK_LEFT && to <= VK_DOWN))
                input.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
        }
    input.ki.wScan = (WORD) MapVirtualKey (input.ki.wVk, MAPVK_VK_TO_VSC);
    if (! down)
        input.ki.dwFlags |= KEYEVENTF_KEYUP;
    Native::send (input);
}

#elif JUCE_LINUX
struct Hand::Native
{
    Native()
    {
        if (x11 == nullptr || test == nullptr)
            return;
        find (x11, "XOpenDisplay", openDisplay);    find (x11, "XCloseDisplay", closeDisplay);    find (x11, "XSync", sync);    find (x11, "XKeysymToKeycode", keycodeOf);
        find (test, "XTestFakeMotionEvent", motion);    find (test, "XTestFakeButtonEvent", button);    find (test, "XTestFakeKeyEvent", key);
        if (openDisplay != nullptr && motion != nullptr && button != nullptr && key != nullptr)
            display = openDisplay (nullptr);
        // As every JUCE app does: asking about a window that has just closed is no reason to stop.
        int (*(*setErrorHandler) (int (*) (void*, void*))) (void*, void*) = nullptr;
        if (find (x11, "XSetErrorHandler", setErrorHandler); setErrorHandler != nullptr)
            setErrorHandler ([] (void*, void*) { return 0; });
        ok = display != nullptr;
    }
    ~Native()
    {
        if (display != nullptr)
            closeDisplay (display);
    }
    template <typename Function> static void find (void* library, const char* name, Function& function)    { function = reinterpret_cast<Function> (dlsym (library, name)); }
    void* x11 = dlopen ("libX11.so.6", RTLD_NOW);
    void* test = dlopen ("libXtst.so.6", RTLD_NOW);
    void* (*openDisplay) (const char*) = nullptr;
    int (*closeDisplay) (void*) = nullptr;
    int (*sync) (void*, int) = nullptr;
    unsigned char (*keycodeOf) (void*, unsigned long) = nullptr;
    int (*motion) (void*, int, int, int, unsigned long) = nullptr;
    int (*button) (void*, unsigned int, int, unsigned long) = nullptr;
    int (*key) (void*, unsigned int, int, unsigned long) = nullptr;
    void* display = nullptr;
    bool ok = false;
};

void Hand::postMove (juce::Point<int> to)
{
    const auto p = juce::Desktop::getInstance().getDisplays().logicalToPhysical (to);
    native->motion (native->display, -1, p.x, p.y, 0);
    native->sync (native->display, 0);
}

void Hand::postButton (Button which, bool down)
{
    native->button (native->display, which == left ? 1 : 3, down, 0);
    native->sync (native->display, 0);
}

void Hand::postWheel (int notches)
{
    for (int i = 0; i < std::abs (notches); ++i)
        for (const bool down : { true, false })
            native->button (native->display, notches > 0 ? 4 : 5, down, 0);
    native->sync (native->display, 0);
}

void Hand::postKey (int code, bool down)
{
    using K = juce::KeyPress;
    const std::pair<int, unsigned long> special[] = { { K::spaceKey, 0x20 }, { K::returnKey, 0xff0d }, { K::escapeKey, 0xff1b }, { K::deleteKey, 0xffff }, { K::backspaceKey, 0xff08 }, { K::homeKey, 0xff50 },
                                                      { K::leftKey, 0xff51 }, { K::upKey, 0xff52 }, { K::rightKey, 0xff53 }, { K::downKey, 0xff54 }, { K::F1Key, 0xffbe }, { K::F2Key, 0xffbf }, { K::F3Key, 0xffc0 }, { K::F4Key, 0xffc1 }, { K::F5Key, 0xffc2 }, { K::F6Key, 0xffc3 }, { K::F7Key, 0xffc4 }, { K::F8Key, 0xffc5 }, { K::F9Key, 0xffc6 }, { K::F10Key, 0xffc7 }, { K::F11Key, 0xffc8 },
                                                      { K::pageUpKey, 0xff55 }, { K::pageDownKey, 0xff56 }, { K::endKey, 0xff57 }, { K::tabKey, 0xff09 },
                                                      { -1, 0xffe3 }, { -2, 0xffe1 }, { -3, 0xffe9 } };
    auto symbol = (unsigned long) juce::CharacterFunctions::toLowerCase ((juce::juce_wchar) code);
    for (const auto& [from, to] : special)
        if (from == code)
            symbol = to;
    native->key (native->display, native->keycodeOf (native->display, symbol), down, 0);
    native->sync (native->display, 0);
}

#elif JUCE_MAC
struct Hand::Native
{
    void send (CGEventRef event) const
    {
        CGEventSetFlags (event, flags);
        CGEventPost (kCGHIDEventTap, event);
        CFRelease (event);
    }
    void mouse (CGEventType type, CGMouseButton button, int clicks) const
    {
        auto* event = CGEventCreateMouseEvent (source, type, at, button);
        CGEventSetIntegerValueField (event, kCGMouseEventClickState, clicks);
        send (event);
    }
    const CGEventSourceRef source = CGEventSourceCreate (kCGEventSourceStateHIDSystemState);
    CGPoint at {}, pressedAt {};
    CGEventFlags flags = 0;
    bool held[2] {};
    int clicks = 1;
    juce::uint32 pressed = 0;
    const bool ok = AXIsProcessTrusted();
};

void Hand::postMove (juce::Point<int> to)
{
    native->at = CGPointMake (to.x, to.y);
    native->mouse (native->held[0] ? kCGEventLeftMouseDragged : native->held[1] ? kCGEventRightMouseDragged : kCGEventMouseMoved, native->held[1] ? kCGMouseButtonRight : kCGMouseButtonLeft, native->clicks);
}

void Hand::postButton (Button button, bool down)
{
    if (down)
    {
        // Whoever posts a click says which one in a row it is.
        const auto now = juce::Time::getMillisecondCounter();
        const bool again = now - native->pressed < 400 && std::abs (native->at.x - native->pressedAt.x) < 4 && std::abs (native->at.y - native->pressedAt.y) < 4;
        native->clicks = again ? native->clicks + 1 : 1;
        native->pressed = now;
        native->pressedAt = native->at;
    }
    native->held[button] = down;
    native->mouse (button == left ? (down ? kCGEventLeftMouseDown : kCGEventLeftMouseUp) : (down ? kCGEventRightMouseDown : kCGEventRightMouseUp), button == left ? kCGMouseButtonLeft : kCGMouseButtonRight, native->clicks);
}

void Hand::postWheel (int notches)
{
    native->send (CGEventCreateScrollWheelEvent (native->source, kCGScrollEventUnitLine, 1, notches * 3));
}

void Hand::postKey (int code, bool down)
{
    using K = juce::KeyPress;
    static const std::map<int, CGKeyCode> all { { 'a', 0 }, { 's', 1 }, { 'd', 2 }, { 'f', 3 }, { 'h', 4 }, { 'g', 5 }, { 'z', 6 }, { 'x', 7 }, { 'c', 8 }, { 'v', 9 }, { 'b', 11 }, { 'q', 12 }, { 'w', 13 }, { 'e', 14 }, { 'r', 15 },
                                                { 'y', 16 }, { 't', 17 }, { '1', 18 }, { '2', 19 }, { '3', 20 }, { '4', 21 }, { '6', 22 }, { '5', 23 }, { '=', 24 }, { '9', 25 }, { '7', 26 }, { '-', 27 }, { '8', 28 }, { '0', 29 },
                                                { 'o', 31 }, { 'u', 32 }, { 'i', 34 }, { 'p', 35 }, { 'l', 37 }, { 'j', 38 }, { '\'', 39 }, { 'k', 40 }, { ';', 41 }, { ',', 43 }, { '/', 44 }, { 'n', 45 }, { 'm', 46 }, { '.', 47 },
                                                { K::returnKey, 36 }, { K::tabKey, 48 }, { K::spaceKey, 49 }, { K::backspaceKey, 51 }, { K::escapeKey, 53 }, { K::deleteKey, 117 }, { K::homeKey, 115 }, { K::endKey, 119 },
                                                { K::pageUpKey, 116 }, { K::pageDownKey, 121 }, { K::leftKey, 123 }, { K::rightKey, 124 }, { K::downKey, 125 }, { K::upKey, 126 }, { K::F1Key, 122 }, { K::F2Key, 120 },
                                                { K::F5Key, 96 }, { K::F6Key, 97 }, { K::F7Key, 98 }, { K::F8Key, 100 }, { K::F9Key, 101 }, { K::F10Key, 109 }, { K::F11Key, 103 }, { -1, 55 }, { -2, 56 }, { -3, 58 }, { -4, 59 } };
    const auto found = all.find (code > 0 && code < 128 ? (int) juce::CharacterFunctions::toLowerCase ((juce::juce_wchar) code) : code);
    if (found == all.end())
        return;
    // -1 is what shortcuts are made with: Cmd here. -4 is the key that says Ctrl.
    if (const CGEventFlags flag = code == -1 ? kCGEventFlagMaskCommand : code == -2 ? kCGEventFlagMaskShift : code == -3 ? kCGEventFlagMaskAlternate : code == -4 ? kCGEventFlagMaskControl : 0; flag != 0)
        native->flags = down ? native->flags | flag : native->flags & ~flag;
    native->send (CGEventCreateKeyboardEvent (native->source, found->second, down));
}

#else
struct Hand::Native { bool ok = false; };
void Hand::postMove (juce::Point<int>) {}
void Hand::postButton (Button, bool) {}
void Hand::postWheel (int) {}
void Hand::postKey (int, bool) {}
#endif

//==============================================================================
Hand::Hand() : native (std::make_unique<Native>()) {}
Hand::~Hand() = default;
bool Hand::works() const    { return native->ok && ! juce::Desktop::getInstance().getDisplays().displays.isEmpty(); }

void Hand::wait (int milliseconds)    { juce::MessageManager::getInstance()->runDispatchLoopUntil (milliseconds); }

void Hand::moveTo (juce::Point<int> screen)
{
    postMove (at = screen);
    wait (6);
}

static bool isDown()    { return juce::Desktop::getInstance().getMainMouseSource().isDragging(); }

static bool waitFor (bool down)
{
    for (int i = 0; i < 400; ++i)
    {
        if (isDown() == down)
            return true;
        Hand::wait (5);
    }
    return false;
}

bool Hand::press (Button button)
{
    postButton (button, true);
    return waitFor (true);
}

bool Hand::letGo (Button button)
{
    postButton (button, false);
    const bool noticed = waitFor (false);
    wait (6);
    lastUp = juce::Time::getMillisecondCounter();
    return noticed;
}

bool Hand::click (juce::Point<int> screen, Button button)
{
    // Not so soon after the last one that the two of them are a double click.
    if (const auto since = juce::Time::getMillisecondCounter() - lastUp; since < (juce::uint32) juce::MouseEvent::getDoubleClickTimeout() && at.getDistanceFrom (screen) < 30)
        wait (juce::MouseEvent::getDoubleClickTimeout() - (int) since + 10);
    moveTo (screen);
    const bool pressed = press (button);
    return letGo (button) && pressed;
}

bool Hand::doubleClick (juce::Point<int> screen)
{
    // At a person's pace whatever the program is busy with: a button that is held for 300 ms isn't a click any more, so
    // this mustn't wait for a slow picture between pressing and letting go.
    const int usual = juce::MouseEvent::getDoubleClickTimeout();
    if (const auto since = juce::Time::getMillisecondCounter() - lastUp; since < (juce::uint32) usual && at.getDistanceFrom (screen) < 30)
        wait (usual - (int) since + 10);
    moveTo (screen);
    juce::MouseEvent::setDoubleClickTimeout (500);
    auto& desktop = juce::Desktop::getInstance();
    const int clicks = desktop.getMouseButtonClickCounter();
    for (const bool down : { true, false, true, false })
    {
        postButton (left, down);
        juce::Thread::sleep (50);
    }
    bool noticed = false;
    for (int i = 0; i < 400 && ! noticed; ++i)
    {
        wait (5);
        noticed = desktop.getMouseButtonClickCounter() >= clicks + 2 && ! isDown();
    }
    wait (6);
    lastUp = juce::Time::getMillisecondCounter();
    juce::MouseEvent::setDoubleClickTimeout (usual);
    return noticed;
}

bool Hand::drag (juce::Point<int> from, juce::Point<int> to, Button button, int steps)
{
    if (at.getDistanceFrom (from) < 30)
        wait (juce::MouseEvent::getDoubleClickTimeout() + 10);
    moveTo (from);
    const bool pressed = press (button);
    for (int i = 1; i <= steps; ++i)
        moveTo (from + (to - from) * i / steps);
    wait (15);
    return letGo (button) && pressed;
}

void Hand::wheel (int notches)
{
    postWheel (notches);
    wait (20);
}

void Hand::keyDown (int code)    { postKey (code, true); wait (10); }
void Hand::keyUp (int code)      { postKey (code, false); wait (10); }

void Hand::hold (int modifiers)
{
    if (modifiers & juce::ModifierKeys::commandModifier)  keyDown (-1);
   #if JUCE_MAC
    if (modifiers & juce::ModifierKeys::ctrlModifier)     keyDown (-4);
   #endif
    if (modifiers & juce::ModifierKeys::shiftModifier)    keyDown (-2);
    if (modifiers & juce::ModifierKeys::altModifier)      keyDown (-3);
}

void Hand::letGoOf (int modifiers)
{
    if (modifiers & juce::ModifierKeys::altModifier)      keyUp (-3);
    if (modifiers & juce::ModifierKeys::shiftModifier)    keyUp (-2);
   #if JUCE_MAC
    if (modifiers & juce::ModifierKeys::ctrlModifier)     keyUp (-4);
   #endif
    if (modifiers & juce::ModifierKeys::commandModifier)  keyUp (-1);
}

void Hand::key (int code, int modifiers)
{
    hold (modifiers);
    keyDown (code);
    keyUp (code);
    letGoOf (modifiers);
    wait (15);
}

void Hand::type (const juce::String& text)
{
    for (const auto letter : text)
        key (letter == ' ' ? juce::KeyPress::spaceKey : (int) letter);
}
