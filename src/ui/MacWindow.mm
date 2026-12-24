#include "MacWindow.h"
#import <AppKit/AppKit.h>
#import <AVFoundation/AVFoundation.h>
#import <QuartzCore/QuartzCore.h>
#include <algorithm>
#include <map>

namespace root::mac
{

static NSWindow* windowOf (juce::Component& component)
{
    auto* peer = component.getPeer();
    return peer != nullptr ? [(NSView*) peer->getNativeHandle() window] : nil;
}

void roundCorners (juce::Component& component, float radius)
{
    NSWindow* window = windowOf (component);
    if (window == nil)
        return;
    [window setOpaque: NO];
    [window setBackgroundColor: [NSColor clearColor]];
    NSView* view = [window contentView];
    [view setWantsLayer: YES];
    view.layer.cornerRadius = radius;
    view.layer.cornerCurve = kCACornerCurveContinuous;
    view.layer.masksToBounds = YES;
    [window invalidateShadow];
}

void darkenTitleBar (juce::Component& component)
{
    [windowOf (component) setAppearance: [NSAppearance appearanceNamed: NSAppearanceNameDarkAqua]];
}

void askForInputs (std::function<void (bool)> then)
{
    const auto status = [AVCaptureDevice authorizationStatusForMediaType: AVMediaTypeAudio];
    if (status != AVAuthorizationStatusNotDetermined)
        return then (status == AVAuthorizationStatusAuthorized);
    [AVCaptureDevice requestAccessForMediaType: AVMediaTypeAudio completionHandler: ^(BOOL allowed)
    {
        juce::MessageManager::callAsync ([then, allowed] { then (allowed); });
    }];
}

static std::function<void()>& keysChanged()
{
    static std::function<void()> then;
    return then;
}

static void tellOfKeys()
{
    juce::MessageManager::callAsync ([] { if (keysChanged() != nullptr) keysChanged()(); });
}

void whenKeysChange (std::function<void()> then)
{
    keysChanged() = std::move (then);
    isKeyHeld (0);      // from here on it's known, so the first note counts too
}

bool isKeyHeld (char key)
{
    static std::map<unsigned short, char> held;     // by the key itself, as Shift changes what it says
    static const bool listening = []
    {
        [NSEvent addLocalMonitorForEventsMatchingMask: NSEventMaskKeyDown | NSEventMaskKeyUp | NSEventMaskFlagsChanged handler: ^NSEvent* (NSEvent* event)
        {
            if (([event modifierFlags] & NSEventModifierFlagCommand) != 0)
                held.clear();       // it's a shortcut now, and macOS keeps quiet about letting go of keys during those
            else if ([event type] == NSEventTypeKeyUp)
                held.erase ([event keyCode]);
            else if ([event type] == NSEventTypeKeyDown)
            {
                NSString* text = [event charactersByApplyingModifiers: 0];
                if ([text length] == 1 && [text characterAtIndex: 0] < 128)
                    held[[event keyCode]] = (char) juce::CharacterFunctions::toLowerCase ((juce::juce_wchar) [text characterAtIndex: 0]);
            }
            tellOfKeys();
            return event;
        }];
        [[NSNotificationCenter defaultCenter] addObserverForName: NSApplicationDidResignActiveNotification object: nil queue: nil usingBlock: ^(NSNotification*) { held.clear(); tellOfKeys(); }];
        return true;
    }();
    juce::ignoreUnused (listening);
    return std::any_of (held.begin(), held.end(), [key] (const auto& one) { return one.second == key; });
}

} // namespace root::mac
