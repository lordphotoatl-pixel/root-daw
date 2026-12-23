#pragma once

#include "Mixer.h"
#include "Rack.h"

namespace root
{

/** The bottom of the window: the mixer and the modules, one at a time, behind tabs. */
class Dock : public juce::Component
{
public:
    explicit Dock (Context context);

    void show (int page);
    int getPage() const                { return current; }
    int getNumPages() const            { return (int) pages.size(); }
    std::function<void()> onTabChosen;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class Tab;
    struct Page { std::unique_ptr<Tab> tab; juce::Component* panel; };
    void add (const juce::String& name, const juce::String& tooltip, juce::Colour, juce::Component&);

    Mixer mixer;
    Rack kiln;
    std::vector<Page> pages;
    int current = 0;

public:
    ~Dock() override;
};

} // namespace root
