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

Dock::Dock (Context context) : mixer (context), notes (context), kiln (context, "kiln")
{
    add ("Mixer", "Levels, pan and meters (1)", Colours::muted, mixer);
    add ("Notes", "Piano roll for the selected note clip (2)", Colours::muted, notes);
    add ("Kiln", "Instruments and effects for the selected track (3)", Colours::kiln, kiln);
    show (0);
}

Dock::~Dock() = default;

void Dock::add (const juce::String& name, const juce::String& tooltip, juce::Colour colour, juce::Component& panel)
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
    pages.push_back ({ std::move (tab), &panel });
}

void Dock::show (int page)
{
    if (page == ViewState::kInstruments)
    {
        kiln.showInstruments();
        page = ViewState::kKiln;
    }
    current = juce::jlimit (0, (int) pages.size() - 1, page);
    for (int i = 0; i < (int) pages.size(); ++i)
    {
        pages[(size_t) i].tab->setToggleState (i == current, juce::dontSendNotification);
        pages[(size_t) i].panel->setVisible (i == current);
    }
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
}

} // namespace root
