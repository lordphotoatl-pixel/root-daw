#pragma once
// The app's own pages and the line to them. It listens on this computer only, and answers nobody without the key.
#include <juce_events/juce_events.h>

namespace soul
{

class LocalServer : private juce::Thread
{
public:
    /** One open page. */
    class Line : public std::enable_shared_from_this<Line>
    {
    public:
        virtual ~Line() = default;
        virtual void send (const juce::String& text) = 0;
        /** Sound is dropped rather than queued when the page can't keep up. */
        virtual void sendBytes (const void* data, size_t size) = 0;
        juce::String role;
    };
    struct Request { juce::String method, path; juce::StringPairArray query; juce::File body; };
    struct Answer { int status = 200; juce::String type = "application/json"; juce::MemoryBlock data; juce::File file; };
    /** All of these are called on threads of the server's own. */
    struct Calls
    {
        std::function<Answer (const Request&)> request;
        std::function<void (std::shared_ptr<Line>)> opened, closed;
        std::function<void (std::shared_ptr<Line>, const juce::String&)> text;
        std::function<void (std::shared_ptr<Line>, const char*, size_t)> bytes;
    };

    explicit LocalServer (Calls);
    ~LocalServer() override;

    bool start (int preferredPort);
    int getPort() const                  { return port; }
    juce::String getAddress() const      { return "http://127.0.0.1:" + juce::String (port) + "/" + key + "/index.html"; }

private:
    struct Connection;
    void run() override;

    Calls calls;
    juce::String key;
    int port = 0;
    juce::StreamingSocket listener;
    juce::CriticalSection lock;
    std::vector<std::shared_ptr<Connection>> connections;
};

/** For the handshake that opens a WebSocket. */
juce::String webSocketAnswer (const juce::String& theirKey);

} // namespace soul
