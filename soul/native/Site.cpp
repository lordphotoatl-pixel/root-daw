#include "Site.h"
#include "Companion.h"
#include <juce_cryptography/juce_cryptography.h>
#include <random>

namespace soul
{

static juce::var object (std::initializer_list<std::pair<const char*, juce::var>> values)
{
    auto* o = new juce::DynamicObject();
    for (const auto& [name, value] : values)
        o->setProperty (name, value);
    return o;
}

/** The website. Tests may put a stand-in on this same computer in its place, and nothing else. */
static juce::String site()
{
    const auto other = juce::SystemStats::getEnvironmentVariable ("SOUL_SITE", {});
    return other.startsWith ("http://127.0.0.1:") && other.fromLastOccurrenceOf (":", false, false).containsOnly ("0123456789") ? other : juce::String ("https://shenaiganz.com");
}

static juce::String base64url (const void* data, size_t size)
{
    return juce::Base64::toBase64 (data, size).replaceCharacters ("+/", "-_").removeCharacters ("=");
}

static juce::String makeProof()
{
    std::random_device chance;
    std::array<juce::uint32, 10> bits;
    for (auto& b : bits)
        b = (juce::uint32) chance();
    return base64url (bits.data(), sizeof (bits));
}

//==============================================================================
Site::Site (const juce::File& keptIn) : file (keptIn)
{
    const auto kept = juce::JSON::parse (readPrivately (file));
    token = kept["token"].toString();
    way = kept["way"].toString();
}

Site::~Site()
{
    closing = true;
    ++turn;
    waiting.removeAllJobs (true, 3000);
    calls.removeAllJobs (true, 12000);
}

juce::String Site::getToken() const    { const juce::ScopedLock l (lock); return token; }
juce::var Site::state() const          { const juce::ScopedLock l (lock); return object ({ { "in", token.isNotEmpty() }, { "way", way } }); }

void Site::keep (const juce::String& newToken, const juce::String& newWay)
{
    { const juce::ScopedLock l (lock); token = newToken; way = newWay; }
    if (newToken.isEmpty())
        file.deleteFile();
    else
        writePrivately (file, juce::JSON::toString (object ({ { "token", newToken }, { "way", newWay } }), true));
}

Site::Reply Site::post (const juce::String& where, const juce::var& body, const juce::String& bearer) const
{
    Reply r;
    const auto url = juce::URL (site() + where).withPOSTData (juce::JSON::toString (body, true));
    juce::String headers = "Content-Type: application/json";
    if (bearer.isNotEmpty())
        headers << "\r\nAuthorization: Bearer " << bearer;
    // No following to another address: what's sent here is for this website only.
    if (auto in = url.createInputStream (juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inAddress).withExtraHeaders (headers)
                                             .withConnectionTimeoutMs (10000).withNumRedirectsToFollow (0).withStatusCode (&r.status)))
    {
        juce::MemoryOutputStream all;
        all.writeFromInputStream (*in, 1 << 20);
        r.body = juce::JSON::parse (all.toString());
    }
    return r;
}

/** The website's part of this may not be there yet. Until it is, nobody sees the buttons. */
bool Site::isOpen()
{
    int status = 0;
    if (auto in = juce::URL (site() + "/api/soul/key").createInputStream (juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inAddress).withConnectionTimeoutMs (8000).withNumRedirectsToFollow (0).withStatusCode (&status)))
        if (status == 200)
            if (const auto said = juce::JSON::parse (in->readEntireStreamAsString()); const auto* keys = said["keys"].getArray())
                return ! keys->isEmpty();
    return false;
}

//==============================================================================
void Site::ask (const juce::var& question, std::function<void (const juce::var&, const juce::String&)> done)
{
    const bool slow = question["do"].toString() == "in";
    if (slow || question["do"].toString() == "back")
        ++turn;     // whichever sign-in was waiting stops now
    (slow ? waiting : calls).addJob ([this, question, done]
    {
        juce::String wrong;
        const auto value = answer (question, wrong);
        if (! closing)
            done (value, wrong);
    });
}

juce::var Site::answer (const juce::var& q, juce::String& wrong)
{
    const auto what = q["do"].toString();
    if (what == "look")
    {
        auto now = state();
        now.getDynamicObject()->setProperty ("open", isOpen());
        return now;
    }
    if (what == "back")
        return state();
    if (what == "in")
        return signIn (q["way"].toString(), wrong);
    const auto bearer = getToken();
    if (what == "out")
    {
        keep ({}, {});
        if (bearer.isNotEmpty())
            post ("/api/link", object ({ { "token", bearer }, { "out", true } }));
        return state();
    }

    // Only what the friends page needs, and passes. The address a pass is for is made into its number here.
    static const juce::StringArray may { "pass", "list", "ask", "answer", "drop", "block", "unblock", "here", "knock", "letin", "settings" };
    juce::var body = q["with"].isObject() ? q["with"].clone() : object ({});
    if (! may.contains (what))
        return wrong = "This Soul app is too old for that.", juce::var();
    if (bearer.isEmpty())
        return wrong = "token", juce::var();
    body.getDynamicObject()->setProperty ("do", what);
    if (what == "pass")
    {
        const auto address = "soul:" + q["for"].toString();
        body = object ({ { "do", "pass" }, { "server", juce::SHA256 (address.toRawUTF8(), address.getNumBytesAsUTF8()).toHexString() } });
    }
    const auto r = post ("/api/soul", body, bearer);
    if (r.status == 200)
        return r.body;
    if (r.status == 401)
        keep ({}, {});
    wrong = r.status == 0 ? juce::String ("offline") : r.body["error"].toString();
    if (wrong.isEmpty())
        wrong = "offline";
    return {};
}

/** Opens the website in the browser and waits for the browser to come back to a door that only this computer has. */
juce::var Site::signIn (const juce::String& chosen, juce::String& wrong)
{
    const int mine = turn;
    if (chosen != "google" && chosen != "discord")
        return wrong = "That didn't make sense.", juce::var();
    juce::StreamingSocket door;
    if (! door.createListener (0, "127.0.0.1"))
        return wrong = "Soul couldn't open a way back from the browser.", juce::var();
    const auto proof = makeProof();
    const auto hash = base64url (juce::SHA256 (proof.toRawUTF8(), proof.getNumBytesAsUTF8()).getRawData().getData(), 32);
    const auto page = site() + "/api/auth/" + chosen + "?to=app&for=soul&port=" + juce::String (door.getBoundPort()) + "&hash=" + hash;
    if (const auto to = juce::SystemStats::getEnvironmentVariable ("SOUL_BROWSER_TO", {}); to.isNotEmpty())
        juce::File (to).replaceWithText (page);
    else if (! juce::URL (page).launchInDefaultBrowser())
        return wrong = "Soul couldn't open your browser.", juce::var();

    const auto until = juce::Time::getMillisecondCounterHiRes() + 15 * 60 * 1000.0;
    for (int tries = 0; tries < 20 && juce::Time::getMillisecondCounterHiRes() < until;)
    {
        if (mine != turn || closing)
            return wrong = "cancelled", juce::var();
        if (door.waitUntilReady (true, 200) != 1)
            continue;
        std::unique_ptr<juce::StreamingSocket> caller (door.waitForNextConnection());
        if (caller == nullptr)
            continue;
        juce::String said;
        for (const auto end = juce::Time::getMillisecondCounterHiRes() + 2000; ! said.contains ("\r\n\r\n") && said.length() < 16000 && juce::Time::getMillisecondCounterHiRes() < end;)
        {
            char part[2048];
            if (caller->waitUntilReady (true, 100) != 1)
                continue;
            const int n = caller->read (part, sizeof (part), false);
            if (n <= 0)
                break;
            said += juce::String::fromUTF8 (part, n);
        }
        const auto line = said.upToFirstOccurrenceOf ("\r\n", false, false);
        const auto code = line.startsWith ("GET /?") ? line.fromFirstOccurrenceOf ("code=", false, false).initialSectionContainingOnly ("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_") : juce::String();
        const auto reply = [&] (const char* status, const char* title, const char* text)
        {
            const juce::String body = juce::String ("<!doctype html><meta charset=utf-8><title>Soul</title><style>body{margin:0;height:100vh;display:grid;place-content:center;text-align:center;background:#15161a;color:#eceae6;font:17px/1.5 system-ui,sans-serif}h1{font-size:26px;margin:0 0 6px}p{margin:0;opacity:.75}</style><h1>")
                                      + title + "</h1><p>" + text + "</p>";
            const juce::String all = juce::String ("HTTP/1.1 ") + status + "\r\nContent-Type: text/html; charset=utf-8\r\nContent-Length: " + juce::String (body.getNumBytesAsUTF8())
                                     + "\r\nCache-Control: no-store\r\nReferrer-Policy: no-referrer\r\nContent-Security-Policy: default-src 'none'; style-src 'unsafe-inline'\r\nConnection: close\r\n\r\n" + body;
            caller->write (all.toRawUTF8(), (int) all.getNumBytesAsUTF8());
        };
        // Browsers also ask for a little picture, and anything on this computer can knock here.
        if (code.length() < 16 || code.length() > 200)
        {
            reply ("404 Not Found", "Nothing here", "Go back to Soul and try again.");
            continue;
        }
        ++tries;
        const auto r = post ("/api/link", object ({ { "code", code }, { "proof", proof }, { "kind", "soul" } }));
        if (r.status == 200 && r.body["token"].toString().length() >= 32)
        {
            if (mine != turn || closing)      // they went back in the meantime
            {
                post ("/api/link", object ({ { "token", r.body["token"] }, { "out", true } }));
                reply ("200 OK", "You went back", "Nobody was signed in.");
                return wrong = "cancelled", juce::var();
            }
            keep (r.body["token"].toString(), r.body["way"].toString());
            reply ("200 OK", "You're signed in", "You can close this and go back to Soul.");
            return state();
        }
        reply ("200 OK", "That didn't work", "Go back to Soul to see why.");
        // A code somebody made up doesn't end the wait for the real one.
        if (r.body["why"].toString() == "late")
            continue;
        const auto why = r.body["error"].toString();
        return wrong = why.isNotEmpty() ? why : juce::String ("The website didn't answer. Try again in a moment."), juce::var();
    }
    return wrong = "That took too long. Press the button again.", juce::var();
}

} // namespace soul
