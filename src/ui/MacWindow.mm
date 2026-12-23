#include "MacWindow.h"
#import <AppKit/AppKit.h>
#import <AVFoundation/AVFoundation.h>
#import <QuartzCore/QuartzCore.h>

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

void letGoAfterResizing()
{
    [[NSNotificationCenter defaultCenter] addObserverForName: NSWindowWillStartLiveResizeNotification object: nil queue: nil usingBlock: ^(NSNotification* note)
    {
        NSWindow* window = [note object];
        __block int checksWithoutButton = 0;
        NSTimer* timer = [NSTimer timerWithTimeInterval: 0.05 repeats: YES block: ^(NSTimer* t)
        {
            if (FILE* f = fopen ("/tmp/resize.log", "a")) { fprintf (f, "%d%d ", (int) [window inLiveResize], (int) [NSEvent pressedMouseButtons]); fclose (f); }
            if (! [window inLiveResize])
                return [t invalidate];
            checksWithoutButton = ([NSEvent pressedMouseButtons] & 1) != 0 ? 0 : checksWithoutButton + 1;
            if (checksWithoutButton < 3)    // the real one may still be on its way
                return;
            checksWithoutButton = 0;
            [NSApp postEvent: [NSEvent mouseEventWithType: NSEventTypeLeftMouseUp
                                                 location: [window mouseLocationOutsideOfEventStream]
                                            modifierFlags: 0
                                                timestamp: [[NSProcessInfo processInfo] systemUptime]
                                             windowNumber: [window windowNumber]
                                                  context: nil
                                              eventNumber: 0
                                               clickCount: 1
                                                 pressure: 0]
                     atStart: NO];
        }];
        // The system runs a loop of its own, in this mode, while an edge is being dragged.
        [[NSRunLoop mainRunLoop] addTimer: timer forMode: NSEventTrackingRunLoopMode];
    }];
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

} // namespace root::mac
