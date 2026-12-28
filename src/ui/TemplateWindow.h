#pragma once

#include "engine/Templates.h"
#include "View.h"

namespace root
{

/** What the person can do with a template. The window closes first. */
struct TemplateActions
{
    std::function<void (const TemplateInfo&, Project)> onStart;    // a new song from it, with the parts that were ticked
    std::function<void (const TemplateInfo&)> onEdit;
    /** Into the open song. Empty when there's none. */
    std::function<void (const TemplateInfo&, Project, std::vector<juce::String> parts, bool replace)> onAdd;
};

/** All the templates: listen to them, start a song from one, take parts of one into the open song, change them. */
void showTemplates (juce::Component& parent, Context&, const juce::File& folder, TemplateActions);

/** Asks for a name, and which tracks keep what's on them. */
void showSaveTemplate (juce::Component& parent, Context&, const juce::File& folder, std::function<void (const juce::Result&, const juce::String& name)> then);

/** Renders up to eight bars where most is going on, and plays them past the song. One at a time. */
class Preview : private juce::Thread, private juce::AsyncUpdater
{
public:
    explicit Preview (Engine& e) : Thread ("Root preview"), engine (e)    {}
    ~Preview() override;
    void start (Project);
    void stop();
    bool isPreparing() const    { return isThreadRunning(); }
    std::function<void()> onChange;
    std::function<void (const juce::String&)> onError;

private:
    void run() override;
    void handleAsyncUpdate() override;
    Engine& engine;
    std::shared_ptr<const Project> project;
    AudioDataPtr made;
    juce::String error;
};

} // namespace root
