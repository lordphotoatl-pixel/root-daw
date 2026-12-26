#include "LocalServer.h"
#include <array>
#include <condition_variable>
#include <deque>
#include <mutex>
#include <random>
#include <thread>
#if JUCE_WINDOWS
 #define WIN32_LEAN_AND_MEAN
 #define NOMINMAX
 #include <winsock2.h>
#else
 #include <cerrno>
#endif

namespace soul
{

static std::array<juce::uint8, 20> sha1 (const juce::String& text)
{
    juce::MemoryBlock block (text.toRawUTF8(), text.getNumBytesAsUTF8());
    const auto bits = (juce::uint64) block.getSize() * 8;
    const juce::uint8 one = 0x80, zero = 0;
    block.append (&one, 1);
    while (block.getSize() % 64 != 56)
        block.append (&zero, 1);
    for (int i = 7; i >= 0; --i)
    {
        const auto b = (juce::uint8) (bits >> (i * 8));
        block.append (&b, 1);
    }
    juce::uint32 h[5] = { 0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0 };
    const auto turn = [] (juce::uint32 v, int n) { return (v << n) | (v >> (32 - n)); };
    for (size_t at = 0; at < block.getSize(); at += 64)
    {
        juce::uint32 w[80];
        for (int i = 0; i < 16; ++i)
            w[i] = juce::ByteOrder::bigEndianInt (static_cast<const char*> (block.getData()) + at + i * 4);
        for (int i = 16; i < 80; ++i)
            w[i] = turn (w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        auto [a, b, c, d, e] = std::to_array (h);
        for (int i = 0; i < 80; ++i)
        {
            const auto [f, k] = i < 20 ? std::pair { (b & c) | (~b & d), 0x5a827999u } : i < 40 ? std::pair { b ^ c ^ d, 0x6ed9eba1u }
                              : i < 60 ? std::pair { (b & c) | (b & d) | (c & d), 0x8f1bbcdcu } : std::pair { b ^ c ^ d, 0xca62c1d6u };
            const auto next = turn (a, 5) + f + e + k + w[i];
            e = d; d = c; c = turn (b, 30); b = a; a = next;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    std::array<juce::uint8, 20> result;
    for (size_t i = 0; i < 20; ++i)
        result[i] = (juce::uint8) (h[i / 4] >> (24 - 8 * (i % 4)));
    return result;
}

juce::String webSocketAnswer (const juce::String& theirKey)
{
    const auto hash = sha1 (theirKey.trim() + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11");
    return juce::Base64::toBase64 (hash.data(), hash.size());
}

static bool same (const juce::String& a, const juce::String& b)    // takes as long whichever letter differs
{
    int off = a.length() ^ b.length();
    for (int i = 0; i < juce::jmin (a.length(), b.length()); ++i)
        off |= (int) (a[i] ^ b[i]);
    return off == 0;
}

//==============================================================================
struct LocalServer::Connection final : public Line, private juce::Thread
{
    Connection (LocalServer& s, std::unique_ptr<juce::StreamingSocket> c) : juce::Thread ("Soul line"), server (s), socket (std::move (c)) {}
    ~Connection() override    { stop(); }

    void begin()              { startThread(); }
    void stop()
    {
        signalThreadShouldExit();
        { const std::lock_guard l (mutex); ended = true; }
        wake.notify_all();
        socket->close();
        if (juce::Thread::getCurrentThread() != this)
            stopThread (4000);
        if (writer.joinable() && writer.get_id() != std::this_thread::get_id())
            writer.join();
    }
    bool isDone() const       { return done; }

    void send (const juce::String& text) override                 { queue (1, text.toRawUTF8(), text.getNumBytesAsUTF8()); }
    void sendBytes (const void* data, size_t size) override        { if (waiting < 400000) queue (2, data, size); }

private:
    void queue (int kind, const void* data, size_t size)
    {
        juce::MemoryBlock frame;
        juce::MemoryOutputStream out (frame, false);
        out.writeByte ((char) (0x80 | kind));
        if (size < 126)
            out.writeByte ((char) size);
        else if (size < 65536)
        {
            out.writeByte (126);
            out.writeShortBigEndian ((short) size);
        }
        else
        {
            out.writeByte (127);
            out.writeInt64BigEndian ((juce::int64) size);
        }
        out.write (data, size);
        out.flush();
        {
            const std::lock_guard l (mutex);
            if (ended || waiting > 64000000)
                return;
            waiting += frame.getSize();
            frames.push_back (std::move (frame));
        }
        wake.notify_one();
    }
    void writeFrames()
    {
        for (;;)
        {
            juce::MemoryBlock frame;
            {
                std::unique_lock l (mutex);
                wake.wait (l, [this] { return ended || ! frames.empty(); });
                if (ended)
                    return;
                frame = std::move (frames.front());
                frames.pop_front();
                waiting -= frame.getSize();
            }
            if (! writeAll (frame.getData(), frame.getSize()))
                return socket->close();
        }
    }
    /** Reading leaves the socket in a state where it takes only as much as fits just now, so this waits for the page to catch up. */
    bool writeAll (const void* data, size_t size)
    {
        int patience = 30000;
        for (size_t at = 0; at < size;)
        {
            const int n = socket->write (static_cast<const char*> (data) + at, (int) juce::jmin (size - at, (size_t) 65536));
            if (n > 0)
            {
                at += (size_t) n;
                patience = 30000;
                continue;
            }
            if (n == 0 || ! isFull() || (patience -= 2) < 0 || threadShouldExit() || ended)
                return false;
            juce::Thread::sleep (2);
        }
        return true;
    }
    static bool isFull()
    {
       #if JUCE_WINDOWS
        return WSAGetLastError() == WSAEWOULDBLOCK;
       #else
        return errno == EAGAIN || errno == EWOULDBLOCK;
       #endif
    }
    /** Reads exactly this much, or gives up. */
    bool readAll (void* data, size_t size, int patience = -1)
    {
        for (size_t at = 0; at < size;)
        {
            if (threadShouldExit())
                return false;
            const int ready = socket->waitUntilReady (true, 200);
            if (ready < 0 || (ready == 0 && patience >= 0 && (patience -= 200) < 0))
                return false;
            if (ready == 0)
                continue;
            const int n = socket->read (static_cast<char*> (data) + at, (int) juce::jmin (size - at, (size_t) 1 << 20), false);
            if (n <= 0)
                return false;
            at += (size_t) n;
        }
        return true;
    }

    void run() override
    {
        serve();
        socket->close();
        done = true;
    }
    void reply (const Answer& answer)
    {
        const auto size = answer.file != juce::File() ? answer.file.getSize() : (juce::int64) answer.data.getSize();
        const juce::String head = "HTTP/1.1 " + juce::String (answer.status) + " Soul\r\nContent-Type: " + answer.type + "\r\nContent-Length: " + juce::String (size)
            + "\r\nConnection: close\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\nCross-Origin-Resource-Policy: same-origin\r\nX-Frame-Options: DENY\r\n"
              "Content-Security-Policy: default-src 'self'; script-src 'self' blob: 'wasm-unsafe-eval'; style-src 'self' 'unsafe-inline'; img-src 'self' data: blob:; media-src 'self' blob:; connect-src 'self' http: https: ws: wss:; frame-ancestors 'none'\r\n\r\n";
        if (! writeAll (head.toRawUTF8(), head.getNumBytesAsUTF8()))
            return;
        if (answer.file == juce::File())
        {
            writeAll (answer.data.getData(), answer.data.getSize());
            return;
        }
        juce::FileInputStream in (answer.file);
        juce::HeapBlock<char> part (1 << 18);
        for (int n; in.openedOk() && (n = in.read (part, 1 << 18)) > 0;)
            if (! writeAll (part, (size_t) n))
                return;
    }
    void refuse (int status)    { reply ({ status, "text/plain", {}, {} }); }

    void serve()
    {
        juce::MemoryOutputStream head;
        for (char c; ! head.toString().endsWith ("\r\n\r\n");)
        {
            // One letter at a time is slow but simple, and a header is short.
            char line[4096];
            int n = 0;
            for (c = 0; n < 4095 && c != '\n';)
            {
                if (! readAll (&c, 1, 8000))
                    return;
                line[n++] = c;
            }
            head.write (line, (size_t) n);
            if (head.getDataSize() > 16384)
                return refuse (431);
        }
        const auto lines = juce::StringArray::fromLines (head.toString());
        const auto first = juce::StringArray::fromTokens (lines[0], " ", {});
        const auto header = [&] (const juce::String& name)
        {
            for (int i = 1; i < lines.size(); ++i)
                if (lines[i].startsWithIgnoreCase (name + ":"))
                    return lines[i].fromFirstOccurrenceOf (":", false, false).trim();
            return juce::String();
        };
        // Only pages that came from here, asked for by this computer's own name: no other site can point a browser at this.
        const auto host = "127.0.0.1:" + juce::String (server.port), origin = "http://" + host;
        if (first.size() != 3 || header ("Host") != host)
            return refuse (403);
        const auto target = first[1];
        const auto parts = juce::StringArray::fromTokens (target.upToFirstOccurrenceOf ("?", false, false).substring (1), "/", {});
        if (! same (parts[0], server.key))
            return refuse (404);
        const bool fromHere = header ("Origin") == origin;

        if (header ("Upgrade").equalsIgnoreCase ("websocket"))
        {
            const auto theirs = header ("Sec-WebSocket-Key");
            if (! fromHere || theirs.isEmpty() || parts[1] != "bridge")
                return refuse (403);
            const juce::String yes = "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + webSocketAnswer (theirs) + "\r\n\r\n";
            if (writeAll (yes.toRawUTF8(), yes.getNumBytesAsUTF8()))
                talk();
            return;
        }

        Request request;
        request.method = first[0];
        request.path = target.upToFirstOccurrenceOf ("?", false, false).substring (server.key.length() + 2);
        for (const auto& pair : juce::StringArray::fromTokens (target.fromFirstOccurrenceOf ("?", false, false), "&", {}))
            request.query.set (juce::URL::removeEscapeChars (pair.upToFirstOccurrenceOf ("=", false, false)), juce::URL::removeEscapeChars (pair.fromFirstOccurrenceOf ("=", false, false)));
        std::unique_ptr<juce::TemporaryFile> body;
        if (request.method == "POST")
        {
            const auto size = header ("Content-Length").getLargeIntValue();
            if (! fromHere || size <= 0 || size > (juce::int64) 4 << 30)
            {
                // Closing on something unread makes Windows throw the answer away too, so a little of it is read first.
                char unwanted[4096];
                for (auto left = juce::jlimit ((juce::int64) 0, (juce::int64) 1 << 16, size); left > 0;)
                {
                    const auto n = (size_t) juce::jmin (left, (juce::int64) sizeof (unwanted));
                    if (! readAll (unwanted, n, 1000))
                        break;
                    left -= (juce::int64) n;
                }
                return refuse (403);
            }
            body = std::make_unique<juce::TemporaryFile> ("soul");
            juce::FileOutputStream out (body->getFile());
            juce::HeapBlock<char> part (1 << 18);
            for (juce::int64 left = size; left > 0;)
            {
                const auto n = (size_t) juce::jmin (left, (juce::int64) 1 << 18);
                if (! out.openedOk() || ! readAll (part, n, 30000) || ! out.write (part, n))
                    return refuse (500);
                left -= (juce::int64) n;
            }
            out.flush();
            request.body = body->getFile();
        }
        else if (request.method != "GET")
            return refuse (405);
        reply (server.calls.request (request));
    }

    /** The WebSocket itself. */
    void talk()
    {
        writer = std::thread ([this] { writeFrames(); });
        const auto self = shared_from_this();
        server.calls.opened (self);
        juce::MemoryBlock message;
        int kind = 0;
        for (;;)
        {
            juce::uint8 head[2];
            if (! readAll (head, 2))
                break;
            const int code = head[0] & 15;
            juce::uint64 size = head[1] & 127;
            if ((head[1] & 128) == 0 || (head[0] & 0x70) != 0)      // pages always scramble what they send
                break;
            juce::uint8 more[8];
            if (size == 126) { if (! readAll (more, 2, 5000)) break; size = juce::ByteOrder::bigEndianShort (more); }
            else if (size == 127) { if (! readAll (more, 8, 5000)) break; size = juce::ByteOrder::bigEndianInt64 (more); }
            juce::uint8 mask[4];
            if (size > 8 << 20 || message.getSize() + size > 8 << 20 || ! readAll (mask, 4, 5000))
                break;
            juce::MemoryBlock part ((size_t) size);
            if (size > 0 && ! readAll (part.getData(), (size_t) size, 10000))
                break;
            auto* bytes = static_cast<juce::uint8*> (part.getData());
            for (size_t i = 0; i < size; ++i)
                bytes[i] ^= mask[i & 3];
            if (code == 8)
                break;
            if (code == 9)
                queue (10, bytes, (size_t) size);
            if (code > 2)
                continue;
            if (code != 0)
            {
                kind = code;
                message.reset();
            }
            message.append (bytes, (size_t) size);
            if ((head[0] & 128) == 0)
                continue;
            if (kind == 1)
                server.calls.text (self, message.toString());
            else if (kind == 2)
                server.calls.bytes (self, static_cast<const char*> (message.getData()), message.getSize());
            message.reset();
        }
        server.calls.closed (self);
        { const std::lock_guard l (mutex); ended = true; }
        wake.notify_all();
    }

    LocalServer& server;
    std::unique_ptr<juce::StreamingSocket> socket;
    std::thread writer;
    std::mutex mutex;
    std::condition_variable wake;
    std::deque<juce::MemoryBlock> frames;
    std::atomic<size_t> waiting { 0 };
    std::atomic<bool> ended { false };
    std::atomic<bool> done { false };
};

//==============================================================================
LocalServer::LocalServer (Calls c) : juce::Thread ("Soul door"), calls (std::move (c))
{
    // From the system's own source of chance. JUCE's Uuid grows from a clock, which could be guessed.
    std::random_device chance;
    for (int i = 0; i < 6; ++i)
        key << juce::String::toHexString ((juce::int64) chance()).paddedLeft ('0', 8);
}

LocalServer::~LocalServer()
{
    signalThreadShouldExit();
    listener.close();
    stopThread (4000);
    decltype (connections) last;
    { const juce::ScopedLock l (lock); last.swap (connections); }
    for (auto& c : last)
        c->stop();
}

bool LocalServer::start (int preferred)
{
    // The same address each time, so that Windows remembers what the page may use.
    for (int p = preferred; p < preferred + 10 && port == 0; ++p)
        if (listener.createListener (p, "127.0.0.1"))
            port = p;
    if (port == 0 && listener.createListener (0, "127.0.0.1"))
        port = listener.getBoundPort();
    return port > 0 && startThread();
}

void LocalServer::run()
{
    while (! threadShouldExit())
    {
        const int ready = listener.waitUntilReady (true, 250);
        if (ready < 0)
            return;
        if (ready > 0)
            if (std::unique_ptr<juce::StreamingSocket> socket { listener.waitForNextConnection() })
            {
                const juce::ScopedLock l (lock);
                if (connections.size() < 64)
                {
                    connections.push_back (std::make_shared<Connection> (*this, std::move (socket)));
                    connections.back()->begin();
                }
            }
        const juce::ScopedLock l (lock);
        std::erase_if (connections, [] (const auto& c) { return c->isDone(); });
    }
}

} // namespace soul
