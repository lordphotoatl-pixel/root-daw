#pragma once
// The line to Root on this computer, for the small panels in the studio. Root says what's open and how it stands; a person's own click says what to do.
#include <juce_core/juce_core.h>

namespace soul
{

class Programs : private juce::Thread
{
public:
    /** Called from this thread with a whole message for the page: open or not, a state, or levels. */
    explicit Programs (std::function<void (const juce::var&)> tell);
    ~Programs() override;

    void start()                    { startThread(); }
    /** Nobody's looking: the line is closed until somebody is. */
    void want (bool);
    /** One thing to do in Root, as agreed with it. Anything else is dropped. */
    void send (const juce::var&);
    /** Says everything again, for a page that has just opened. */
    void again()                    { fresh = true; notify(); }

    static juce::File getNote();

private:
    void run() override;
    bool talk (int port, const juce::String& token);
    void closed();

    const std::function<void (const juce::var&)> tell;
    std::atomic<bool> wanted { false }, fresh { true };
    std::atomic<int> process { 0 };
    juce::CriticalSection lock;
    juce::StringArray waiting;
    juce::var last;
    bool isOpen = false, isSaid = false;
};

} // namespace soul
