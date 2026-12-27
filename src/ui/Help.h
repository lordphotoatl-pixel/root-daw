#pragma once

#include "Pages.h"

namespace root
{

/** The books of all four programs, to read without leaving Root: a list of chapters, a search, and the pages. */
class HelpPage : public Page, private juce::ListBoxModel
{
public:
    HelpPage();
    ~HelpPage() override;
    std::function<void()> onClose, onGuide, onShortcuts;
    /** Opens a program's part, at a chapter if its name is known. */
    void open (App, const juce::String& chapter = {});
    void paint (juce::Graphics&) override;
    void resized() override;
    juce::TextEditor* getSearch() override    { return &search; }

private:
    struct Chapter { App app; juce::String title, lead, words; juce::var body; };
    class Paper;
    static const std::vector<Chapter>& getBook();
    void filter();
    void turnTo (int chapter);

    int getNumRows() override    { return (int) shown.size(); }
    juce::String getNameForRow (int row) override;
    void paintListBoxItem (int row, juce::Graphics&, int width, int height, bool selected) override;
    void selectedRowsChanged (int row) override;

    std::vector<int> shown;
    int current = -1;
    Switch programs;
    juce::TextEditor search;
    juce::ListBox chapters { {}, this };
    juce::Viewport view;
    std::unique_ptr<Paper> paper;
    juce::TextButton close { "Close" }, guide { "Show me around" }, shortcuts { "Shortcuts" };
};

} // namespace root
