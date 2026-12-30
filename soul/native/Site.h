#pragma once
// Signing in with Google or Discord, through shenaiganz.com. The login it gives lives here and in one private file: it never goes to the page, to a Soul server or to another player.
// What a Soul server gets is a pass: a note the website signed, good for five minutes on that one server.
#include <juce_core/juce_core.h>
#include <functional>

namespace soul
{

class Site
{
public:
    explicit Site (const juce::File& keptIn);
    ~Site();

    /** Answers one question of the page, on another thread. `done` gets the answer, or in words why not. */
    void ask (const juce::var& question, std::function<void (const juce::var& value, const juce::String& wrong)> done);

private:
    struct Reply { int status = 0; juce::var body; };
    Reply post (const juce::String& where, const juce::var& body, const juce::String& token = {}) const;
    juce::var answer (const juce::var& question, juce::String& wrong);
    juce::var signIn (const juce::String& way, juce::String& wrong);
    juce::String getToken() const;
    juce::var state() const;
    void keep (const juce::String& token, const juce::String& way);
    bool isOpen();

    const juce::File file;
    juce::CriticalSection lock;
    juce::String token, way;
    std::atomic<int> turn { 0 };              // a newer sign-in, or going back, ends the one that waits
    std::atomic<bool> closing { false };
    juce::ThreadPool calls { 2 }, waiting { 1 };
};

} // namespace soul
