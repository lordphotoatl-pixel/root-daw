#include "Look.h"
#include "OurFolder.h"
#include <SoulFonts.h>
#include <utility>
#if JUCE_MAC
 #include "Mac.h"
#endif

#if JUCE_WINDOWS
 #include <stdlib.h>
#endif

namespace soul
{

juce::Font font (float size, bool bold)
{
    static const auto regular = juce::Typeface::createSystemTypefaceFor (SoulFonts::InterRegular_ttf, SoulFonts::InterRegular_ttfSize);
    static const auto heavy = juce::Typeface::createSystemTypefaceFor (SoulFonts::InterSemiBold_ttf, SoulFonts::InterSemiBold_ttfSize);
    return juce::Font (juce::FontOptions (bold ? heavy : regular).withHeight (size * 1.21f));
}

void paintSky (juce::Graphics& g, juce::Rectangle<int> area)
{
    const auto r = area.toFloat();
    g.setGradientFill ({ juce::Colour (0xff5c6871), r.getX(), r.getY(), juce::Colour (0xff272d33), r.getX(), r.getBottom(), false });
    g.fillRect (r);
    const auto cloud = [&] (float x, float y, float size, juce::uint32 c)
    {
        const juce::Point<float> middle (r.getX() + r.getWidth() * x, r.getY() + r.getHeight() * y);
        const float radius = r.getWidth() * size;
        g.setGradientFill ({ juce::Colour (c), middle.x, middle.y, juce::Colour (c).withAlpha (0.0f), middle.x + radius, middle.y, true });
        g.fillEllipse (juce::Rectangle<float> (radius * 2.0f, radius * 2.0f).withCentre (middle));
    };
    cloud (0.16f, 0.05f, 0.45f, 0x50c7d2da);
    cloud (0.75f, 0.18f, 0.50f, 0x3faab7c1);
    cloud (0.50f, 0.95f, 0.60f, 0x66171b20);
    cloud (0.95f, 0.90f, 0.45f, 0x2ad93848);
}

void paintGlass (juce::Graphics& g, juce::Rectangle<float> r, float corner, float strength)
{
    g.setColour (juce::Colour (0xff10161b).withAlpha (0.42f * strength));
    g.fillRoundedRectangle (r, corner);
    g.setGradientFill ({ juce::Colours::white.withAlpha (0.10f * strength), r.getX(), r.getY(), juce::Colours::white.withAlpha (0.015f), r.getX(), r.getBottom(), false });
    g.fillRoundedRectangle (r, corner);
    g.setGradientFill ({ juce::Colour (0xffe2eef8).withAlpha (0.34f * strength), r.getX(), r.getY(), juce::Colour (0xffe2eef8).withAlpha (0.08f), r.getX(), r.getBottom(), false });
    g.drawRoundedRectangle (r.reduced (0.5f), corner, 1.0f);
}

static juce::Path letter()
{
    juce::Path s;
    s.startNewSubPath (44.0f, 21.5f);
    s.cubicTo (41.4f, 17.5f, 37.0f, 15.5f, 32.0f, 15.5f);
    s.cubicTo (25.2f, 15.5f, 20.0f, 18.8f, 20.0f, 24.0f);
    s.cubicTo (20.0f, 35.5f, 44.0f, 29.0f, 44.0f, 40.5f);
    s.cubicTo (44.0f, 45.7f, 38.8f, 49.0f, 32.0f, 49.0f);
    s.cubicTo (26.7f, 49.0f, 22.0f, 46.8f, 19.5f, 42.5f);
    return s;
}

void paintLogoShape (juce::Graphics& g, juce::Rectangle<float> r, juce::Colour c)
{
    g.setColour (c);
    g.strokePath (letter(), juce::PathStrokeType (6.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), juce::AffineTransform::scale (r.getWidth() / 64.0f).translated (r.getX(), r.getY()));
}

void paintLogo (juce::Graphics& g, juce::Rectangle<float> r)
{
    // The same drawing as client/logo.svg, on a square of 64.
    const auto to = juce::AffineTransform::scale (r.getWidth() / 64.0f).translated (r.getX(), r.getY());
    juce::Path tile;
    const auto s = letter();
    tile.addRoundedRectangle (2.0f, 2.0f, 60.0f, 60.0f, 15.0f);
    g.setGradientFill ({ juce::Colour (0xff5b343d), r.getX(), r.getY(), juce::Colour (0xff2b2026), r.getRight(), r.getBottom(), false });
    g.fillPath (tile, to);
    g.setColour (juce::Colours::white.withAlpha (0.22f));
    g.strokePath (tile, juce::PathStrokeType (1.5f), to);
    g.setGradientFill ({ juce::Colour (0xffff7480), r.getX(), r.getY() + r.getHeight() * 0.2f, colour::red, r.getX(), r.getBottom() - r.getHeight() * 0.2f, false });
    g.strokePath (s, juce::PathStrokeType (6.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded), to);
    g.setColour (juce::Colours::white);
    g.fillEllipse (juce::Rectangle<float> (29.0f, 29.0f, 6.0f, 6.0f).transformedBy (to));
}

void GlassButton::paintButton (juce::Graphics& g, bool over, bool down)
{
    const auto r = getLocalBounds().toFloat().reduced (0.5f);
    const float corner = juce::jmin (9.0f, r.getHeight() * 0.5f), alpha = isEnabled() ? 1.0f : 0.4f;
    if (lit)
    {
        g.setGradientFill ({ colour::redLit.withAlpha (alpha), 0.0f, r.getY(), colour::red.withAlpha (alpha), 0.0f, r.getBottom(), false });
        g.fillRoundedRectangle (r, corner);
        g.setColour (juce::Colours::white.withAlpha (0.35f * alpha));
        g.drawRoundedRectangle (r, corner, 1.0f);
    }
    else
        paintGlass (g, r, corner, alpha);
    if (isEnabled() && (over || down))
    {
        g.setColour (juce::Colours::white.withAlpha (down ? 0.03f : 0.09f));
        g.fillRoundedRectangle (r, corner);
    }
    if (hasKeyboardFocus (false))
    {
        g.setColour (colour::redLit);
        g.drawRoundedRectangle (r.reduced (1.5f), corner - 1.0f, 1.5f);
    }
    g.setColour (colour::text.withAlpha (alpha));
    g.setFont (font (12.5f, lit));
    g.drawText (getButtonText(), getLocalBounds().reduced (6, 0), juce::Justification::centred);
}

juce::File findApp()
{
    if (const auto told = juce::SystemStats::getEnvironmentVariable ("SOUL_APP", {}); told.isNotEmpty())
        return juce::File (told);
   #if JUCE_WINDOWS
    for (const auto* where : { "HKEY_CURRENT_USER\\Software\\Shenaniganz\\Soul\\App", "HKEY_LOCAL_MACHINE\\Software\\Shenaniganz\\Soul\\App" })
        if (const auto path = juce::WindowsRegistry::getValue (where); juce::File::isAbsolutePath (path) && juce::File (path).existsAsFile())
            return juce::File (path);
    return juce::File::getSpecialLocation (juce::File::windowsLocalAppData).getChildFile ("Programs/Soul/Soul.exe");
   #elif JUCE_MAC
    const auto found = mac::findProgram ("audio.darktools.soul");      // wherever it was put
    return found.exists() ? found : juce::File ("/Applications/Soul.app");
   #else
    return {};
   #endif
}

#if JUCE_WEB_BROWSER
std::unique_ptr<PageView> PageView::create (const juce::String& address, const juce::String& folder)
{
   #if JUCE_WINDOWS
    const auto options = juce::WebBrowserComponent::Options()
        .withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
        .withKeepPageLoadedWhenBrowserIsHidden()
        .withWinWebView2Options (juce::WebBrowserComponent::Options::WinWebView2()
            .withUserDataFolder (ourFolder (juce::File::windowsLocalAppData).getChildFile (folder))
            .withBackgroundColour (juce::Colour (0xff343c43)).withStatusBarDisabled().withBuiltInErrorPageDisabled());
   #else
    juce::ignoreUnused (folder);
    const auto options = juce::WebBrowserComponent::Options().withKeepPageLoadedWhenBrowserIsHidden();
   #endif
    if (! juce::WebBrowserComponent::areOptionsSupported (options))
        return nullptr;
    return std::unique_ptr<PageView> (new PageView (options, address));
}

PageView::PageView (const juce::WebBrowserComponent::Options& options, const juce::String& address)
    : juce::WebBrowserComponent (options), home (address.upToFirstOccurrenceOf ("/index.html", false, false) + "/")
{
    goToURL (address);
}

void PageView::paint (juce::Graphics& g)
{
    paintSky (g, getLocalBounds());
    const auto middle = getLocalBounds().toFloat().withSizeKeepingCentre (juce::jmin (300.0f, (float) getWidth()), 110.0f);
    paintLogo (g, middle.withHeight (64.0f).withSizeKeepingCentre (64.0f, 64.0f));
    g.setColour (colour::text.withAlpha (0.75f));
    g.setFont (font (14.0f));
    g.drawText ("Soul is starting", middle.withTrimmedTop (80.0f), juce::Justification::centred);
}

bool PageView::pageAboutToLoad (const juce::String& where)
{
    if (where.startsWith (home) || where.startsWith ("blob:") || where == "about:blank")
        return true;
    newWindowAttemptingToLoad (where);
    return false;
}

bool PageView::pageLoadHadNetworkError (const juce::String& what)
{
    if (what != "soul:gone")
        return juce::WebBrowserComponent::pageLoadHadNetworkError (what);
    // Later, because WebView2 is still in the middle of saying so.
    juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<PageView> (this)] { if (safe != nullptr && safe->onGone) std::exchange (safe->onGone, nullptr)(); });
    return false;
}

void PageView::newWindowAttemptingToLoad (const juce::String& where)
{
    if (where.startsWith ("https://") || where.startsWith ("http://"))
        juce::URL (where).launchInDefaultBrowser();
}
#endif

} // namespace soul
