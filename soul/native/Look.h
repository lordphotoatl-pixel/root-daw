#pragma once
// Smoky glass and crimson for what isn't a page: the plugin's own face, and the app's when there's no page to show.
#include <juce_gui_extra/juce_gui_extra.h>

namespace soul
{

namespace colour
{
    const juce::Colour red { 0xffd93848 }, redLit { 0xfff2606c }, text { 0xfff2f5f7 }, soft { 0xffb4bfc8 }, faint { 0xff8b98a3 }, good { 0xff63d6a2 };
}

juce::Font font (float size, bool bold = false);
/** An overcast sky. */
void paintSky (juce::Graphics&, juce::Rectangle<int>);
void paintGlass (juce::Graphics&, juce::Rectangle<float>, float corner = 12.0f, float strength = 1.0f);
void paintLogo (juce::Graphics&, juce::Rectangle<float>);
/** Only the letter, in one colour. */
void paintLogoShape (juce::Graphics&, juce::Rectangle<float>, juce::Colour);

class GlassButton : public juce::Button
{
public:
    explicit GlassButton (const juce::String& says) : juce::Button (says) { setButtonText (says); }
    void setLit (bool on)    { if (lit != on) { lit = on; repaint(); } }
    void paintButton (juce::Graphics&, bool over, bool down) override;

private:
    bool lit = false;
};

/** Where the Soul app is, if it's here. */
juce::File findApp();

#if JUCE_WEB_BROWSER
/** Shows the app's own page, and nothing else. */
class PageView : public juce::WebBrowserComponent
{
public:
    /** Null when Edge's WebView2 isn't on this computer. */
    static std::unique_ptr<PageView> create (const juce::String& address, const juce::String& folder);
    bool pageAboutToLoad (const juce::String&) override;
    void newWindowAttemptingToLoad (const juce::String&) override;
    /** What's there until the page is: right after installing, Windows can need many seconds for the first one. */
    void paint (juce::Graphics&) override;
    bool pageLoadHadNetworkError (const juce::String&) override;
    /** Called when what shows the page has crashed. This view stays empty then; make a new one. */
    std::function<void()> onGone;

private:
    PageView (const juce::WebBrowserComponent::Options& options, const juce::String& address);
    const juce::String home;
};
#endif

} // namespace soul
