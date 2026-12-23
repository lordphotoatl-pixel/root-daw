#pragma once

#include "Theme.h"

namespace root
{

/** The buttons in the row of tabs that switch between a module's views. */
class ViewSwitch : public juce::Component
{
public:
    struct Item { const char *name, *tooltip; };

    ViewSwitch (std::initializer_list<Item> items, juce::Colour colour)
    {
        for (const auto& item : items)
        {
            auto button = std::make_unique<juce::TextButton> (item.name);
            button->setTooltip (item.tooltip);
            button->setColour (juce::TextButton::buttonOnColourId, colour.withMultipliedBrightness (0.45f));
            button->setColour (juce::TextButton::textColourOnId, Colours::text);
            button->onClick = [this, index = (int) buttons.size()] { onChosen (index); };
            addAndMakeVisible (*button);
            buttons.push_back (std::move (button));
        }
        keepKeyboardFree (*this);
        setSize (82 * (int) buttons.size(), 30);
    }
    std::function<void (int view)> onChosen;
    void show (int view)
    {
        for (int i = 0; i < (int) buttons.size(); ++i)
            buttons[(size_t) i]->setToggleState (i == view, juce::dontSendNotification);
    }
    void resized() override
    {
        auto area = getLocalBounds().reduced (0, 3);
        for (auto& button : buttons)
            button->setBounds (area.removeFromLeft (80).withTrimmedRight (2));
    }

private:
    std::vector<std::unique_ptr<juce::TextButton>> buttons;
};

} // namespace root
