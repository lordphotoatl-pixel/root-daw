#pragma once

#include <juce_events/juce_events.h>

namespace root
{

/** Lets another program on this computer see what's open in Root and press its buttons, as Soul does with its small panels.

    It listens on this computer only, on a port the system picks. That port and a secret are in a file that only this person's own
    programs can read, and nothing is said to a program that doesn't give the secret first. Both sides send one JSON object on each line.
    Everything here happens on a thread of its own or on the message thread, and nothing on the audio thread. */
class Remote : private juce::Thread
{
public:
    static constexpr int kVersion = 1, kMostClients = 8;
    static constexpr size_t kLongestLine = 65536, kLongestHello = 1024;

    /** Runs the callbacks on the message thread. onLine gets what a client says, and an answer to give to just that one. */
    using Answer = std::function<void (const juce::var&)>;
    Remote (const juce::File& file, std::function<void (const juce::var&, const Answer&)> onLine);
    ~Remote() override;

    /** False if it couldn't listen, or couldn't write the file. */
    bool start();
    static juce::File getUsualFile();

    bool hasClients() const    { return numClients > 0; }
    /** Goes to everyone. One that's slow only gets the newest, and one that has just come gets the last. */
    void sendState (const juce::var&);
    /** The same, without waiting for whoever isn't keeping up. */
    void sendLevels (const juce::var&);

private:
    struct Client
    {
        std::unique_ptr<juce::StreamingSocket> socket;
        std::string received, state, levels;        // state and levels are still to be sent
        std::vector<std::string> answers;
        juce::uint32 since = 0;
        bool known = false, gone = false;
        int id = 0;
    };

    void run() override;
    void accept();
    void read (Client&);
    void write (Client&);
    void heard (Client&, const std::string& line);
    bool writeFile();
    void answer (int id, const juce::var&);

    const juce::File file;
    const std::function<void (const juce::var&, const Answer&)> onLine;
    juce::String token;
    juce::StreamingSocket listener;
    juce::CriticalSection lock;                      // for what's below, and never held while sending
    std::vector<std::unique_ptr<Client>> clients;    // only the thread adds and removes them
    std::string lastState;
    std::atomic<int> numClients { 0 };
    int lastId = 0;
    bool listening = false;
    juce::WeakReference<Remote> self;                // made on the message thread, for the other one to pass on

    JUCE_DECLARE_WEAK_REFERENCEABLE (Remote)
};

} // namespace root
