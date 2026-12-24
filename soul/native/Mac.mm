#include "Mac.h"
#import <AppKit/AppKit.h>
#import <Carbon/Carbon.h>
#import <QuartzCore/QuartzCore.h>
#import <WebKit/WebKit.h>
#import <objc/runtime.h>

namespace soul::mac
{

static NSWindow* windowOf (juce::Component& component)
{
    auto* peer = component.getPeer();
    return peer != nullptr ? [(NSView*) peer->getNativeHandle() window] : nil;
}
static juce::String text (NSString* s)          { return s != nil ? juce::String::fromUTF8 ([s UTF8String]) : juce::String(); }
static NSString* text (const juce::String& s)   { return [NSString stringWithUTF8String: s.toRawUTF8()]; }

void roundCorners (juce::Component& component, float radius)
{
    NSWindow* window = windowOf (component);
    if (window == nil)
        return;
    [window setOpaque: NO];
    [window setBackgroundColor: [NSColor clearColor]];
    [window setHasShadow: YES];
    NSView* view = [window contentView];
    [view setWantsLayer: YES];
    view.layer.cornerRadius = radius;
    view.layer.cornerCurve = kCACornerCurveContinuous;
    view.layer.masksToBounds = YES;
    [window invalidateShadow];
}

void drag (juce::Component& component)
{
    NSWindow* window = windowOf (component);
    if (window == nil || ([NSEvent pressedMouseButtons] & 1) == 0)
        return;
    // The page asked for this a moment after the button went down, so the event it began with is made again.
    NSEvent* event = [NSEvent mouseEventWithType: NSEventTypeLeftMouseDown location: [window mouseLocationOutsideOfEventStream] modifierFlags: 0
                                       timestamp: [[NSProcessInfo processInfo] systemUptime] windowNumber: [window windowNumber] context: nil eventNumber: 0 clickCount: 1 pressure: 1.0f];
    [window performWindowDragWithEvent: event];
}

void listenForKeys (std::function<bool (const juce::String&)> used)
{
    [NSEvent addLocalMonitorForEventsMatchingMask: NSEventMaskKeyDown handler: ^NSEvent* (NSEvent* event)
    {
        const auto mods = [event modifierFlags] & (NSEventModifierFlagCommand | NSEventModifierFlagControl | NSEventModifierFlagOption | NSEventModifierFlagShift);
        const auto key = text ([event charactersIgnoringModifiers]).toLowerCase();
        const char* what = mods == NSEventModifierFlagCommand && key == "w" ? "close" : mods == NSEventModifierFlagCommand && key == "m" ? "min"
                         : mods == (NSEventModifierFlagCommand | NSEventModifierFlagControl) && key == "f" ? "max" : nullptr;
        return what != nullptr && used (what) ? nil : event;
    }];
}

void stayAwake()
{
    static id<NSObject> activity = [[[NSProcessInfo processInfo] beginActivityWithOptions: NSActivityUserInitiatedAllowingIdleSystemSleep | NSActivityLatencyCritical reason: @"Sound between your DAW and other people"] retain];
    juce::ignoreUnused (activity);
}

//==============================================================================
static WKWebView* pageIn (NSView* view)
{
    if ([view isKindOfClass: [WKWebView class]])
        return (WKWebView*) view;
    for (NSView* inner in [view subviews])
        if (WKWebView* found = pageIn (inner))
            return found;
    return nil;
}

/** Gives JUCE's delegate a method that it lacks. */
static void teach (id delegate, Protocol* from, SEL method, id block)
{
    if (delegate != nil && ! [delegate respondsToSelector: method])
        class_addMethod ([delegate class], method, imp_implementationWithBlock (block), protocol_getMethodDescription (from, method, NO, YES).types);
}

void setUpPage (juce::Component& component)
{
    NSWindow* window = windowOf (component);
    WKWebView* page = window != nil ? pageIn ([window contentView]) : nil;
    if (page == nil)
        return;
    if (@available (macOS 12.0, *))
    {
        // JUCE only ever shows Soul's own page here (PageView sees to that), so what remains is macOS's question about the microphone.
        id ui = [page UIDelegate];
        teach (ui, @protocol (WKUIDelegate), @selector (webView:requestMediaCapturePermissionForOrigin:initiatedByFrame:type:decisionHandler:),
               ^(id, WKWebView*, WKSecurityOrigin* origin, WKFrameInfo* frame, WKMediaCaptureType type, void (^decide) (WKPermissionDecision))
               {
                   const bool ours = [[origin host] isEqualToString: @"127.0.0.1"] && [frame isMainFrame] && type == WKMediaCaptureTypeMicrophone;
                   decide (ours ? WKPermissionDecisionGrant : WKPermissionDecisionDeny);
               });
        [page setUIDelegate: nil];      // it looks at what its delegate can do only when it gets one
        [page setUIDelegate: ui];
    }
    // While the DAW is in front the page can't be seen, and it has to go on as if it could.
    const auto seen = NSSelectorFromString (@"_setWindowOcclusionDetectionEnabled:");
    if ([page respondsToSelector: seen])
        reinterpret_cast<void (*) (id, SEL, BOOL)> ([page methodForSelector: seen]) (page, seen, NO);
}

//==============================================================================
juce::File findProgram (const juce::String& id)
{
    NSURL* url = [[NSWorkspace sharedWorkspace] URLForApplicationWithBundleIdentifier: text (id)];
    return url != nil ? juce::File (text ([url path])) : juce::File();
}

bool openWith (const juce::File& program, const juce::File& file)
{
    if (! program.exists() || ! file.exists())
        return false;
    [[NSWorkspace sharedWorkspace] openURLs: @[[NSURL fileURLWithPath: text (file.getFullPathName())]] withApplicationAtURL: [NSURL fileURLWithPath: text (program.getFullPathName())]
                              configuration: [NSWorkspaceOpenConfiguration configuration] completionHandler: nil];
    return true;
}

//==============================================================================
struct TalkKey::Inside : private juce::Timer
{
    Inside (const juce::String& name, std::function<void (bool)> c) : changed (std::move (c))
    {
        static const std::map<juce::String, UInt32> keys { { "F13", kVK_F13 }, { "F8", kVK_F8 }, { "F9", kVK_F9 } }, held { { "RightControl", kVK_RightControl }, { "RightOption", kVK_RightOption } };
        if (const auto found = keys.find (name); found != keys.end())
        {
            const EventTypeSpec types[] = { { kEventClassKeyboard, kEventHotKeyPressed }, { kEventClassKeyboard, kEventHotKeyReleased } };
            InstallApplicationEventHandler ([] (EventHandlerCallRef, EventRef event, void* me) -> OSStatus
            {
                static_cast<Inside*> (me)->changed (GetEventKind (event) == kEventHotKeyPressed);
                return noErr;
            }, 2, types, this, &handler);
            RegisterEventHotKey (found->second, 0, { 'Soul', 1 }, GetApplicationEventTarget(), 0, &hotKey);
        }
        else if (const auto other = held.find (name); other != held.end())
        {
            // Ctrl and Option can't be hot keys by themselves, so this one key is looked at instead.
            watched = (CGKeyCode) other->second;
            startTimer (25);
        }
    }
    ~Inside() override
    {
        stopTimer();
        if (hotKey != nullptr)
            UnregisterEventHotKey (hotKey);
        if (handler != nullptr)
            RemoveEventHandler (handler);
    }
    void timerCallback() override
    {
        if (const bool now = CGEventSourceKeyState (kCGEventSourceStateCombinedSessionState, watched); now != isDown)
            changed (isDown = now);
    }

    std::function<void (bool)> changed;
    EventHotKeyRef hotKey = nullptr;
    EventHandlerRef handler = nullptr;
    CGKeyCode watched = 0;
    bool isDown = false;
};

TalkKey::TalkKey (const juce::String& name, std::function<void (bool)> changed) : inside (std::make_unique<Inside> (name, std::move (changed))) {}
TalkKey::~TalkKey() = default;

} // namespace soul::mac
