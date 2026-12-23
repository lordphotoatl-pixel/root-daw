#pragma once

#include "Echo.h"
#include "Mixer.h"
#include "Notes.h"
#include "Rack.h"
#include "Stomp.h"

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
    /** Editing keys, for the panel that was last clicked. False if it has no use for this one. */
    bool handleKey (const juce::KeyPress& key);

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    class Tab;
    struct Page { std::unique_ptr<Tab> tab; juce::Component *panel, *extras; };
    void add (const juce::String& name, const juce::String& tooltip, juce::Colour, juce::Component&, juce::Component* extras = nullptr);

    Mixer mixer;
    NoteEditor notes;
    Rack kiln;
    Echo echo;
    Stomp stomp;
    std::vector<Page> pages;
    int current = 0;

public:
    ~Dock() override;
};

} // namespace root
