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
