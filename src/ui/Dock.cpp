#include "Dock.h"

namespace root
{

static constexpr int kTabHeight = 30;

class Dock::Tab : public juce::Button
{
public:
    Tab (const juce::String& name, const juce::String& tooltip, juce::Colour c) : Button (name), colour (c)
    {
        setTooltip (tooltip);
        setWantsKeyboardFocus (false);
        setMouseClickGrabsKeyboardFocus (false);
    }
    void paintButton (juce::Graphics& g, bool over, bool) override
    {
        const bool on = getToggleState();
        if (on)
        {
            g.fillAll (Colours::ground);
            g.setColour (colour);
            g.fillRect (0, 0, getWidth(), 2);
        }
        g.setColour (on ? Colours::text : over ? Colours::text.withAlpha (0.8f) : Colours::muted);
        g.setFont (font (15.0f, Weight::semibold));
        g.drawText (getName(), getLocalBounds(), juce::Justification::centred, false);
    }

private:
    juce::Colour colour;
};

Dock::Dock (Context context) : mixer (context), notes (context), kiln (context, "kiln"), echo (context), stomp (context)
{
    add ("Mixer", "Levels, pan and meters (1)", Colours::muted, mixer);
    add ("Notes", "Piano roll for the selected note clip (2)", Colours::muted, notes);
    add ("Kiln", "Instruments and effects for the selected track (3)", Colours::kiln, kiln);
    add ("Echo", "Vocals for the selected track: tuning, takes and effects (4)", Colours::echo, echo, &echo.getSwitch());
    add ("Stomp", "Pedals, amps and instruments for the selected track, and strings, keys and pads to play them (5)", Colours::stomp, stomp, &stomp.getSwitch());
    show (0);
}

Dock::~Dock() = default;

void Dock::add (const juce::String& name, const juce::String& tooltip, juce::Colour colour, juce::Component& panel, juce::Component* extras)
{
    auto tab = std::make_unique<Tab> (name, tooltip, colour);
    tab->onClick = [this, index = (int) pages.size()]
    {
        show (index);
        if (onTabChosen)
            onTabChosen();
    };
    addAndMakeVisible (*tab);
    addChildComponent (panel);
    if (extras != nullptr)
        addChildComponent (extras);
    pages.push_back ({ std::move (tab), &panel, extras });
}

void Dock::show (int page)
{
    if (page == ViewState::kInstruments)
    {
        kiln.showInstruments();
        page = ViewState::kKiln;
    }
    if (page == ViewState::kPitch || page == ViewState::kTakes)
    {
        echo.showView (page == ViewState::kPitch ? 1 : 2);
        page = ViewState::kEcho;
    }
    current = juce::jlimit (0, (int) pages.size() - 1, page);
    for (int i = 0; i < (int) pages.size(); ++i)
    {
        pages[(size_t) i].tab->setToggleState (i == current, juce::dontSendNotification);
        pages[(size_t) i].panel->setVisible (i == current);
        if (auto* extras = pages[(size_t) i].extras)
            extras->setVisible (i == current);
    }
}

bool Dock::handleKey (const juce::KeyPress& key)
{
    return current == ViewState::kNotes ? notes.handleKey (key) : current == ViewState::kEcho && echo.handleKey (key);
}

void Dock::paint (juce::Graphics& g)
{
    g.fillAll (Colours::panel);
}

void Dock::resized()
{
    auto area = getLocalBounds();
    auto tabs = area.removeFromTop (kTabHeight);
    for (auto& page : pages)
    {
        page.tab->setBounds (tabs.removeFromLeft (84));
        page.panel->setBounds (area);
    }
    for (auto& page : pages)
        if (page.extras != nullptr)
            page.extras->setTopLeftPosition (tabs.getX() + 20, tabs.getY());
}

} // namespace root
