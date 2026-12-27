#include "Testing.h"
#include "Hand.h"
#include "devices/Plugins.h"
#include "devices/Mastering.h"
#include "engine/MixCheck.h"
#include "engine/Presets.h"
#include "ui/Controls.h"
#include "ui/Dialogs.h"
#include "ui/RootWindow.h"
#include <typeinfo>
#if ! JUCE_WINDOWS
 #include <cxxabi.h>
#endif

/*  Root itself, with every window it has, used by a real mouse and keyboard. "RootTests ui" runs all of it. Each part can
    run by itself: "RootTests ui kiln". ROOT_UI_REPORT names a file for everything that was pressed and what came of it. */

namespace { void takePicture (const juce::String& name); }

namespace root
{

/** What the tests may know about the main view that nothing else needs to. */
struct UiProbe
{
    static Session& session (MainView& v)            { return v.session; }
    static Engine& engine (MainView& v)              { return v.engine; }
    static ViewState& state (MainView& v)            { return v.view; }
    static Context& context (MainView& v)            { return v.context; }
    static Fleet& fleet (MainView& v)                { return v.fleet; }
    static SongPage& song (MainView& v)              { return v.song; }
    static Launcher& launcher (MainView& v)          { return v.launcher; }
    static Page& page (MainView& v, App app)         { return *v.pages[(size_t) app]; }
    static ProgramWindow* apart (MainView& v, App a) { return v.apart[(size_t) a].get(); }
    static void show (MainView& v, App a)            { v.showApp (a); }
    static void takeOut (MainView& v, App a)         { v.takeOut (a); }
    static void takeAllOut (MainView& v)             { v.takeAllOut(); }
    static void putAllBack (MainView& v)             { v.putAllBack(); }
    static void settings (MainView& v, int page)     { v.showSettings (page); }
    static void exportDialog (MainView& v)           { v.chooseExport(); }
    static void projectMenu (MainView& v)            { v.showProjectMenu(); }
    static void saveAsTemplate (MainView& v)         { v.saveAsTemplate(); }
    static HelpPage& help (MainView& v)              { return v.help; }
    static bool exporting (MainView& v)              { return v.exportPanel != nullptr; }
    static void showSide (MainView& v)               { if (! v.sideShown) { v.sideShown = true; v.resized(); } }
    static juce::String message (MainView& v)        { return v.message.isVisible() ? v.message.getText() : juce::String(); }
    static void hideMessage (MainView& v)            { v.message.setVisible (false); }
    static void close (MainView& v)                  { v.showStage (false); }
    static void typed (MainView& v)                  { v.typist.releaseAll(); v.octaves.clear(); v.shownInstrument = 0; v.endNudge(); for (auto* view : views (v)) view->controls.clear(); }
    static std::vector<GlassView*> views (MainView& v)
    {
        std::vector<GlassView*> all { &v };
        for (auto& its : v.apart)
            if (its != nullptr)
                all.push_back (its->program);
        return all;
    }
    static void clicked (MainView& v, juce::Component* c)    { v.clicked = c; }
};

namespace
{

//==============================================================================
/** An interface with eight inputs and outputs that isn't there. The inputs carry a voice that goes up and down a scale. */
class PretendDevice : public juce::AudioIODevice, private juce::Thread
{
public:
    explicit PretendDevice (const juce::String& deviceName) : AudioIODevice (deviceName, "Pretend"), Thread ("Pretend audio") {}
    ~PretendDevice() override    { close(); }

    static juce::StringArray names (const juce::String& what)
    {
        juce::StringArray all;
        for (int i = 1; i <= 8; ++i)
            all.add (what + " " + juce::String (i));
        return all;
    }
    juce::StringArray getOutputChannelNames() override       { return names ("Output"); }
    juce::StringArray getInputChannelNames() override        { return names ("Input"); }
    juce::Array<double> getAvailableSampleRates() override   { return { 44100.0, 48000.0, 96000.0 }; }
    juce::Array<int> getAvailableBufferSizes() override      { return { 128, 256, 480, 512, 1024 }; }
    int getDefaultBufferSize() override                      { return 480; }
    juce::String open (const juce::BigInteger& ins, const juce::BigInteger& outs, double wantedRate, int wantedSize) override
    {
        close();
        inputs = ins;
        outputs = outs;
        inputs.setRange (8, 1024, false);
        outputs.setRange (8, 1024, false);
        rate = wantedRate > 0.0 ? wantedRate : 48000.0;
        size = wantedSize > 0 ? wantedSize : getDefaultBufferSize();
        opened = true;
        startThread (Priority::high);
        return {};
    }
    void close() override                                    { stopThread (2000); stop(); opened = false; }
    bool isOpen() override                                   { return opened; }
    void start (juce::AudioIODeviceCallback* next) override
    {
        if (next != nullptr)
            next->audioDeviceAboutToStart (this);
        const juce::ScopedLock guard (lock);
        callback = next;
    }
    void stop() override
    {
        juce::AudioIODeviceCallback* last = nullptr;
        {
            const juce::ScopedLock guard (lock);
            last = std::exchange (callback, nullptr);
        }
        if (last != nullptr)
            last->audioDeviceStopped();
    }
    bool isPlaying() override                                { return callback != nullptr; }
    juce::String getLastError() override                     { return {}; }
    int getCurrentBufferSizeSamples() override               { return size; }
    double getCurrentSampleRate() override                   { return rate; }
    int getCurrentBitDepth() override                        { return 24; }
    juce::BigInteger getActiveOutputChannels() const override { return outputs; }
    juce::BigInteger getActiveInputChannels() const override { return inputs; }
    int getOutputLatencyInSamples() override                 { return 64; }
    int getInputLatencyInSamples() override                  { return 64; }

    static inline std::atomic<float> loudest { 0.0f };       // of everything that came out
    static inline std::atomic<bool> bad { false };           // something that isn't a number came out

private:
    void run() override
    {
        double phase = 0.0, due = juce::Time::getMillisecondCounterHiRes();
        juce::int64 at = 0;
        while (! threadShouldExit())
        {
            juce::AudioBuffer<float> in (juce::jmax (1, inputs.countNumberOfSetBits()), size), out (juce::jmax (1, outputs.countNumberOfSetBits()), size);
            for (int n = 0; n < size; ++n)
            {
                static constexpr int kSteps[] = { 0, 2, 4, 5, 7, 5, 4, 2 };
                const double seconds = (double) at++ / rate;
                const double pitch = 57.0 + kSteps[(juce::int64) (seconds * 2.0) % 8] + 0.25 * std::sin (seconds * 34.0);
                phase = std::fmod (phase + 440.0 * std::exp2 ((pitch - 69.0) / 12.0) / rate, 1.0);
                float voice = 0.0f;
                for (int h = 1; h <= 6; ++h)
                    voice += 0.16f / (float) h * (float) std::sin (juce::MathConstants<double>::twoPi * phase * h);
                for (int ch = 0; ch < in.getNumChannels(); ++ch)
                    in.setSample (ch, n, voice);
            }
            out.clear();
            {
                const juce::ScopedLock guard (lock);
                if (callback != nullptr)
                    callback->audioDeviceIOCallbackWithContext (in.getArrayOfReadPointers(), inputs.countNumberOfSetBits(), out.getArrayOfWritePointers(), outputs.countNumberOfSetBits(), size, {});
            }
            const float peak = out.getMagnitude (0, size);
            if (! std::isfinite (peak) || peak > 1000.0f)
                bad = true;
            else if (peak > loudest)
                loudest = peak;
            due = juce::jmax (due + size * 1000.0 / rate, juce::Time::getMillisecondCounterHiRes() - 200.0);
            if (const double left = due - juce::Time::getMillisecondCounterHiRes(); left > 1.0)
                wait ((int) left);
        }
    }

    juce::CriticalSection lock;
    juce::AudioIODeviceCallback* callback = nullptr;
    juce::BigInteger inputs, outputs;
    double rate = 48000.0;
    int size = 480;
    bool opened = false;
};

class PretendType : public juce::AudioIODeviceType
{
public:
    PretendType() : AudioIODeviceType ("Pretend") {}
    void scanForDevices() override {}
    juce::StringArray getDeviceNames (bool) const override                   { return { "Pretend interface", "Another interface" }; }
    int getDefaultDeviceIndex (bool) const override                          { return 0; }
    int getIndexOfDevice (juce::AudioIODevice* device, bool) const override  { return device != nullptr ? getDeviceNames (false).indexOf (device->getName()) : -1; }
    bool hasSeparateInputsAndOutputs() const override                        { return false; }
    juce::AudioIODevice* createDevice (const juce::String& out, const juce::String& in) override    { return new PretendDevice (out.isNotEmpty() ? out : in); }
};

//==============================================================================
juce::String typeOf (const juce::Component& c)
{
    juce::String name (typeid (c).name());
   #if ! JUCE_WINDOWS
    int status = 0;
    if (char* readable = abi::__cxa_demangle (typeid (c).name(), nullptr, nullptr, &status); readable != nullptr)
    {
        name = readable;
        std::free (readable);
    }
   #endif
    return name.replace ("class ", "").replace ("struct ", "").replace ("(anonymous namespace)::", "").replace ("`anonymous namespace'::", "").replace ("root::", "").replace ("juce::", "");
}

juce::String textOf (const juce::Component& c)
{
    if (const auto* button = dynamic_cast<const juce::Button*> (&c))      return button->getButtonText();
    if (const auto* box = dynamic_cast<const juce::ComboBox*> (&c))       return box->getText();
    if (const auto* label = dynamic_cast<const juce::Label*> (&c))        return label->getText();
    if (const auto* editor = dynamic_cast<const juce::TextEditor*> (&c))  return editor->getText();
    if (const auto* slider = dynamic_cast<const juce::Slider*> (&c))      return juce::String (slider->getValue(), 4);
    if (const auto* bar = dynamic_cast<const juce::ScrollBar*> (&c))      return juce::String (bar->getCurrentRangeStart(), 2);
    return {};
}

/** Something to call it by in a report. */
juce::String nameOf (juce::Component& c)
{
    juce::String name = typeOf (c);
    auto say = c.getTitle();
    if (say.isEmpty())
        if (auto* tip = dynamic_cast<juce::TooltipClient*> (&c))
            say = tip->getTooltip();
    if (const auto text = textOf (c); text.isNotEmpty() && dynamic_cast<juce::Slider*> (&c) == nullptr)
        say = text + (say.isNotEmpty() ? " / " + say : juce::String());
    if (say.isNotEmpty())
        name << " \"" << say.substring (0, 60) << "\"";
    int depth = 0;
    for (auto* p = c.getParentComponent(); p != nullptr && depth < 2; p = p->getParentComponent())
        if (const auto type = typeOf (*p); type != "Component" && type != "Viewport")
        {
            name << " in " << type;
            ++depth;
        }
    return name;
}

void forEach (juce::Component& on, const std::function<void (juce::Component&)>& then)
{
    if (! on.isVisible())
        return;
    then (on);
    for (int i = 0; i < on.getNumChildComponents(); ++i)
        forEach (*on.getChildComponent (i), then);
}

template <typename Type>
Type* findIn (juce::Component& on, const std::function<bool (Type&)>& which = {})
{
    Type* found = nullptr;
    forEach (on, [&] (juce::Component& c)
    {
        if (auto* match = dynamic_cast<Type*> (&c); found == nullptr && match != nullptr && (! which || which (*match)))
            found = match;
    });
    return found;
}

std::vector<juce::Component*> desktopWindows()
{
    std::vector<juce::Component*> all;
    auto& desktop = juce::Desktop::getInstance();
    for (int i = 0; i < desktop.getNumComponents(); ++i)
        if (auto* c = desktop.getComponent (i); c->isVisible() && dynamic_cast<juce::TooltipWindow*> (c) == nullptr)
            all.push_back (c);
    return all;
}

//==============================================================================
/** Root, with a song open, in a folder of its own. */
struct Rig
{
    explicit Rig (const juce::File& where) : folder (where)
    {
        folder.createDirectory();
        Presets::setFolder (folder.getChildFile ("Presets"));
        settings.setValue ("projectsFolder", folder.getChildFile ("Projects").getFullPathName());
        settings.setValue ("guide", false);    // it has a check of its own
        PluginStore::get().open (folder.getChildFile ("Plugins.xml"));
        juce::LookAndFeel::setDefaultLookAndFeel (&theme);
        juce::MouseEvent::setDoubleClickTimeout (220);
        devices.addAudioDeviceType (std::make_unique<PretendType>());
        devices.initialise (Outside::kInterface, Outside::kInterface, nullptr, true);
        openWindow();
        if (const auto name = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_REPORT", {}); name.isNotEmpty())
        {
            juce::File file (name);
            report = std::make_unique<juce::FileOutputStream> (file);
        }
    }
    ~Rig()
    {
        window.reset();
        PluginStore::get().close();
        devices.closeAudioDevice();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
        Presets::setFolder ({});
    }

    void openWindow()
    {
       #if JUCE_MAC
        juce::Process::setDockIconVisible (true);    // a program without an icon in the Dock can't be in front, so it'd get no keys
       #endif
        window = std::make_unique<RootWindow> (devices, settings, [this] { ++quits; });
        juce::Process::makeForegroundProcess();
        window->toFront (true);
        Hand::wait (300);
    }

    MainView& view()             { return *window->view; }
    Session& session()           { return UiProbe::session (view()); }
    Engine& engine()             { return UiProbe::engine (view()); }
    ViewState& state()           { return UiProbe::state (view()); }
    const Project& project()     { return session().getProject(); }
    juce::String json()          { return session().isOpen() ? project().toJson (session().getProjectFile().getParentDirectory()) : juce::String(); }
    int trackId (const char* name)
    {
        for (const auto& t : project().tracks)
            if (t.name == name)
                return t.id;
        return 0;
    }

    void say (const juce::String& line)
    {
        if (report != nullptr)
        {
            report->writeText (line + "\n", false, false, nullptr);
            report->flush();
        }
    }
    void fail (const juce::String& what)
    {
        ++checks;
        if (! told.contains (what))
        {
            told.add (what);
            ++failures;
            if (const auto shots = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_SHOTS", {}); shots.isNotEmpty())
               #if JUCE_WINDOWS
                juce::ignoreUnused (std::system (("powershell -NoProfile -Command \"Add-Type -AssemblyName System.Windows.Forms, System.Drawing; $s = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds; "
                                                  "$i = New-Object System.Drawing.Bitmap $s.Width, $s.Height; [System.Drawing.Graphics]::FromImage($i).CopyFromScreen(0, 0, 0, 0, $i.Size); $i.Save('" + shots + "/" + juce::String (failures) + ".png')\"").toRawUTF8()));
               #elif JUCE_MAC
                juce::ignoreUnused (std::system (("screencapture -x " + shots + "/" + juce::String (failures) + ".png").toRawUTF8()));
               #else
                juce::ignoreUnused (std::system (("import -window root " + shots + "/" + juce::String (failures) + ".png").toRawUTF8()));
               #endif
            std::cout << "  FAILED: " << what << std::endl;
            say ("FAILED: " + what);
        }
    }
    void comeToFront()
    {
        auto& v = view();
        // Menus and dialogs close by themselves in a program that isn't in front, and the news of being in front can get lost.
        for (int i = 0; i < 20 && ! juce::Process::isForegroundProcess(); ++i)
        {
            if (i % 5 == 0)
                say ("    (Root isn't in front, so it's called there)");
            juce::Process::makeForegroundProcess();
            if (i > 0)
                hand.click (v.localPointToGlobal (juce::Point<int> (v.getWidth() / 3, 14)));
            v.getTopLevelComponent()->toFront (true);
            Hand::wait (100);
        }
        hand.click (v.localPointToGlobal (juce::Point<int> (v.getWidth() / 3, 14)));    // the keyboard goes to the window that was clicked
        Hand::wait (100);
    }
    bool expect (bool good, const juce::String& what)
    {
        if (! good)
            fail (what);
        else
            ++checks;
        return good;
    }

    const juce::File folder;
    Theme theme;
    juce::PropertiesFile settings { folder.getChildFile ("Root.settings"), juce::PropertiesFile::Options() };
    juce::AudioDeviceManager devices;
    std::unique_ptr<RootWindow> window;
    std::unique_ptr<juce::FileOutputStream> report;
    juce::StringArray told;
    Hand hand;
    int quits = 0;
};

const DeviceInfo* firstDevice (const juce::String& module, DeviceKind kind, const juce::String& look, int skip = 0)
{
    for (const auto& info : deviceCatalogue())
        if (info.module == module && info.kind == kind && info.look == look && skip-- == 0)
            return &info;
    return nullptr;
}

/** A short song with one of everything on it. */
juce::File makeSong (Rig& rig)
{
    auto& session = rig.session();
    const auto place = rig.folder.getChildFile ("Projects");
    place.createDirectory();
    if (! rig.expect (session.createProject (place, "Check").wasOk(), "A project can be made"))
        return {};
    const auto audio = session.getAudioFolder();
    audio.createDirectory();
    const double rate = 48000.0;
    juce::AudioBuffer<float> voice (1, (int) (rate * 8.0));
    double phase = 0.0;
    for (int n = 0; n < voice.getNumSamples(); ++n)
    {
        static constexpr double kNotes[] = { 57.0, 59.3, 61.0, 62.2, 64.0, 62.0, 60.7, 57.0 };
        const double t = n / rate, inNote = std::fmod (t, 1.0), pitch = kNotes[(int) t] + 0.3 * std::sin (t * 33.0);
        phase = std::fmod (phase + 440.0 * std::exp2 ((pitch - 69.0) / 12.0) / rate, 1.0);
        float value = 0.0f;
        for (int h = 1; h <= 8; ++h)
            value += 0.2f / (float) h * (float) std::sin (juce::MathConstants<double>::twoPi * phase * h);
        voice.setSample (0, n, value * (float) juce::jlimit (0.0, 1.0, juce::jmin (inNote * 20.0, (0.92 - inNote) * 20.0)));
    }
    const auto sung = audio.getChildFile ("Voice.wav"), again = audio.getChildFile ("Voice 2.wav"), guitar = audio.getChildFile ("Guitar.wav");
    writeWav (sung, voice, rate);
    voice.applyGain (0.7f);
    writeWav (again, voice, rate);
    writeWav (guitar, sine (196.0, rate, 8.0, 0.3f, 2), rate);

    session.edit ([&] (Project& p)
    {
        const auto clipOf = [&] (const juce::File& file, double start, double length)
        {
            Clip clip;
            clip.id = p.nextId++;
            clip.name = file.getFileNameWithoutExtension();
            clip.file = file;
            clip.start = start;
            clip.length = length;
            return clip;
        };
        const int a = p.addTrack ("Voice").id, b = p.addTrack ("Keys").id, c = p.addTrack ("Guitar").id, d = p.addTrack ("Drums").id, room = p.addGroup ("Room").id, band = p.addGroup ("Band").id;
        p.findTrack (a)->clips = { clipOf (sung, 0.0, 6.0) };
        p.findTrack (a)->clips[0].fadeIn = 0.2;
        p.findTrack (a)->takes = { clipOf (sung, 0.0, 8.0), clipOf (again, 0.0, 8.0) };
        p.findTrack (a)->sends = { { room } };
        p.findTrack (c)->clips = { clipOf (guitar, 1.0, 5.0) };
        p.findTrack (c)->output = band;
        for (const auto& [track, module, kind, look, skip] : { std::tuple (a, "echo", DeviceKind::effect, "", 0), std::tuple (a, "echo", DeviceKind::effect, "", 1), std::tuple (b, "kiln", DeviceKind::instrument, "", 0),
                                                               std::tuple (b, "kiln", DeviceKind::effect, "", 0), std::tuple (c, "stomp", DeviceKind::effect, "pedal", 0), std::tuple (c, "stomp", DeviceKind::effect, "pedal", 3),
                                                               std::tuple (c, "stomp", DeviceKind::effect, "amp", 0), std::tuple (room, "kiln", DeviceKind::effect, "", 20), std::tuple ((int) Project::kMaster, "kiln", DeviceKind::effect, "", 4) })
            if (const auto* info = firstDevice (module, kind, look, skip))
                p.addDevice (track, info->id);
        p.addDevice (d, "stomp.drums");
        const int notes = p.addNoteClip (b, 0.0, 8.0), beats = p.addNoteClip (d, 0.0, 8.0);
        for (int i = 0; i < 16; ++i)
        {
            p.findClip (notes)->notes.push_back ({ i * 1.0, 0.5, 60 + (i * 4) % 12, 0.5f + 0.03f * (float) i });
            p.findClip (beats)->notes.push_back ({ i * 1.0, 0.25, i % 2 == 0 ? 36 : 38, 0.9f });
        }
        if (auto* lane = p.addLane (a, Control::volume()))
            lane->points = { { 0.0, 0.0f }, { 2.0, -6.0f }, { 4.0, 0.0f } };
        const int vca = p.addVca ("Everything").id;
        p.findTrack (a)->vca = p.findTrack (b)->vca = vca;
        p.addMarker (0.0, "Verse");
        p.addMarker (4.0, "Chorus");
        p.loopStart = 2.0;
        p.loopEnd = 4.0;
    });
    rig.expect (session.save().wasOk(), "The project can be saved");
    const auto file = session.getProjectFile();
    rig.view().openProject (file);
    for (int i = 0; i < 200 && session.isLoading(); ++i)
        Hand::wait (20);
    Hand::wait (300);
    return file;
}

} // namespace

//==============================================================================
/** Goes round everything that can be pressed or turned on one screen after another. */
class Walker
{
public:
    Walker (Rig& r, const juce::File& file) : rig (r), song (file), base (r.project()), baseJson (r.json()) {}

    /** What nobody should press while testing: they open other programs, or the system's own file dialogs. */
    static bool isOutside (const juce::String& name)
    {
        for (const auto* text : { "Show the project's folder", "Show the presets folder", "Read the licence", "Change folder", "Open a project", "Add a folder", "Choose a folder", "Choose a place", "Choose a song", "Pick a finished song" })
            if (name.containsIgnoreCase (text))
                return true;
        return false;
    }

    void visit (const juce::String& name, std::function<void()> openIt, int every = 1)
    {
        const auto started = juce::Time::getMillisecondCounter();
        screen = name;
        open = std::move (openIt);
        reset();
        checkLayout (name);
        const auto parts = collect();
        int pressed = 0, turn = 0;
        static const auto justOne = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_PART", {});
        for (const auto& part : parts)
        {
            if (justOne.isNotEmpty() && ! part.what.contains (justOne))
                continue;
            if (turn++ % every != 0)
                continue;
            const auto key = part.what + "@" + name;
            if (! done.insert (part.place + key).second)
                continue;
            if (auto* c = find (part))
            {
                use (*c, part);
                ++pressed;
            }
            else
                rig.say ("  " + name + ": gone: " + part.what);
        }
        reset();
        std::cout << "  " << name << ": " << pressed << " of " << parts.size() << " used in " << (juce::Time::getMillisecondCounter() - started) / 1000 << " s" << std::endl;
    }

    //==========================================================================
    /** Nothing sticks out, nothing lies over something else, and every word fits. */
    void checkLayout (const juce::String& where)
    {
        for (auto* top : roots())
            forEach (*top, [&] (juce::Component& c)
            {
                auto* parent = c.getParentComponent();
                if (parent == nullptr || ! c.isShowing() || c.getBounds().isEmpty() || parent->getBounds().isEmpty())
                    return;
                const bool scrolls = isScrolled (c) || dynamic_cast<juce::Viewport*> (parent->getParentComponent()) != nullptr || dynamic_cast<juce::Viewport*> (parent) != nullptr;
                const auto type = typeOf (c);
                const bool control = isControl (c);
                if (control && ! scrolls && ! isClipped (c) && ! parent->getLocalBounds().expanded (1).contains (c.getBounds()))
                    rig.fail (where + ": sticks out of its panel: " + nameOf (c) + " " + c.getBounds().toString() + " in " + parent->getLocalBounds().toString());
                if (control)
                    for (int i = parent->getIndexOfChildComponent (&c) + 1; i < parent->getNumChildComponents(); ++i)
                        if (auto* other = parent->getChildComponent (i); other->isVisible() && isControl (*other))
                            if (const auto over = c.getBounds().getIntersection (other->getBounds()); over.getWidth() > 2 && over.getHeight() > 2)
                                rig.fail (where + ": " + nameOf (*other) + " lies over " + nameOf (c));
                if (const auto [text, wide, room] = measure (c); wide > room + 1.0f)
                    rig.fail (where + ": doesn't fit: \"" + text + "\" needs " + juce::String (wide, 0) + ", has " + juce::String (room, 0) + ": " + nameOf (c));
            });
    }

    void reset()
    {
        auto& view = rig.view();
        rig.comeToFront();
        for (int i = 0; i < 4 && ! menus().empty(); ++i)
        {
            juce::PopupMenu::dismissAllActiveMenus();
            Hand::wait (40);
        }
        for (int i = 0; i < 400 && UiProbe::exporting (view); ++i)
            Hand::wait (20);
        for (int i = 0; i < 12 && juce::Component::getNumCurrentlyModalComponents() > 0; ++i)
        {
            juce::Component::SafePointer<juce::Component> modal (juce::Component::getCurrentlyModalComponent());
            const auto what = modal->getName();
            if (auto* label = dynamic_cast<juce::Label*> (modal.getComponent()))
            {
                label->hideEditor (true);
                Hand::wait (20);
                continue;
            }
            if (dynamic_cast<juce::CallOutBox*> (modal.getComponent()) != nullptr)
                Hand::wait (220);                                 // it isn't dismissed in its first moments
            rig.hand.key (juce::KeyPress::escapeKey);
            Hand::wait (60);
            if (modal != nullptr && modal->isCurrentlyModal())
            {
                rig.hand.key (juce::KeyPress::escapeKey);     // the first may have ended typing in a box
                Hand::wait (80);
            }
            if (modal != nullptr && modal->isCurrentlyModal())
            {
                rig.fail ("Escape doesn't close \"" + what + "\" (" + typeOf (*modal) + ")");
                modal->exitModalState (0);
                Hand::wait (60);
            }
        }
        auto& state = rig.state();
        auto& session = rig.session();
        if (! view.isProjectOpen() || session.getProjectFile() != song)
        {
            session.save();
            view.openProject (song);
            Hand::wait (100);
        }
        if (session.isRecording() || rig.engine().isPlaying())
            session.stopTransport();
        for (int i = 0; i < 100 && (session.isRecording() || rig.engine().isPlaying() || session.isLoading()); ++i)
            Hand::wait (15);
        rig.engine().metronome = false;
        rig.engine().seek (0);
        if (session.isWritingAutomation())
            session.setWritingAutomation (false);
        if (session.isLowLatencyMode())
            session.setLowLatencyMode (false);
        if (rig.json() != baseJson)
            session.edit ([this] (Project& p) { p = base; });
        UiProbe::typed (view);
        UiProbe::hideMessage (view);
        state.typeToPlay = false;
        state.playOn = state.chordStyle = 0;
        state.playOctave = 4;
        state.touch = 0.5f;
        state.ring = false;
        state.pixelsPerSecond = 60.0;
        state.scrollSeconds = 0.0;
        state.scrollY = 0;
        state.snapBeats = 1.0;
        state.featured = 0;
        state.automationShown = { rig.trackId ("Voice") };
        state.metersBefore = false;
        state.metersAverage = true;
        UiProbe::showSide (view);
        rig.window->setMinimised (false);
        open();
        state.sendChangeMessage();
        Hand::wait (50);
    }

    /** For the jobs: opens a screen with everything as it was at first, and does that again. */
    void begin (const juce::String& name, std::function<void()> openIt)
    {
        screen = name;
        open = std::move (openIt);
        reset();
    }
    void again()    { reset(); }

    std::vector<juce::Component*> menus()
    {
        std::vector<juce::Component*> all;
        for (auto* c : desktopWindows())
            if (c->getName() == "menu")
                all.push_back (c);
        return all;
    }

private:
    struct Part { juce::Component* top; std::vector<int> path; juce::String what, type, place; };

    static bool isControl (juce::Component& c)
    {
        return dynamic_cast<juce::Button*> (&c) != nullptr || dynamic_cast<juce::Slider*> (&c) != nullptr || dynamic_cast<juce::ComboBox*> (&c) != nullptr || dynamic_cast<juce::TextEditor*> (&c) != nullptr
                || dynamic_cast<juce::Label*> (&c) != nullptr || dynamic_cast<juce::ListBox*> (&c) != nullptr;
    }
    /** On purpose: scrolled out of sight, as the rows of the song are. */
    static bool isClipped (juce::Component& c)
    {
        for (auto* p = c.getParentComponent(); p != nullptr; p = p->getParentComponent())
            if (p->getParentComponent() != nullptr && ! p->getParentComponent()->getLocalBounds().contains (p->getBounds()))
                return true;
        return false;
    }

    /** Rows of the song and strips of the mixer move past an edge that they're cut off at. */
    static bool isScrolled (juce::Component& c)
    {
        for (auto* p = &c; p != nullptr; p = p->getParentComponent())
            if (const auto type = typeOf (*p); type.contains ("Header") || type.contains ("Strip") || (dynamic_cast<juce::TextButton*> (p) != nullptr && textOf (*p).startsWith ("Add ") && p->findParentComponentOfClass<Timeline>() != nullptr))
                return true;
        return false;
    }

    static std::tuple<juce::String, float, float> measure (juce::Component& c)
    {
        const auto width = [] (const juce::Font& f, const juce::String& text) { return juce::GlyphArrangement::getStringWidth (f, text); };
        auto& look = c.getLookAndFeel();
        if (auto* button = dynamic_cast<juce::TextButton*> (&c))
            return { button->getButtonText(), width (look.getTextButtonFont (*button, button->getHeight()), button->getButtonText()), (float) button->getWidth() - 6.0f };
        if (auto* label = dynamic_cast<juce::Label*> (&c); label != nullptr && dynamic_cast<juce::ComboBox*> (label->getParentComponent()) == nullptr)
        {
            const auto font = look.getLabelFont (*label);
            const int lines = juce::jmax (1, (int) ((float) label->getHeight() / font.getHeight()));
            float widest = 0.0f;
            for (const auto& line : juce::StringArray::fromLines (label->getText()))
                widest = juce::jmax (widest, width (font, line));
            return { label->getText(), widest * juce::jmin (1.0f, juce::jmax (0.01f, label->getMinimumHorizontalScale())), (float) (label->getWidth() - label->getBorderSize().getLeftAndRight()) * (float) lines };
        }
        if (auto* box = dynamic_cast<juce::ComboBox*> (&c))
            if (auto* label = findIn<juce::Label> (*box))
                return { box->getText(), width (look.getComboBoxFont (*box), box->getText()) * 0.9f, (float) (label->getWidth() - label->getBorderSize().getLeftAndRight()) };
        return { {}, 0.0f, 0.0f };
    }

    /** What can be reached now: the dialog in front if there is one, or every window. */
    std::vector<juce::Component*> roots()
    {
        if (auto* modal = juce::Component::getCurrentlyModalComponent())
            return { modal->getTopLevelComponent() };
        return desktopWindows();
    }

    std::vector<Part> collect()
    {
        std::vector<Part> all;
        const std::function<void (juce::Component*, juce::Component&, std::vector<int>)> add = [&] (juce::Component* top, juce::Component& c, std::vector<int> path)
        {
            if (! c.isVisible())
                return;
            if (c.isShowing() && ! c.getBounds().isEmpty())
            {
                juce::String place;
                for (const int i : path)
                    place << i << ".";
                all.push_back ({ top, path, nameOf (c), typeOf (c), place });
            }
            // What these are made of is used by using them.
            if (dynamic_cast<juce::ComboBox*> (&c) != nullptr || dynamic_cast<juce::Slider*> (&c) != nullptr || dynamic_cast<juce::Button*> (&c) != nullptr || dynamic_cast<juce::Label*> (&c) != nullptr
                 || dynamic_cast<juce::TextEditor*> (&c) != nullptr)
                return;
            for (int i = 0; i < c.getNumChildComponents(); ++i)
            {
                auto next = path;
                next.push_back (i);
                add (top, *c.getChildComponent (i), next);
            }
        };
        for (auto* top : roots())
            add (top, *top, {});
        return all;
    }

    juce::Component* find (const Part& part)
    {
        for (int attempt = 0; attempt < 2; ++attempt)
        {
            for (auto* top : roots())
            {
                auto* c = top;
                for (const int i : part.path)
                    c = c != nullptr ? c->getChildComponent (i) : nullptr;
                if (c != nullptr && c->isShowing() && typeOf (*c) == part.type && ! c->getBounds().isEmpty() && nameOf (*c).upToFirstOccurrenceOf ("\"", false, false) == part.what.upToFirstOccurrenceOf ("\"", false, false))
                    if (part.type != "TextButton" || nameOf (*c) == part.what)
                        return c;
            }
            // The rows of the song may have been made anew, in another order.
            juce::Component* same = nullptr;
            for (auto* top : roots())
                forEach (*top, [&] (juce::Component& c) { if (same == nullptr && c.isShowing() && typeOf (c) == part.type && nameOf (c) == part.what) same = &c; });
            if (same != nullptr)
                return same;
            reset();
        }
        return nullptr;
    }

    //==========================================================================
public:
    /** A place where the mouse really lands on it, on the screen. */
    std::optional<juce::Point<int>> placeOn (juce::Component& c)
    {
        for (auto* p = c.getParentComponent(); p != nullptr; p = p->getParentComponent())
            if (auto* port = dynamic_cast<juce::Viewport*> (p))
                if (auto* content = port->getViewedComponent())
                    if (const auto at = content->getLocalArea (&c, c.getLocalBounds()); ! port->getViewArea().contains (at))
                        port->setViewPosition (juce::jmax (0, at.getX() - 10), juce::jmax (0, at.getY() - 10));
        const auto lands = [&] (juce::Point<int> local)
        {
            const auto on = c.localPointToGlobal (local);
            auto* hit = juce::Desktop::getInstance().findComponentAt (on);
            return hit == &c || (hit != nullptr && c.isParentOf (hit) && isControl (c));
        };
        const auto area = c.getLocalBounds();
        for (const auto& [x, y] : { std::pair (0.5f, 0.5f), std::pair (0.5f, 0.3f), std::pair (0.3f, 0.5f), std::pair (0.7f, 0.5f), std::pair (0.5f, 0.7f), std::pair (0.12f, 0.15f), std::pair (0.88f, 0.15f), std::pair (0.12f, 0.88f), std::pair (0.88f, 0.88f), std::pair (0.5f, 0.06f),
                                    std::pair (0.5f, 0.95f), std::pair (0.03f, 0.5f), std::pair (0.97f, 0.5f), std::pair (0.02f, 0.02f), std::pair (0.98f, 0.98f) })
            if (const auto local = area.getRelativePoint (x, y); lands (local))
                return c.localPointToGlobal (local);
        return {};
    }

private:
    /** Everything that could change when something's pressed, as text. */
    juce::String look()
    {
        juce::String all;
        for (auto* top : desktopWindows())
            forEach (*top, [&] (juce::Component& c)
            {
                all << typeOf (c) << "|" << textOf (c) << "|" << c.getX() << "," << c.getY() << "," << c.getWidth() << "," << c.getHeight();
                if (const auto* button = dynamic_cast<juce::Button*> (&c))
                    all << (button->getToggleState() ? "|on" : "|off");
                if (const auto* list = dynamic_cast<juce::ListBox*> (&c))
                    all << "|" << list->getSelectedRow();
                all << "\n";
            });
        const auto& s = rig.state();
        all << s.pixelsPerSecond << "/" << s.scrollSeconds << "/" << s.scrollY << "/" << s.snapBeats << "/" << s.selectedTrack << "/" << s.selectedClip << "/" << s.featured << "/" << (int) s.selectedClips.size() << "/" << (int) s.automationShown.size()
            << "/" << (int) s.metersBefore << (int) s.metersAverage << (int) s.typeToPlay << "/" << (int) rig.engine().metronome << (int) rig.engine().isPlaying() << (int) rig.session().isRecording() << (int) rig.session().isWritingAutomation() << (int) rig.session().isLowLatencyMode()
            << "/" << rig.session().getRevision() << "/" << UiProbe::message (rig.view()) << "/" << juce::Component::getNumCurrentlyModalComponents();
        return all;
    }

    /** Undo puts the song back, and redo brings the change again. Switches such as mute aren't part of undo. */
    void checkUndo (const juce::String& what, const juce::String& before)
    {
        const auto after = rig.json();
        if (after == before || rig.session().isRecording() || ! rig.view().isProjectOpen() || rig.session().getProjectFile() != song)
            return;
        const auto plain = [] (juce::String json)
        {
            juce::StringArray lines;
            for (const auto& line : juce::StringArray::fromLines (json))
                if (! (line.contains ("\"mute\"") || line.contains ("\"solo\"") || line.contains ("\"armed\"") || line.contains ("\"monitor\"") || line.contains ("\"input\"") || line.contains ("\"stereoInput\"") || line.contains ("\"nextId\"")
                        || line.contains ("\"loop") || line.contains ("\"soloSafe\"")))
                    lines.add (line);
            return lines.joinIntoString ("\n");
        };
        if (plain (after) == plain (before))
            return;
        rig.session().undo();
        rig.expect (plain (rig.json()) == plain (before), screen + ": undo doesn't bring back what was there before: " + what);
        rig.session().redo();
        rig.expect (plain (rig.json()) == plain (after), screen + ": redo doesn't bring the change again: " + what);
    }

    juce::String outcome (const juce::String& before, const juce::String& jsonBefore)
    {
        juce::String what;
        if (auto* modal = juce::Component::getCurrentlyModalComponent(); modal != nullptr && modal->getName() != "menu")
            what << " opened \"" << modal->getName() << "\" (" << typeOf (*modal) << ")";
        if (rig.json() != jsonBefore)
            what << " changed the song";
        if (const auto message = UiProbe::message (rig.view()); message.isNotEmpty())
            what << " said \"" << message.replaceCharacter ('\n', ' ') << "\"";
        if (what.isEmpty())
            what = look() == before ? " NOTHING" : " changed the screen";
        return what;
    }

    void use (juce::Component& c, const Part& part)
    {
        const auto what = part.what;
        if (isOutside (what))
            return rig.say ("  " + screen + ": left alone: " + what);
        const auto at = placeOn (c);
        if (! at)
        {
            if (auto* label = dynamic_cast<juce::Label*> (&c); isControl (c) && c.isEnabled() && ! isClipped (c) && ! isScrolled (c) && (label == nullptr || label->isEditable()))
                rig.fail (screen + ": can't be reached with the mouse: " + what + " at " + c.getScreenBounds().toString());
            return;
        }
        rig.say ("  " + screen + ": " + what);
        if (auto* window = dynamic_cast<juce::TopLevelWindow*> (c.getTopLevelComponent()); window != nullptr && ! window->isActiveWindow() && juce::Component::getNumCurrentlyModalComponents() == 0)
        {
            window->toFront (true);
            Hand::wait (250);
        }
        juce::Component::SafePointer<juce::Component> safe (&c);
        auto json = rig.json();
        auto before = look();
        const auto fresh = [&]
        {
            reset();
            safe = find (part);
            json = rig.json();
            before = look();
            return safe != nullptr;
        };

        if (auto* slider = dynamic_cast<juce::Slider*> (&c); slider != nullptr && c.isEnabled())
        {
            const double was = slider->getValue();
            const bool sideways = slider->isHorizontal();
            for (const int by : { 24, -24, 60, -60 })
            {
                rig.expect (rig.hand.drag (*at, at->translated (sideways ? by : 0, sideways ? 0 : by)), screen + ": the mouse doesn't get to " + what);
                if (safe == nullptr || std::abs (slider->getValue() - was) > 1.0e-9)
                    break;
            }
            if (safe != nullptr)
                rig.expect (std::abs (slider->getValue() - was) > 1.0e-9, screen + ": doesn't move: " + what);
            Hand::wait (30);
            rig.say ("    dragged:" + outcome (before, json));
            checkUndo (what, json);
            if (safe != nullptr && slider->isDoubleClickReturnEnabled() && fresh())
            {
                slider = dynamic_cast<juce::Slider*> (safe.getComponent());
                rig.hand.doubleClick (*placeOn (*slider));
                Hand::wait (30);
                if (safe != nullptr)
                {
                    slider = dynamic_cast<juce::Slider*> (safe.getComponent());
                    rig.expect (std::abs (slider->getValue() - slider->getDoubleClickReturnValue()) < 0.02 * (slider->getMaximum() - slider->getMinimum()), screen + ": a double click doesn't reset " + what + " (" + juce::String (slider->getValue()) + ", for " + textOf (*slider) + " " + slider->getScreenBounds().toString() + ")");
                }
            }
        }
        else if (auto* editor = dynamic_cast<juce::TextEditor*> (&c))
        {
            rig.hand.click (*at);
            rig.hand.key ('a', juce::ModifierKeys::commandModifier);
            rig.hand.type ("a1");
            if (safe != nullptr && ! editor->isReadOnly())
                rig.expect (editor->getText().containsIgnoreCase ("1"), screen + ": can't be typed in: " + what);
            rig.say ("    typed in:" + outcome (before, json));
        }
        else if (auto* label = dynamic_cast<juce::Label*> (&c); label != nullptr && label->isEditable())
        {
            const auto was = label->getText();
            if (label->isEditableOnDoubleClick())
                rig.hand.doubleClick (*at);
            else
                rig.hand.click (*at);
            for (int i = 0; i < 25 && safe != nullptr && ! label->isBeingEdited(); ++i)
                Hand::wait (20);
            if (rig.expect (safe != nullptr && label->isBeingEdited(), screen + ": doesn't open for typing: " + what))
            {
                rig.hand.key ('a', juce::ModifierKeys::commandModifier);
                rig.hand.type (dynamic_cast<NumberBox*> (label) != nullptr ? "93" : "3");
                const auto typed = label->getCurrentTextEditor() != nullptr ? label->getCurrentTextEditor()->getText() : juce::String ("nothing");
                rig.hand.key (juce::KeyPress::returnKey);
                for (int i = 0; i < 40 && safe != nullptr && label->isBeingEdited(); ++i)
                    Hand::wait (20);
                Hand::wait (60);
                rig.say ("    typed " + typed + ", was " + was + ", now " + (safe != nullptr ? label->getText() : juce::String ("gone")));
                rig.expect (safe == nullptr || (! label->isBeingEdited() && label->getText() != was) || was.contains ("3"), screen + ": typing changes nothing: " + what);
            }
            rig.say ("    typed in:" + outcome (before, json));
            checkUndo (what, json);
            if (dynamic_cast<NumberBox*> (label) != nullptr && fresh())
            {
                label = dynamic_cast<juce::Label*> (safe.getComponent());
                const auto old = label->getText();
                const auto on = *placeOn (*label);
                rig.hand.drag (on, on.translated (0, -40));
                if (safe != nullptr && label->getText() == old)
                    rig.hand.drag (on, on.translated (0, 80));
                rig.expect (safe == nullptr || label->getText() != old, screen + ": can't be dragged: " + what);
                checkUndo (what + ", dragged", json);
            }
        }
        else
        {
            rig.expect (rig.hand.click (*at), screen + ": the mouse doesn't get to " + what);
            Hand::wait (45);
            if (! menus().empty())
                walkMenu (part, false);
            else
            {
                const auto came = outcome (before, json);
                rig.say ("    clicked:" + came + (safe == nullptr || safe->isEnabled() ? "" : " (it's greyed out)"));
                checkUndo (what, json);
            }
        }
        if (! fresh())
            return;
        // A right click may have a menu for it.
        if (const auto on = placeOn (*safe))
        {
            rig.hand.click (*on, Hand::right);
            Hand::wait (45);
            if (! menus().empty())
                walkMenu (part, true);
            else if (const auto came = outcome (before, json); came != " NOTHING")
                rig.say ("    right-clicked:" + came);
        }
        if (safe != nullptr && ! dynamic_cast<juce::Slider*> (safe.getComponent()))
        {
            rig.hand.wheel (-1);
            rig.hand.wheel (1);
        }
        reset();
    }

    //==========================================================================
    struct Item { juce::Component* c; juce::String title; bool sub, enabled; };
    std::vector<Item> itemsOf (juce::Component& menu)
    {
        std::vector<Item> all;
        forEach (menu, [&] (juce::Component& c)
        {
            if (auto* handler = c.getAccessibilityHandler(); handler != nullptr && handler->getRole() == juce::AccessibilityRole::menuItem)
                all.push_back ({ &c, handler->getTitle(), handler->getCurrentState().isExpandable(), handler->getActions().contains (juce::AccessibilityActionType::press) });
        });
        return all;
    }

    bool openMenu (const Part& part, bool rightClick)
    {
        reset();
        auto* c = find (part);
        const auto at = c != nullptr ? placeOn (*c) : std::nullopt;
        if (! at)
        {
            rig.say (juce::String ("    no place to click: ") + (c == nullptr ? "it's gone" : c->getScreenBounds().toString()));
            return false;
        }
        rig.hand.click (*at, rightClick ? Hand::right : Hand::left);
        for (int i = 0; i < 100 && menus().empty(); ++i)
            Hand::wait (20);
        return ! menus().empty();
    }

    /** Points at an item. If there's no room on the screen to see it, it's chosen the way a screen reader would. */
    bool pointAt (const Item& item)
    {
        const auto place = item.c->getScreenBounds();
        const auto window = item.c->getTopLevelComponent()->getScreenBounds();
        if (! window.contains (place.getCentre()) || ! juce::Desktop::getInstance().getDisplays().getTotalBounds (false).contains (place.getCentre()))
            return false;
        rig.hand.moveTo (place.getCentre().translated (-3, 0));
        rig.hand.moveTo (place.getCentre());
        return true;
    }

    void walkMenu (const Part& part, bool rightClick)
    {
        Hand::wait (60);
        std::vector<std::vector<int>> toDo;
        const auto list = [&] (std::vector<int> above)
        {
            const auto all = menus();
            const auto items = itemsOf (*all.back());
            for (int i = (int) items.size(); --i >= 0;)
            {
                auto next = above;
                next.push_back (i);
                toDo.push_back (next);
            }
            for (const auto& item : items)
                if (const auto place = item.c->getScreenBounds(); item.title.isNotEmpty() && ! juce::Desktop::getInstance().getDisplays().getTotalBounds (false).expanded (2).contains (item.c->getTopLevelComponent()->getScreenBounds()))
                    rig.fail (screen + ": a menu goes off the screen: " + item.title);
        };
        list ({});
        bool isOpen = true;
        while (! toDo.empty())
        {
            const auto path = toDo.back();
            toDo.pop_back();
            if (auto* c = find (part); ! isOpen && c != nullptr && (isClipped (*c) || isScrolled (*c)) && ! placeOn (*c))
                return rig.say ("    the rest of the menu waits: this is scrolled out of sight now");
            if (! isOpen && ! openMenu (part, rightClick) && ! (rig.say ("    A SECOND CLICK was needed to open the menu"), openMenu (part, rightClick)))
                return rig.fail (screen + ": the menu didn't open again: " + part.what + (find (part) == nullptr ? " (it's gone)" : ""));
            isOpen = true;
            juce::String title;
            bool lost = false;
            const auto json = rig.json();
            for (size_t depth = 0; depth < path.size(); ++depth)
            {
                const auto open_ = menus();
                if (open_.size() <= depth)
                {
                    lost = true;
                    break;
                }
                const auto items = itemsOf (*open_[depth]);
                if (path[depth] >= (int) items.size())
                {
                    lost = true;
                    break;
                }
                const auto item = items[(size_t) path[depth]];
                title << (depth > 0 ? " > " : "") << item.title;
                const bool last = depth + 1 == path.size();
                if (last && ! item.sub && ! usedItems.insert ((depth == 0 ? part.type : juce::String()) + (title.startsWith ("Automate") ? "Automate > " + juce::String ((int) depth) + (path[depth] < 2 ? item.title : juce::String()) : title)).second)
                {
                    lost = true;    // the same one as on another track
                    break;
                }
                if (last && (isOutside (title) || ! item.enabled))
                {
                    rig.say ("    menu: left alone: " + title);
                    lost = true;
                    break;
                }
                if (item.sub)
                {
                    pointAt (item);
                    for (int i = 0; i < 40 && menus().size() <= depth + 1; ++i)
                        Hand::wait (15);
                    if (menus().size() <= depth + 1)
                    {
                        rig.fail (screen + ": the menu inside doesn't open: " + title);
                        lost = true;
                        break;
                    }
                    if (last)
                    {
                        list (path);
                        lost = true;
                        break;
                    }
                    continue;
                }
                const auto before = look();
                juce::Component::SafePointer<juce::Component> safe (item.c);
                // A menu takes no clicks in the first quarter of a second, so a double click can't choose something by mistake.
                const bool byHand = path[depth] < 3 || depth == 0;
                if (byHand)
                    Hand::wait (270);
                if (byHand && pointAt (item))
                {
                    Hand::wait (depth == 0 && ! items[0].sub ? 60 : 450);    // while what's inside another one closes
                    rig.hand.press();
                    Hand::wait (60);
                    rig.hand.letGo();
                }
                else
                    item.c->getAccessibilityHandler()->getActions().invoke (juce::AccessibilityActionType::press);
                for (int i = 0; i < 40 && ! menus().empty(); ++i)
                    Hand::wait (15);
                Hand::wait (70);
                if (! menus().empty() && ! title.contains ("...") && title != "Choose its tracks")    // some go on to another menu
                    rig.fail (screen + ": choosing doesn't close the menu: " + title + (byHand ? " (by hand)" : "") + " " + juce::String ((int) menus().size()));
                rig.say ("    menu: " + title + ":" + outcome (before, json));
                checkUndo (part.what + ", " + title, json);
                isOpen = false;
            }
            if (lost && ! path.empty() && path.size() > 1)
                isOpen = false;     // close what's inside before the next one
        }
        reset();
    }

    Rig& rig;
    const juce::File song;
    const Project base;
    const juce::String baseJson;
    juce::String screen;
    std::function<void()> open;
    std::set<juce::String> done, usedItems;
};



//==============================================================================
/** Whole pieces of work, done with the mouse and the keyboard, and what should have come of them. */
class Jobs
{
public:
    Jobs (Rig& r, Walker& w) : rig (r), walker (w), view (r.view()) {}

    void begin (const juce::String& name, std::function<void()> open)
    {
        job = name;
        walker.begin (name, std::move (open));
    }
    bool want (bool good, const juce::String& what)
    {
        rig.say ("  " + job + ": " + what + (good ? ": yes" : ": NO"));
        return rig.expect (good, job + ": " + what);
    }
    template <typename Condition> bool until (Condition&& condition, int milliseconds = 5000)
    {
        for (int i = 0; i < milliseconds / 20 && ! condition(); ++i)
            Hand::wait (20);
        return condition();
    }
    juce::Component* named (const juce::String& type, juce::Component* on = nullptr)
    {
        juce::Component* found = nullptr;
        for (auto* top : on != nullptr ? std::vector<juce::Component*> { on } : desktopWindows())
            forEach (*top, [&] (juce::Component& c) { if (found == nullptr && c.isShowing() && typeOf (c) == type) found = &c; });
        return found;
    }
    juce::Button* button (const juce::String& text, juce::Component* on = nullptr)
    {
        for (auto* top : on != nullptr ? std::vector<juce::Component*> { on } : desktopWindows())
            if (auto* b = findIn<juce::Button> (*top, [&] (juce::Button& x) { return x.isShowing() && (x.getButtonText() == text || x.getTooltip().startsWith (text)); }))
                return b;
        return nullptr;
    }
    bool press (const juce::String& text, juce::Component* on = nullptr)
    {
        auto* b = button (text, on);
        if (! want (b != nullptr, "there's a button \"" + text + "\""))
            return false;
        rig.hand.click (b->getScreenBounds().getCentre());
        Hand::wait (60);
        return true;
    }
    /** Where a moment on a track is, on the screen. */
    juce::Point<int> placeOf (const char* track, double seconds, float down = 0.6f)
    {
        auto* lanes = named ("Timeline::Lanes");
        int y = 0;
        for (const auto& t : rig.project().tracks)
        {
            if (t.name == track)
                break;
            y += Timeline::kTrackHeight + (rig.state().isShowingAutomation (t.id) ? Timeline::kLaneHeight * juce::jmax (1, (int) t.automation.size()) : 0);
        }
        return lanes->localPointToGlobal (juce::Point<int> (juce::roundToInt ((seconds - rig.state().scrollSeconds) * rig.state().pixelsPerSecond), y - rig.state().scrollY + juce::roundToInt (down * Timeline::kTrackHeight)));
    }
    const Track& track (const char* name)    { return *rig.project().findTrack (rig.trackId (name)); }
    double seconds()                         { return UiProbe::context (view).playheadSeconds(); }
    void select (const char* name, bool withClip = false)
    {
        const int id = juce::String (name) == "master" ? (int) Project::kMaster : rig.trackId (name);
        const auto* t = rig.project().findTrack (id);
        rig.state().select (id, withClip && t != nullptr && ! t->clips.empty() ? t->clips[0].id : 0);
        Hand::wait (30);
    }
    void root (int dock)    { UiProbe::putAllBack (view); UiProbe::show (view, App::root); UiProbe::song (view).showDock (dock); rig.state().automationShown.clear(); }

    //==========================================================================
    void poorButton()
    {
        begin ("The Poor button", [this] { UiProbe::putAllBack (view); UiProbe::show (view, App::echo); select ("Voice", true); });
        forEach (view, [&] (juce::Component& c)    // it's beside the takes, not the machines
        {
            if (auto* s = dynamic_cast<Switch*> (&c); s != nullptr && s->isShowing() && s->getIdealWidth() < 260 && s->onChosen && s->getChosen() == 1)
                s->onChosen (0);
        });
        Hand::wait (60);
        const auto poor = [this] { const DeviceState* found = nullptr; for (const auto& d : track ("Voice").devices) if (d.type == "echo.poor") found = &d; return found; };
        juce::Button* button = nullptr;
        forEach (view, [&] (juce::Component& c) { if (auto* b = dynamic_cast<juce::Button*> (&c); b != nullptr && b->isShowing() && b->getButtonText() == "Poor") button = b; });
        want (button != nullptr && poor() == nullptr, "it's there, and off");
        if (button == nullptr)
            return;
        const auto before = rig.json();
        const auto at = button->getScreenBounds().getCentre();
        rig.hand.click (at);
        Hand::wait (80);
        want (poor() != nullptr && track ("Voice").devices.front().type == "echo.poor" && button->getToggleState(), "one press puts it first on the voice");
        takePicture ("poor");
        rig.hand.click (at.translated (4, 0));
        Hand::wait (80);
        want (poor() != nullptr && poor()->bypass && ! button->getToggleState(), "the next lets the voice go around it");
        rig.hand.click (at);
        Hand::wait (80);
        want (poor() != nullptr && ! poor()->bypass && button->getToggleState(), "and one more brings it back");
        rig.engine().play();
        Hand::wait (600);
        want (rig.engine().isPlaying(), "the song plays through it");
        rig.engine().stop();
        for (int i = 0; i < 3; ++i)
            rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        want (rig.json() == before, "Ctrl+Z takes it away again");
        walker.again();
    }

    //==========================================================================
    void timeline()
    {
        begin ("Clips", [this] { root (0); });
        const auto& clip = [this] () -> const Clip& { return track ("Voice").clips[0]; };
        rig.hand.drag (placeOf ("Voice", 3.0), placeOf ("Voice", 5.0));
        want (near (clip().start, 2.0, 0.01), "a clip moves with the mouse, onto the grid (" + juce::String (clip().start) + ")");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        want (near (clip().start, 0.0, 0.001), "Ctrl+Z puts it back");
        rig.hand.drag (placeOf ("Voice", 3.0), placeOf ("Guitar", 9.5));
        want (track ("Voice").clips.empty() && track ("Guitar").clips.size() == 2, "a clip goes to another track");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.hand.drag (placeOf ("Voice", 5.98), placeOf ("Voice", 4.0));
        want (near (clip().length, 4.0, 0.06), "its end can be dragged (" + juce::String (clip().length) + ")");
        rig.hand.drag (placeOf ("Voice", 0.02), placeOf ("Voice", 1.02));
        want (near (clip().start, 1.0, 0.06) && near (clip().offset, 1.0, 0.06), "its start can be dragged (" + juce::String (clip().start) + ")");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        const double fade = clip().fadeIn;
        rig.hand.drag (placeOf ("Voice", fade + 5.0 / 60.0, 0.16f), placeOf ("Voice", fade + 1.0, 0.16f));
        want (clip().fadeIn > fade + 0.4, "the fade can be dragged (" + juce::String (clip().fadeIn) + ")");
        walker.again();

        // One that isn't on the grid goes straight down without sliding in time.
        rig.session().edit ([&] (Project& p) { p.findTrack (rig.trackId ("Voice"))->clips[0].start = 0.37; });
        Hand::wait (60);
        rig.hand.drag (placeOf ("Voice", 3.0), placeOf ("Guitar", 3.0).translated (2, 0));
        want (track ("Voice").clips.empty() && near (track ("Guitar").clips[0].start, 0.37, 1.0e-6), "straight down it stays where it is in time (" + juce::String (track ("Guitar").clips[0].start) + ")");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        // Its edge catches the edge of another clip, off the grid.
        rig.session().edit ([&] (Project& p) { auto copy = p.findTrack (rig.trackId ("Voice"))->clips[0]; copy.id = p.nextId++; copy.length = 1.13; copy.start = 9.0; p.placeClip (*p.findTrack (rig.trackId ("Voice")), copy); });
        Hand::wait (60);
        const double end = clip().end();
        rig.hand.drag (placeOf ("Voice", 9.6), placeOf ("Voice", end + 0.6).translated (4, 0));
        want (track ("Voice").clips.size() == 2 && near (track ("Voice").clips[1].start, end, 1.0e-6) && near (clip().end(), end, 1.0e-6), "it joins on to the clip before it exactly (" + juce::String (track ("Voice").clips.back().start) + " to " + juce::String (end) + ")");
        // Nothing happens to the song until it's let go.
        const auto still = rig.json();
        rig.hand.moveTo (placeOf ("Voice", 3.0));
        rig.hand.press();
        rig.hand.moveTo (placeOf ("Voice", 3.5));
        rig.hand.moveTo (placeOf ("Guitar", 4.5));
        Hand::wait (60);
        want (rig.json() == still, "the song waits until the mouse lets go");
        takePicture ("dragging a clip");
        rig.hand.moveTo (placeOf ("Voice", 3.5));
        rig.hand.moveTo (placeOf ("Voice", 3.0));
        rig.hand.letGo();
        want (rig.json() == still, "dragged back to where it was, nothing has changed");
        // At the edge of the window it goes on by itself.
        rig.hand.moveTo (placeOf ("Voice", 3.0));
        rig.hand.press();
        rig.hand.moveTo (placeOf ("Voice", 4.0));
        auto* lanes = named ("Timeline::Lanes");
        rig.hand.moveTo (lanes->getScreenBounds().getTopRight().translated (-4, placeOf ("Voice", 4.0).y - lanes->getScreenY()));
        const double shown = rig.state().scrollSeconds;
        Hand::wait (900);
        want (rig.state().scrollSeconds > shown + 0.5, "at the edge the song moves along (" + juce::String (rig.state().scrollSeconds) + ")");
        const double far = rig.state().scrollSeconds;
        rig.hand.letGo();
        want (track ("Voice").clips.back().start > far, "and the clip lands there (" + juce::String (track ("Voice").clips.back().start) + ")");
        walker.again();

        // A group can't hold clips, so it stays on the last track that can. Further down there's a new track for it.
        const auto lanesAt = [&] { return named ("Timeline::Lanes")->getScreenBounds(); };
        for (const bool below : { false, true })
        {
            const int tracks = (int) rig.project().tracks.size();
            const auto song = rig.json();
            rig.hand.moveTo (placeOf ("Keys", 3.0));
            rig.hand.press();
            rig.hand.moveTo (placeOf ("Drums", 3.0));
            rig.hand.moveTo ({ placeOf ("Keys", 3.0).x, lanesAt().getBottom() - 4 });
            for (int last = -1, still = 0, i = 0; still < 5 && i < 100; ++i)    // it scrolls down to the end
            {
                Hand::wait (100);
                still = rig.state().scrollY == last ? still + 1 : 0;
                last = rig.state().scrollY;
            }
            Hand::wait (300);
            if (! below)
                rig.hand.moveTo (placeOf ("Band", 3.0));
            else
                takePicture ("dragging to a new track");
            rig.hand.letGo();
            const auto& p = rig.project();
            if (! below)
                want ((int) p.tracks.size() == tracks && track ("Band").clips.empty() && track ("Keys").clips.empty() && track ("Drums").clips.size() == 1 && near (track ("Drums").clips[0].start, 0.0, 1.0e-6),
                      "over a group it lands on the last track before it");
            else
                want ((int) p.tracks.size() == tracks + 1 && p.tracks.back().clips.size() == 1 && p.tracks.back().hasInstrument() && track ("Keys").clips.empty(), "below the last track it gets one of its own, with its instrument");
            rig.hand.key ('z', juce::ModifierKeys::commandModifier);
            want (rig.json() == song, "and one Ctrl+Z undoes all of it");
            walker.again();
        }

        // While the song plays.
        rig.engine().play();
        Hand::wait (200);
        rig.hand.drag (placeOf ("Voice", 3.0), placeOf ("Voice", 5.0));
        want (rig.engine().isPlaying() && near (clip().start, 2.0, 0.15), "a clip moves while the song plays (" + juce::String (clip().start) + ")");
        rig.engine().stop();
        walker.again();

        rig.hand.click (placeOf ("Voice", 7.0));
        rig.hand.click (placeOf ("Voice", 3.0));
        want (rig.state().selectedClip == clip().id, "a click selects a clip");
        rig.engine().seek ((juce::int64) (3.0 * rig.engine().getSampleRate()));
        Hand::wait (60);
        rig.hand.key ('s');
        want (track ("Voice").clips.size() == 2 && near (track ("Voice").clips[1].start, 3.0, 0.01), "S cuts it at the playhead");
        rig.hand.key (juce::KeyPress::deleteKey);
        want (track ("Voice").clips.size() == 1, "Delete takes a clip out");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.hand.key ('a', juce::ModifierKeys::commandModifier);
        want (rig.state().selectedClips.size() == 5, "Ctrl+A selects them all (" + juce::String ((int) rig.state().selectedClips.size()) + ")");
        walker.again();
        rig.hand.click (placeOf ("Voice", 3.0));
        rig.hand.key ('c', juce::ModifierKeys::commandModifier);
        rig.engine().seek ((juce::int64) (8.0 * rig.engine().getSampleRate()));
        Hand::wait (60);
        rig.hand.key ('v', juce::ModifierKeys::commandModifier);
        want (track ("Voice").clips.size() == 2 && near (track ("Voice").clips[1].start, 8.0, 0.02), "copying and pasting puts it at the playhead");
        rig.hand.key ('d', juce::ModifierKeys::commandModifier);
        want (track ("Voice").clips.size() == 3, "Ctrl+D duplicates it");
        rig.hand.key ('x', juce::ModifierKeys::commandModifier);
        want (track ("Voice").clips.size() == 2, "Ctrl+X cuts it");
        walker.again();
        rig.hand.doubleClick (placeOf ("Keys", 3.0));
        want (UiProbe::song (view).getDock() == 1, "a double click opens the notes");

        begin ("The ruler", [this] { root (0); });
        auto* ruler = named ("Timeline::Ruler");
        const auto on = [&] (double t, int y) { return ruler->localPointToGlobal (juce::Point<int> (juce::roundToInt (t * rig.state().pixelsPerSecond), y)); };
        rig.hand.drag (on (1.0, 7), on (6.0, 7));
        want (rig.project().loopOn && near (rig.project().loopStart, 1.0, 0.02) && near (rig.project().loopEnd, 6.0, 0.02), "dragging along the top sets the loop");
        rig.hand.click (on (5.0, 48));
        want (near (seconds(), 5.0, 0.3), "a click along the bottom moves the playhead (" + juce::String (seconds()) + ")");
        rig.hand.drag (on (4.0, 23).translated (6, 0), on (7.0, 23).translated (6, 0));
        want (near (rig.project().markers.back().time, 7.0, 0.3), "a marker can be dragged (" + juce::String (rig.project().markers.back().time) + ")");
        rig.hand.doubleClick (on (9.0, 23));
        want (rig.project().markers.size() == 3, "a double click adds a marker");
        const double zoom = rig.state().pixelsPerSecond;
        rig.hand.moveTo (placeOf ("Voice", 3.0));
        rig.hand.hold (juce::ModifierKeys::commandModifier);
        rig.hand.wheel (2);
        rig.hand.letGoOf (juce::ModifierKeys::commandModifier);
        want (rig.state().pixelsPerSecond > zoom * 1.05, "Ctrl and the wheel zooms");

        begin ("Automation", [this] { root (0); rig.state().automationShown = { rig.trackId ("Voice") }; });
        const auto* lane = track ("Voice").automation.data();
        const size_t points = lane->points.size();
        const auto laneAt = [&] (double t, float down) { return placeOf ("Voice", t, 1.0f + down * (float) Timeline::kLaneHeight / (float) Timeline::kTrackHeight); };
        rig.hand.click (laneAt (5.5, 0.6f));
        if (track ("Voice").automation[0].points.size() == points)
            rig.hand.doubleClick (laneAt (5.5, 0.6f));
        want (track ("Voice").automation[0].points.size() == points + 1, "the mouse adds a point");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        want (track ("Voice").automation[0].points.size() == points, "and Ctrl+Z takes it away");

        begin ("Dragging a sound in", [this] { root (0); });
        juce::Component* row = nullptr;
        forEach (view, [&] (juce::Component& c) { if (row == nullptr && c.isShowing() && typeOf (c).contains ("Browser")) row = &c; });
        want (row != nullptr, "the files are listed");
    }

    void notes()
    {
        begin ("Drawing notes", [this] { root (1); select ("Keys", true); });
        auto* roll = named ("NoteEditor::Roll");
        if (! want (roll != nullptr, "the notes are shown"))
            return;
        const auto clipNotes = [this] () -> const std::vector<Note>& { return track ("Keys").clips[0].notes; };
        const auto count = clipNotes().size();
        // An empty spot
        const auto middle = roll->getScreenBounds();
        juce::Point<int> spot;
        for (int x = 80; x < roll->getWidth() - 60 && clipNotes().size() == count; x += 33)
        {
            spot = middle.getTopLeft().translated (x, 26);
            rig.hand.click (spot);
        }
        want (clipNotes().size() == count + 1, "a click draws a note");
        const auto drawn = clipNotes().back();
        rig.hand.drag (spot.translated (0, 0), spot.translated (0, 40));
        want (clipNotes().size() == count + 1 && clipNotes().back().pitch != drawn.pitch, "it can be dragged to another pitch");
        rig.hand.key (juce::KeyPress::upKey);
        rig.hand.key (juce::KeyPress::rightKey);
        want (clipNotes().back().start > drawn.start, "the arrows move it");
        rig.hand.key (juce::KeyPress::deleteKey);
        want (clipNotes().size() == count, "Delete takes it out");
        rig.hand.key ('a', juce::ModifierKeys::commandModifier);
        rig.hand.key ('c', juce::ModifierKeys::commandModifier);
        rig.hand.key ('d', juce::ModifierKeys::commandModifier);
        want (clipNotes().size() > count, "Ctrl+D doubles them");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.hand.key ('q');
        want (clipNotes().size() == count, "Q keeps every note");
    }

    void pitch()
    {
        begin ("Pitch", [this] { UiProbe::show (view, App::echo); select ("Voice", true); });
        auto* sheet = named ("PitchEditor::Sheet");
        if (! want (sheet != nullptr, "the melody is shown"))
            return;
        want (until ([this] { return button ("Correct") != nullptr && button ("Correct")->isEnabled(); }, 15000), "it finds what was sung");
        const auto before = rig.json();
        press ("Correct");
        want (rig.json() != before, "Correct changes it");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        want (rig.json() == before, "and Ctrl+Z puts it back");
        // Somewhere on one of the notes: they light up the pointer's row
        bool moved = false;
        for (int y = 20; y < sheet->getHeight() - 10 && ! moved; y += 9)
        {
            const auto at = sheet->localPointToGlobal (juce::Point<int> (sheet->getWidth() / 3, y));
            rig.hand.drag (at, at.translated (0, 30));
            moved = rig.json() != before;
        }
        want (moved, "a note can be dragged to another pitch");
    }

    void record()
    {
        begin ("Recording", [this] { root (0); select ("Guitar"); });
        rig.hand.key ('t', juce::ModifierKeys::commandModifier);
        const int id = rig.project().tracks.back().id;
        rig.state().select (id, 0);
        Hand::wait (50);
        if (! rig.project().findTrack (id)->armed)
            rig.hand.key ('r', juce::ModifierKeys::shiftModifier);
        want (rig.project().findTrack (id)->armed, "Shift+R arms the track");
        rig.hand.key ('r');
        want (until ([this] { return rig.session().isRecording(); }), "R starts recording");
        Hand::wait (4500);
        want (seconds() > 1.0, "the playhead moves (" + juce::String (seconds()) + ")");
        rig.hand.key (juce::KeyPress::spaceKey);
        want (until ([this] { return ! rig.session().isRecording() && ! rig.session().isLoading(); }), "Space ends it");
        Hand::wait (300);
        const auto& clips = rig.project().findTrack (id)->clips;
        if (want (clips.size() == 1 && clips[0].length > 1.0, "there's a clip as long as the recording"))
        {
            const auto data = rig.session().getAudio (clips[0].file);
            want (data != nullptr && data->buffer.getMagnitude (0, data->buffer.getNumSamples()) > 0.1f, "with the voice in it");
            want (clips[0].file.existsAsFile(), "and it's on the disk");
        }
        want (! rig.engine().isPlaying(), "it's standing still");
        want (rig.session().save().wasOk(), "it can be saved");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        want (rig.project().findTrack (id) == nullptr || rig.project().findTrack (id)->clips.empty(), "Ctrl+Z takes the recording out of the song");
        for (int i = 0; i < 10 && rig.project().tracks.size() > 6; ++i)
            rig.hand.key ('z', juce::ModifierKeys::commandModifier);
    }

    void mastering()
    {
        begin ("Mastering", [this] { root (2); });
        want (rig.state().selectedTrack == Project::kMaster, "the Mix Bus is chosen");
        const auto machine = [this] () -> const DeviceState*
        {
            for (const auto& d : rig.project().masterDevices)
                if (d.type == "root.master")
                    return &d;
            return nullptr;
        };
        auto* page = named ("MasterView");
        if (! want (page != nullptr, "the page is shown"))
            return;
        const auto loud = [this]
        {
            Profiler profiler (rig.engine().getSampleRate());
            juce::String error;
            const auto file = rig.folder.getChildFile ("mastered.wav");
            ExportSettings settings { file, 0.0, rig.project().getLength() };
            const auto mix = buildMix (rig.project(), rig.session().getPool(), rig.engine().getSampleRate());
            const auto result = exportMix (mix, rig.engine().getSampleRate(), settings, [] (double) { return true; });
            file.deleteFile();
            return result;
        };
        const auto listened = [&] { return until ([&] { return button ("Measure", page) != nullptr; }, 60000); };
        for (const auto& [style, target] : { std::pair ("Hip hop", -9.0), std::pair ("Acoustic", -16.0), std::pair ("Podcast", -16.0) })
        {
            press (style, page);
            Hand::wait (100);
            want (listened() && machine() != nullptr, juce::String (style) + " gets there");
            const auto result = loud();
            rig.say ("    " + juce::String (style) + ": " + juce::String (result.loudness, 2) + " LUFS, " + juce::String (result.truePeakDb, 2) + " dB");
            want (near (result.loudness, target, 2.6) && result.truePeakDb < -0.8f, juce::String (style) + " is about as loud as it should be, and under the ceiling (" + juce::String (result.loudness, 1) + " LUFS, " + juce::String (result.truePeakDb, 1) + " dB)");
        }
        if (machine() == nullptr)
            return;
        // The handles in the picture
        juce::Component* body = nullptr;
        const auto handle = [&] (const char* name) { body = nullptr; forEach (*page, [&] (juce::Component& c) { if (c.getTitle() == name && typeOf (c).contains ("Handle")) body = &c; }); return body; };
        if (want (handle ("Body") != nullptr, "the EQ has a handle for the body"))
        {
            auto was = machine()->values;
            const auto at = body->getScreenBounds().getCentre();
            rig.hand.drag (at, at.translated (60, -30));
            want (machine()->values[4] > was[4] && machine()->values[5] > was[5], "dragging it changes how much and where");
            was = machine()->values;
            rig.hand.wheel (2);
            want (std::abs (machine()->values[6] - was[6]) > 0.001f, "the wheel changes how wide it is");
            rig.hand.doubleClick (body->getScreenBounds().getCentre());
            want (near (get (mastering::bodyGain, machine()->values[5]), 0.0, 0.01), "a double click resets it");
        }
        // Another song to compare with
        const auto other = rig.folder.getChildFile ("Somebody else.wav");
        writeWav (other, sine (330.0, 48000.0, 20.0, 0.5f, 2), 48000.0);
        rig.session().setReference (other);
        want (until ([this] { return ! rig.session().isLoading() && rig.session().getReference() != nullptr; }), "another song comes in");
        until ([&] { return button ("The other", page) != nullptr && button ("The other", page)->isEnabled(); });
        Hand::wait (600);
        walker.checkLayout ("Mastering with another song");
        press ("The other", page);
        want (rig.engine().hearReference, "the other song is heard");
        rig.hand.key (juce::KeyPress::spaceKey);
        Hand::wait (500);
        const auto mine = rig.session().getReference();
        want (rig.engine().referencePosition.load() > 1000, "and it plays");
        want (rig.engine().referenceGain.load() < 1.0f, "turned to match the song (" + juce::String (juce::Decibels::gainToDecibels (rig.engine().referenceGain.load()), 1) + " dB)");
        if (auto* wave = named ("MasterView::Wave", page))
        {
            rig.hand.click (wave->getScreenBounds().getCentre());
            want (rig.engine().referencePosition.load() > mine->buffer.getNumSamples() * 2 / 5, "a click on its picture goes there");
        }
        else
            want (false, "its picture is shown");
        press ("Your song", page);
        want (! rig.engine().hearReference, "and back to the song");
        press ("The other", page);
        rig.hand.key ('1');
        want (! rig.engine().hearReference, "leaving the page goes back to the song");
        rig.session().stopTransport();
        rig.session().setReference ({});
        Hand::wait (60);
    }

    void machinesByMouse()
    {
        begin ("Machines by mouse", [this] { UiProbe::show (view, App::kiln); select ("Guitar"); });
        auto* list = findIn<juce::ListBox> (view, [] (juce::ListBox& l) { return l.isShowing(); });
        if (! want (list != nullptr, "the machines are listed"))
            return;
        const auto count = track ("Guitar").devices.size();
        const auto rowAt = list->getScreenBounds().getTopLeft().translated (60, 20);
        rig.hand.doubleClick (rowAt);
        Hand::wait (80);
        want (track ("Guitar").devices.size() == count + 1, "a double click adds a machine");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        juce::Component* rack = named ("Rack::Content");
        if (want (rack != nullptr, "the chain is shown"))
        {
            auto to = rack->getScreenBounds().getIntersection (rack->getParentComponent()->getScreenBounds());
            rig.hand.drag (rowAt, to.getCentre(), Hand::left, 14);
            Hand::wait (120);
            want (track ("Guitar").devices.size() == count + 1, "it can be dragged into the chain");
        }
    }

    void magnets()
    {
        begin ("Separate windows", [this] { UiProbe::putAllBack (view); UiProbe::show (view, App::root); });
        UiProbe::takeAllOut (view);
        Hand::wait (500);
        auto* kiln = UiProbe::apart (view, App::kiln);
        auto* echo = UiProbe::apart (view, App::echo);
        auto* stomp = UiProbe::apart (view, App::stomp);
        if (! want (kiln != nullptr && echo != nullptr && stomp != nullptr, "all three come out"))
            return;
        const auto screen = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
        for (juce::Component* w : { (juce::Component*) rig.window.get(), (juce::Component*) kiln, (juce::Component*) echo, (juce::Component*) stomp })
            want (screen.expanded (2).contains (w->getScreenBounds()), w->getName() + " is on the screen " + w->getScreenBounds().toString());
        want (! rig.window->getScreenBounds().reduced (3).intersects (kiln->getScreenBounds()) && ! kiln->getScreenBounds().reduced (3).intersects (stomp->getScreenBounds()), "none lies over another");
        walker.checkLayout ("Separate windows");
        for (auto* w : { kiln, echo, stomp })
        {
            // Its own bar, by the empty part of it
            const auto from = w->getScreenBounds().getTopLeft().translated (w->getWidth() / 4, 22);
            const auto was = w->getScreenBounds(), before = rig.window->getScreenBounds();
            rig.hand.drag (from, from.translated (-40, 26), Hand::left, 10);
            Hand::wait (150);
            want (w->getScreenBounds() != was || rig.window->getScreenBounds() != before, w->getName() + " can be moved by its bar");
        }
        // The same track is chosen everywhere, and playing works from every window
        select ("Guitar");
        for (auto* w : { kiln, echo, stomp })
        {
            w->toFront (true);
            Hand::wait (150);
            rig.hand.click (w->getScreenBounds().getTopLeft().translated (w->getWidth() / 4, 22));
            rig.hand.key (juce::KeyPress::spaceKey);
            want (until ([this] { return rig.engine().isPlaying(); }, 1000), "Space plays from " + w->getName());
            rig.hand.key (juce::KeyPress::spaceKey);
            want (until ([this] { return ! rig.engine().isPlaying(); }, 1000), "and stops from " + w->getName());
        }
        UiProbe::putAllBack (view);
        Hand::wait (300);
        want (UiProbe::apart (view, App::kiln) == nullptr, "they go back into Root");
    }

    //==========================================================================
    void keys()
    {
        using K = juce::KeyPress;
        constexpr int ctrl = juce::ModifierKeys::commandModifier, shift = juce::ModifierKeys::shiftModifier;
        begin ("Keys", [this] { root (0); select ("Keys"); });
        const auto test = [&] (const juce::String& name, int code, int mods, std::function<bool()> came)
        {
            walker.again();
           #if JUCE_MAC
            Hand::wait (300);       // a program without a bundle, as this one is, loses the front a moment after one of its windows closes
            if (! juce::Process::isForegroundProcess())
            {
                rig.say ("    another program came to the front");
                juce::Process::makeForegroundProcess();
                Hand::wait (500);
            }
           #endif
            rig.hand.key (code, mods);
            Hand::wait (50);
            want (until (came, 800), name);
        };
        auto& engine = rig.engine();
        auto& state = rig.state();
        const auto beat = [&] { return rig.project().secondsPerBeat(); };
        const int tracks = (int) rig.project().tracks.size();
        test ("Space plays", K::spaceKey, 0, [&] { return engine.isPlaying(); });
        rig.hand.key (K::spaceKey);
        want (until ([&] { return ! engine.isPlaying(); }), "Space stops");
        test ("End goes to the end", K::endKey, 0, [&] { return near (seconds(), rig.project().getLength(), 0.05); });
        rig.hand.key (K::homeKey);
        want (until ([&] { return near (seconds(), 0.0, 0.01); }), "Home goes to the start");
        test ("Right goes a beat on", K::rightKey, 0, [&] { return near (seconds(), beat(), 0.02); });
        rig.hand.key (K::leftKey);
        want (until ([&] { return near (seconds(), 0.0, 0.02); }), "Left goes a beat back");
        test ("Shift+Right goes a bar on", K::rightKey, shift, [&] { return near (seconds(), rig.project().secondsPerBar(), 0.02); });
        test ("L loops", 'l', 0, [&] { return rig.project().loopOn; });
        test ("K is the metronome", 'k', 0, [&] { return engine.metronome.load(); });
        test ("A writes automation", 'a', 0, [&] { return rig.session().isWritingAutomation(); });
        test ("M drops a marker", 'm', 0, [&] { return rig.project().markers.size() == 3; });
        test (". goes to the next marker", '.', 0, [&] { return near (seconds(), 4.0, 0.02); });
        rig.hand.key (',');
        want (until ([&] { return near (seconds(), 0.0, 0.02); }), ", goes to the one before");
        test ("Up chooses the track above", K::upKey, 0, [&] { return state.selectedTrack == rig.trackId ("Voice"); });
        test ("Down chooses the track below", K::downKey, 0, [&] { return state.selectedTrack == rig.trackId ("Guitar"); });
        test ("Shift+Up turns it up", K::upKey, shift, [&] { return track ("Keys").gainDb > 0.5f; });
        test ("Shift+Down turns it down", K::downKey, shift, [&] { return track ("Keys").gainDb < -0.5f; });
        test ("Shift+M mutes", 'm', shift, [&] { return track ("Keys").mute; });
        test ("Shift+S solos", 's', shift, [&] { return track ("Keys").solo; });
        test ("Shift+R arms", 'r', shift, [&] { return track ("Keys").armed; });
        test ("Shift+A shows its automation", 'a', shift, [&] { return state.isShowingAutomation (rig.trackId ("Keys")); });
        test ("Ctrl+Right goes to the next machine", K::rightKey, ctrl, [&] { return state.featured != 0; });
        test ("Ctrl+Shift+D duplicates the track", 'd', ctrl | shift, [&] { return (int) rig.project().tracks.size() == tracks + 1; });
        test ("Ctrl+Delete deletes the track", K::deleteKey, ctrl, [&] { return (int) rig.project().tracks.size() == tracks - 1; });
        test ("Ctrl+T adds a track", 't', ctrl, [&] { return (int) rig.project().tracks.size() == tracks + 1; });
        test ("Ctrl+G adds a group", 'g', ctrl, [&] { return (int) rig.project().tracks.size() == tracks + 1 && rig.project().tracks.back().isGroup; });
        test ("Ctrl+R asks for a name", 'r', ctrl, [&] { return juce::Component::getNumCurrentlyModalComponents() > 0; });
        Hand::wait (400);
        rig.hand.key ('a', ctrl);
        rig.hand.type ("lead");
        {
            auto* on = juce::Component::getCurrentlyFocusedComponent();
            rig.say ("    typing goes to " + (on != nullptr ? nameOf (*on) : juce::String ("nothing")) + ", " + juce::String (juce::Component::getNumCurrentlyModalComponents()));
        }
        rig.hand.key (K::returnKey);
        want (until ([&] { return rig.trackId ("lead") != 0; }, 1000), "and takes it");
        for (const auto& [code, app, name] : { std::tuple (K::F6Key, App::kiln, "F6 is Kiln"), std::tuple (K::F7Key, App::echo, "F7 is Echo"), std::tuple (K::F8Key, App::stomp, "F8 is Stomp") })
        {
            Hand::wait (300);
            {
                auto* on = juce::Component::getCurrentlyFocusedComponent();
                rig.say ("    keys go to " + (on != nullptr ? nameOf (*on) : juce::String ("nothing")) + (rig.window->isActiveWindow() ? ", active" : ", not active") + ", modal " + juce::String (juce::Component::getNumCurrentlyModalComponents()));
            }
            test (name, code, 0, [&, a = app] { return UiProbe::page (view, a).isShowing(); });
            rig.hand.key (K::F5Key);
            want (until ([&] { return UiProbe::song (view).isShowing(); }), "F5 is Root");
            test (juce::String (name) + " in a window with Shift", code, shift, [&, a = app] { return UiProbe::apart (view, a) != nullptr; });
            Hand::wait (300);
            rig.hand.key ('w', ctrl);
            want (until ([&, a = app] { return UiProbe::apart (view, a) == nullptr; }), "and Ctrl+W puts it back");
            UiProbe::putAllBack (view);
        }
        test ("F9 takes them all out", K::F9Key, 0, [&] { return UiProbe::apart (view, App::kiln) != nullptr && UiProbe::apart (view, App::stomp) != nullptr; });
        Hand::wait (300);
        rig.hand.key (K::F9Key);
        want (until ([&] { return UiProbe::apart (view, App::kiln) == nullptr; }), "and F9 brings them back");
        for (const auto& [key, dock, name] : { std::tuple ('1', 0, "1 is the mixer"), std::tuple ('2', 1, "2 is the notes"), std::tuple ('6', 2, "6 is mastering") })
        {
            root (key == '1' ? 1 : 0);
            rig.hand.key (key);
            want (until ([&, d = dock] { return UiProbe::song (view).getDock() == d; }), name);
        }
        test ("3 is Kiln", '3', 0, [&] { return UiProbe::page (view, App::kiln).isShowing(); });
        test ("4 is Echo", '4', 0, [&] { return UiProbe::page (view, App::echo).isShowing(); });
        test ("5 is Stomp", '5', 0, [&] { return UiProbe::page (view, App::stomp).isShowing(); });
        const auto before = view.getWidth();
        juce::ignoreUnused (before);
        test ("Ctrl+B hides the side bar", 'b', ctrl, [&] { return named ("Sidebar") == nullptr; });
        rig.hand.key ('b', ctrl);
        want (until ([&] { return named ("Sidebar") != nullptr; }), "and brings it back");
        constexpr int realCtrl = juce::ModifierKeys::ctrlModifier;     // Cmd+M belongs to the system on a Mac
        test ("Ctrl+M hides the mixer", 'm', realCtrl, [&] { return named ("Mixer") == nullptr; });
        rig.hand.key ('m', realCtrl);
        want (until ([&] { return named ("Mixer") != nullptr; }), "and brings it back");
        test ("F1 shows the keys", K::F1Key, 0, [&] { return juce::Component::getNumCurrentlyModalComponents() > 0; });
        test ("Ctrl+P is Settings", 'p', ctrl, [&] { return juce::Component::getNumCurrentlyModalComponents() > 0; });
        test ("Ctrl+E is Export", 'e', ctrl, [&] { return juce::Component::getNumCurrentlyModalComponents() > 0; });
        test ("F10 is the menu", K::F10Key, 0, [&] { return ! walker.menus().empty(); });
        test ("Ctrl+F finds a machine", 'f', ctrl, [&] { return dynamic_cast<juce::TextEditor*> (juce::Component::getCurrentlyFocusedComponent()) != nullptr; });
        const auto size = rig.window->getBounds();
       #if JUCE_MAC
        const int fill = 'f', fillWith = ctrl | realCtrl;           // F11 is the system's there
       #else
        const int fill = K::F11Key, fillWith = 0;
       #endif
        test ("F11 fills the screen", fill, fillWith, [&] { return rig.window->getWidth() > size.getWidth(); });
       #if JUCE_MAC
        Hand::wait (2500);      // it takes a moment, and listens to nothing until then
       #endif
        rig.hand.key (fill, fillWith);
        want (until ([&] { return rig.window->getBounds() == size; }), "and goes back");
       #if JUCE_MAC
        Hand::wait (2500);      // the same on the way back
       #endif
        test ("+ zooms in", '=', 0, [&] { return state.pixelsPerSecond > 65.0; });
        test ("- zooms out", '-', 0, [&] { return state.pixelsPerSecond < 55.0; });
        test ("F shows the whole song", 'f', 0, [&] { return std::abs (state.pixelsPerSecond - 60.0) > 1.0; });
        walker.again();
        rig.hand.key ('t', ctrl);
        rig.hand.key ('z', ctrl);
        want ((int) rig.project().tracks.size() == tracks, "Ctrl+Z undoes");
        rig.hand.key ('y', ctrl);
        want ((int) rig.project().tracks.size() == tracks + 1, "Ctrl+Y does it again");
        rig.hand.key ('s', ctrl);
        want (until ([&] { return ! rig.session().hasUnsavedChanges(); }), "Ctrl+S saves");

        // Round every control on every page with Tab. Each can be turned or pressed.
        for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
        {
            begin ("Tab in " + juce::String (lookOf (app).name), [&, app] { root (0); UiProbe::show (view, app); select ("Voice", app != App::stomp); });
            std::set<juce::Component*> seen;
            for (int i = 0; i < 120; ++i)
            {
                rig.hand.key (K::tabKey);
                auto* now = view.controls.getChosen();
                if (now == nullptr || ! seen.insert (now).second)
                    break;
                if (auto* slider = dynamic_cast<juce::Slider*> (now); slider != nullptr && slider->isEnabled())
                {
                    const double was = slider->getValue();
                    rig.hand.key (was < (slider->getMinimum() + slider->getMaximum()) * 0.5 ? K::upKey : K::downKey);
                    want (std::abs (slider->getValue() - was) > 1.0e-9, "arrows turn " + nameOf (*slider));
                }
            }
            want (seen.size() > 15, "Tab goes round the controls (" + juce::String ((int) seen.size()) + ")");
            rig.hand.key (K::escapeKey);
            want (view.controls.getChosen() == nullptr, "Esc lets go");
        }

        // Playing
        begin ("Playing from the keyboard", [this] { root (0); });
        for (const auto* name : { "Keys", "Drums" })
        {
            select (name);
            rig.hand.key (K::F2Key);
            want (state.typeToPlay, "F2 starts playing");
            PretendDevice::loudest = 0.0f;
            const juce::String letters = juce::String (name) == "Drums" ? "1234qwerasdfzxcv" : "awsedftgyhujkolp;'1234567";
            for (const auto letter : letters)
            {
                rig.hand.keyDown ((int) letter);
                want (until ([&] { return state.typed.any(); }, 300), juce::String (name) + ": " + juce::String::charToString (letter) + " plays");
                Hand::wait (20);
                rig.hand.keyUp ((int) letter);
                want (until ([&] { return state.typed.none(); }, 300), juce::String (name) + ": " + juce::String::charToString (letter) + " lets go");
            }
            want (PretendDevice::loudest > 0.01f, juce::String (name) + " is heard");
            const auto first = (int) letters[0];
            rig.hand.keyDown (first);
            want (until ([&] { return state.typed.any(); }, 300), juce::String (name) + ": a held key plays");
            rig.hand.hold (shift);
            Hand::wait (60);
            want (state.typed.any(), juce::String (name) + ": and plays on when Shift comes in");
            rig.hand.letGoOf (shift);
            Hand::wait (60);
            want (state.typed.any(), juce::String (name) + ": and when it goes");
            rig.hand.keyUp (first);
            want (until ([&] { return state.typed.none(); }, 300), juce::String (name) + ": and stops when it's let go");
            if (juce::String (name) == "Keys")
            {
                const int octave = state.playOctave;
                rig.hand.key ('x');
                want (state.playOctave == octave + 1, "X goes an octave up");
                rig.hand.key ('z');
                want (state.playOctave == octave, "Z goes an octave down");
                const float touch = state.touch;
                rig.hand.key ('v');
                want (state.touch > touch, "V plays harder");
                rig.hand.key ('c');
                want (near (state.touch, touch, 0.001), "C plays softer");
                rig.hand.key ('b');
                want (state.ring, "B holds");
                rig.hand.key ('a');
                want (state.typed.any(), "and notes ring on");
                rig.hand.key ('b');
                want (until ([&] { return state.typed.none(); }, 300), "until it's turned off");
            }
            rig.hand.key (K::F2Key);
            want (! state.typeToPlay, "F2 goes back to shortcuts");
        }
    }

    //==========================================================================
    /** Every machine there is, on a playing track, with every knob turned. */
    void machines (const juce::String& module)
    {
        begin ("Machines", [this] { UiProbe::putAllBack (view); UiProbe::show (view, App::kiln); select ("Keys"); });
        int tried = 0, turned = 0;
        rig.session().adjust ([] (Project& p) { p.loopOn = true; p.loopStart = 0.0; p.loopEnd = 8.0; });
        for (const auto& info : deviceCatalogue())
        {
            if (info.plugin || (module.isNotEmpty() && info.module != module) || info.goesOutside)
                continue;
            ++tried;
            const int id = rig.trackId ("Keys");
            int device = 0;
            rig.session().edit ([&] (Project& p)
            {
                p.findTrack (id)->devices.clear();
                device = p.addDevice (id, info.id);
                if (info.kind == DeviceKind::notes || info.kind == DeviceKind::effect)
                    p.addDevice (id, "kiln.westfold");
            });
            rig.state().select (id, 0);
            rig.state().featured = device;
            UiProbe::show (view, info.module == "stomp" ? App::stomp : App::kiln);
            rig.state().sendChangeMessage();
            if (! rig.engine().isPlaying())
                rig.engine().play();
            Hand::wait (90);
            const auto find = [&] { const auto* d = rig.project().findDeviceState (device); return d; };
            if (! want (find() != nullptr, info.name + " goes on a track"))
                continue;
            walker.checkLayout (info.name);
            juce::Component* panel = nullptr;
            for (auto* top : desktopWindows())
                forEach (*top, [&] (juce::Component& c)
                {
                    if (typeOf (c) != "DevicePanel" || ! c.isShowing() || ! c.getName().equalsIgnoreCase (info.name))
                        return;
                    if (panel == nullptr || c.getWidth() * c.getHeight() > panel->getWidth() * panel->getHeight())
                        panel = &c;
                });
            if (! want (panel != nullptr, info.name + " is shown"))
                continue;
            std::vector<juce::Component::SafePointer<juce::Slider>> knobs;
            forEach (*panel, [&] (juce::Component& c) { if (auto* s = dynamic_cast<juce::Slider*> (&c); s != nullptr && s->isShowing() && s->isEnabled()) knobs.push_back (s); });
            want ((int) knobs.size() >= juce::jmin ((int) info.params.size(), 1), info.name + " shows its knobs (" + juce::String ((int) knobs.size()) + " of " + juce::String ((int) info.params.size()) + ")");
            for (auto& knob : knobs)
            {
                if (knob == nullptr)
                    continue;
                const auto what = nameOf (*knob);
                const auto at = walker.placeOn (*knob);
                if (! at)
                {
                    want (false, info.name + ": can't be reached: " + what);
                    continue;
                }
                const double was = knob->getValue();
                const auto before = rig.json();
                rig.hand.drag (*at, at->translated (0, was > (knob->getMinimum() + knob->getMaximum()) * 0.5 ? 55 : -55), Hand::left, 3);
                ++turned;
                rig.expect (knob != nullptr && std::abs (knob->getValue() - was) > 1.0e-9 && rig.json() != before, info.name + ": doesn't turn: " + what);
            }
            want (! PretendDevice::bad.exchange (false), info.name + " only makes numbers");
            const float loud = PretendDevice::loudest.exchange (0.0f);
            if (loud < 1.0e-4f)
                rig.say ("    " + info.name + " is silent");
            if (loud > 8.0f)
                rig.say ("    " + info.name + " is loud: " + juce::String (juce::Decibels::gainToDecibels (loud), 1) + " dB");
        }
        rig.session().stopTransport();
        std::cout << "  Tried " << tried << " machines and turned " << turned << " knobs" << std::endl;
    }

    /** Every page at every size a window can have. */
    void sizes()
    {
        const auto screen = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()->userArea;
        for (const auto& [width, height] : { std::pair (1160, 700), std::pair (1280, 720), std::pair (1366, 768), std::pair (1480, 880), std::pair (1600, 1000), std::pair (1920, 1040) })
        {
            if (width > screen.getWidth() || height > screen.getHeight())
                continue;
            for (int page = 0; page < 8; ++page)
            {
                static constexpr const char* kNames[] = { "Root, mixer", "Root, notes", "Root, mastering", "Root, no mixer", "Kiln", "Echo", "Stomp", "Root, no side bar" };
                begin (juce::String (kNames[page]) + " at " + juce::String (width) + " x " + juce::String (height), [&]
                {
                    root (page < 3 ? page : 0);
                    rig.window->setBounds (screen.getX(), screen.getY(), width, height);
                    if (page >= 4 && page < 7)
                        UiProbe::show (view, (App) (page - 3));
                    select (page == 1 ? "Keys" : page == 6 ? "Guitar" : page == 2 ? "master" : "Voice", true);
                });
                Hand::wait (60);
                walker.checkLayout (job);
                want (rig.window->getWidth() == width && rig.window->getHeight() == height, "the window takes that size");
            }
        }
        for (const auto app : { App::kiln, App::echo, App::stomp })
        {
            begin (juce::String (lookOf (app).name) + " in its smallest window", [&, app] { root (0); UiProbe::takeOut (view, app); select (app == App::stomp ? "Guitar" : "Voice", true); });
            if (auto* w = UiProbe::apart (view, app))
            {
                // Not by its edge: Windows keeps this thread to itself while an edge is held, so the hand could never let go.
                w->setSize (w->getSmallest().x, w->getSmallest().y);
                Hand::wait (150);
                want (w->getWidth() >= w->getSmallest().x && w->getHeight() >= w->getSmallest().y, "it doesn't get too small " + w->getBounds().toString());
                want (w->program->getWidth() >= ProgramView::kSmallestWidth && w->program->getHeight() >= ProgramView::kSmallestHeight, "what's in it is drawn smaller instead " + w->program->getBounds().toString());
                walker.checkLayout (job);
            }
        }
    }

private:
    Rig& rig;
    Walker& walker;
    MainView& view;
    juce::String job;
};

} // namespace root

//==============================================================================
using namespace root;

namespace
{
/** A picture of the whole screen, if pictures are wanted. */
void takePicture (const juce::String& name)
{
    if (const auto shots = juce::SystemStats::getEnvironmentVariable ("ROOT_UI_SHOTS", {}); shots.isNotEmpty())
       #if JUCE_LINUX
        juce::ignoreUnused (std::system (("import -window root '" + shots + "/" + name + ".png'").toRawUTF8()));
       #else
        juce::ignoreUnused (name);
       #endif
}

juce::Component* findNamed (juce::Component& in, const juce::String& name)
{
    juce::Component* found = nullptr;
    forEach (in, [&] (juce::Component& c)
    {
        const auto* button = dynamic_cast<juce::Button*> (&c);
        if (found == nullptr && c.isShowing() && (c.getName() == name || c.getTitle() == name || (button != nullptr && button->getButtonText() == name)))
            found = &c;
    });
    return found;
}

bool waitFor (const std::function<bool()>& done, int most = 4000)
{
    for (int i = 0; i < most / 20 && ! done(); ++i)
        Hand::wait (20);
    return done();
}

/** Saving a beat as a template, listening, starting songs from it, taking parts, changing and putting back, all with the mouse. */
juce::Component* findIn (juce::Component* window, const juce::String& name)    { return window != nullptr ? findNamed (*window, name) : nullptr; }

void tryTemplates (Rig& rig)
{
    rig.comeToFront();
    auto& view = rig.view();
    using K = juce::KeyPress;
    const auto top = [] { return juce::Component::getCurrentlyModalComponent(); };
    const auto press = [&] (const juce::String& name)
    {
        auto* window = top();
        auto* c = window != nullptr ? findNamed (*window, name) : nullptr;
        if (! rig.expect (c != nullptr, "There's a " + name + " in the window"))
            return false;
        rig.hand.click (c->getScreenBounds().getCentre());
        Hand::wait (150);
        return true;
    };
    const auto closed = [&] { return waitFor ([&] { return top() == nullptr; }); };
    UiProbe::putAllBack (view);
    UiProbe::show (view, App::root);
    const int beats = (int) rig.project().findTrack (rig.trackId ("Drums"))->clips[0].notes.size();
    rig.expect (beats == 16, "The song has a beat");

    // Save it. Voice has a recording and no instrument, so it's left out by itself; the beat isn't.
    UiProbe::saveAsTemplate (view);
    rig.expect (waitFor ([] { return dynamic_cast<juce::TextEditor*> (juce::Component::getCurrentlyFocusedComponent()) != nullptr; }), "The name can be typed straight away");
    Hand::wait (100);
    takePicture ("save template");
    rig.hand.key ('a', juce::ModifierKeys::commandModifier);
    rig.hand.type ("night shift");
    Hand::wait (200);
    press ("Save template");
    rig.expect (closed(), "The save window closes");
    Hand::wait (600);    // the window manager needs a moment to hand the keyboard back
    const auto folder = UiProbe::launcher (view).getTemplatesFolder();
    rig.expect (Templates::getFileFor (folder, "night shift").existsAsFile(), "The template is there");

    // Start a song from it, twice. The beat is there both times.
    for (int turn = 0; turn < 2; ++turn)
    {
        rig.hand.key (K::F3Key);
        rig.expect (waitFor ([&] { return top() != nullptr; }), "F3 opens the templates");
        Hand::wait (300);
        if (auto* search = findIn (top(), "Search the templates"))
            rig.hand.click (search->getScreenBounds().getCentre());
        rig.hand.type ("night");
        Hand::wait (300);
        takePicture ("templates own");
        if (turn == 0)
        {
            press ("Listen");
            rig.expect (waitFor ([&] { return rig.engine().isPreviewing(); }, 20000), "Listen plays it");
            Hand::wait (400);
            rig.expect (PretendDevice::loudest.load() > 0.01f, "and it can be heard");
        }
        press ("Start a new song");
        rig.expect (waitFor ([&] { return dynamic_cast<juce::AlertWindow*> (top()) != nullptr; }), "It asks for a name");
        rig.expect (! rig.engine().isPreviewing(), "and what was playing has stopped");
        rig.hand.type ("song " + juce::String (turn + 1));
        rig.hand.key (K::returnKey);
        Hand::wait (400);
        if (auto* save = top() != nullptr ? findNamed (*top(), "Don't save") : nullptr)
        {
            rig.hand.click (save->getScreenBounds().getCentre());
            Hand::wait (300);
        }
        rig.expect (waitFor ([&] { return rig.project().name == "song " + juce::String (turn + 1); }), "The new song is open");
        const auto* drums = rig.project().findTrack (rig.trackId ("Drums"));
        const auto* voice = rig.project().findTrack (rig.trackId ("Voice"));
        rig.expect (drums != nullptr && drums->clips.size() == 1 && (int) drums->clips[0].notes.size() == beats, "The beat came along");
        rig.expect (voice != nullptr && voice->clips.empty() && rig.project().tracks[0].armed, "The voice's track is empty, and the first empty track is ready to record");
        // What's done to the song mustn't reach the template.
        rig.session().edit ([&] (Project& p) { p.findTrack (rig.trackId ("Drums"))->clips.clear(); });
        rig.session().save();
    }

    // One that comes with Root: take its drums into this song.
    rig.hand.key (K::F3Key);
    waitFor ([&] { return top() != nullptr; });
    Hand::wait (300);
    takePicture ("templates");
    if (auto* search = findIn (top(), "Search the templates"))
        rig.hand.click (search->getScreenBounds().getCentre());
    rig.hand.type (Templates::getBuiltIn()[3].name);
    Hand::wait (300);
    press ("Tick none");
    press ("Drums");
    takePicture ("templates drums");
    const auto before = rig.json();
    const double tempo = rig.project().bpm;
    press ("Add to this song");
    rig.expect (closed(), "The window closes");
    rig.expect (waitFor ([&] { return rig.json() != before; }), "The drums are in the song");
    rig.expect (std::abs (rig.project().bpm - tempo) < 1.0e-9, "The song kept its tempo");
    Hand::wait (300);
    takePicture ("drums added");
    rig.hand.key ('z', juce::ModifierKeys::commandModifier);
    rig.expect (waitFor ([&] { return rig.json() == before; }), "One undo takes them out again");

    // Change one that comes with Root, and put it back.
    const auto name = Templates::getBuiltIn()[5].name;
    const auto find = [&]
    {
        rig.hand.key (K::F3Key);
        waitFor ([&] { return top() != nullptr; });
        Hand::wait (200);
        if (auto* search = findIn (top(), "Search the templates"))
            rig.hand.click (search->getScreenBounds().getCentre());
        rig.hand.type (name);
        Hand::wait (300);
    };
    find();
    press ("Edit");
    Hand::wait (300);
    if (auto* save = top() != nullptr ? findNamed (*top(), "Don't save") : nullptr)
        rig.hand.click (save->getScreenBounds().getCentre());
    rig.expect (waitFor ([&] { return rig.session().isTemplate() && rig.project().name == name; }), "Edit opens the template itself");
    Hand::wait (300);
    takePicture ("editing a template");
    rig.session().edit ([] (Project& p) { p.bpm = 99.0; });
    rig.hand.key ('s', juce::ModifierKeys::commandModifier);
    Hand::wait (300);
    const auto isChanged = [&]
    {
        for (const auto& t : Templates::getAll (folder))
            if (t.name == name)
                return t.isChanged() && std::abs (t.bpm - 99.0) < 1.0e-6;
        return false;
    };
    rig.expect (isChanged(), "Saving changes the template");

    // Auto mix is tucked away: only the Mix Bus's own menu has it, and three keys at once.
    int offers = 0;
    juce::Point<int> bus;
    std::vector<juce::Point<int>> strips;
    forEach (view, [&] (juce::Component& c) { if (typeOf (c).contains ("ChannelStrip") && c.isShowing()) strips.push_back (c.getScreenBounds().getTopLeft() + juce::Point<int> (8, 14)); });
    for (const auto at : strips)
    {
        rig.hand.click (at, Hand::right);
        Hand::wait (150);
        for (int i = 0; i < juce::Desktop::getInstance().getNumComponents(); ++i)
            forEach (*juce::Desktop::getInstance().getComponent (i), [&] (juce::Component& c)
            {
                if (auto* handler = c.getAccessibilityHandler(); handler != nullptr && handler->getRole() == juce::AccessibilityRole::menuItem && handler->getTitle().startsWith ("Auto mix"))
                {
                    ++offers;
                    bus = c.getScreenBounds().getCentre();
                }
            });
        if (offers == 1 && bus != juce::Point<int>())
        {
            takePicture ("auto mix menu");
            break;
        }
        rig.hand.key (K::escapeKey);
        Hand::wait (80);
    }
    const auto unmixed = rig.json();
    if (rig.expect (offers == 1, "The Mix Bus's menu has Auto mix"))
    {
        Hand::wait (500);    // a menu ignores clicks in its first moments
        rig.hand.click (bus);
        rig.expect (waitFor ([&] { return UiProbe::exporting (view); }), "It starts listening");
        Hand::wait (700);
        takePicture ("auto mix");
        rig.expect (waitFor ([&] { return ! UiProbe::exporting (view); }, 180000), "Auto mix gets done");
        rig.expect (rig.json() != unmixed, "It mixed the song");
        rig.say ("    " + UiProbe::message (view));
        Hand::wait (300);
        takePicture ("auto mixed");
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.expect (waitFor ([&] { return rig.json() == unmixed; }), "One undo puts the mix back");
    }
    rig.hand.key ('m', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier);
    rig.expect (waitFor ([&] { return UiProbe::exporting (view); }), "Ctrl+Shift+M starts it too");
    if (auto* cancel = findNamed (view, "Cancel"))
        rig.hand.click (cancel->getScreenBounds().getCentre());
    rig.expect (waitFor ([&] { return ! UiProbe::exporting (view); }, 20000), "Cancel stops it");
    rig.expect (rig.json() == unmixed, "and nothing has changed");
    UiProbe::close (view);
    Hand::wait (300);
    takePicture ("launcher");
    if (auto* start = findNamed (view, "Start from a template"))
        rig.hand.click (start->getScreenBounds().getCentre());
    rig.expect (waitFor ([&] { return top() != nullptr; }), "The first screen opens the templates too");
    Hand::wait (300);
    takePicture ("templates on the first screen");
    rig.expect (findIn (top(), "Add to this song") == nullptr, "Without a song there's nothing to add to");
    if (auto* search = findIn (top(), "Search the templates"))
        rig.hand.click (search->getScreenBounds().getCentre());
    rig.hand.type (name);
    Hand::wait (300);
    press ("More");
    rig.hand.key (K::downKey);
    rig.hand.key (K::returnKey);
    rig.expect (waitFor ([&] { return ! isChanged(); }), "Put back the original brings it back");
    if (auto* search = findIn (top(), "Search the templates"))
        rig.hand.click (search->getScreenBounds().getCentre());
    rig.hand.key (K::escapeKey);
    rig.expect (closed(), "Escape closes the templates, also from the search box");
    Hand::wait (300);
    rig.hand.key (K::F3Key);
    rig.expect (waitFor ([&] { return top() != nullptr; }), "The keys work on the first screen right after a window closes");
    rig.hand.key (K::escapeKey);
    closed();
}

/** The guide: it comes by itself the first time, walks through, and has something to say about every control there is. */
/** What Soul sends lands in the open song by itself, or in a new one, and never twice. */
void tryInbox (Rig& rig)
{
    rig.comeToFront();
    auto& view = rig.view();
    UiProbe::putAllBack (view);
    UiProbe::show (view, App::root);
    const auto inbox = rig.folder.getChildFile ("Inbox");
    const auto post = [&] (const juce::String& id, bool inSong = false)
    {
        const auto its = inbox.getChildFile (id + ".part");
        its.createDirectory();
        writeWav (its.getChildFile ("take.wav"), sine (330.0, 48000.0, 3.0), 48000.0);
        writeWav (its.getChildFile ("beat.wav"), sine (110.0, 48000.0, 4.0), 48000.0);
        its.getChildFile ("send.json").replaceWithText (R"({"version":1,"id":")" + id + R"(","inSong":)" + (inSong ? "true" : "false") + R"(,"from":"Soul","name":"Beat Room jam","bpm":92,"key":"A minor","parts":[{"file":"take.wav","name":"Soul take","start":0.5,"kind":"vocals"},{"file":"beat.wav","name":"Soul beat","start":0}]})");
        its.moveFileTo (inbox.getChildFile (id));
        return inbox.getChildFile (id);
    };
    const auto before = rig.json();
    const int tracks = (int) rig.project().tracks.size();
    view.takeFrom (inbox);
    auto sent = post ("one");
    rig.expect (waitFor ([&] { return (int) rig.project().tracks.size() == tracks + 2; }), "What Soul sends lands in the open song");
    rig.expect (waitFor ([&] { return ! sent.exists(); }), "and the inbox is empty again");
    Hand::wait (400);
    takePicture ("from Soul");
    rig.say ("    " + UiProbe::message (view));
    rig.hand.key ('z', juce::ModifierKeys::commandModifier);
    rig.expect (waitFor ([&] { return rig.json() == before; }), "One undo takes it out again");
    sent = post ("one");
    rig.expect (waitFor ([&] { return ! sent.exists(); }) && rig.json() == before, "The same one doesn't come in twice");

    // The playhead is in bar 3 now: a jam begins there, and a take sung to this song goes where it was sung.
    const auto comesInAt = [&] (const juce::String& id, bool inSong, double start, const char* what)
    {
        rig.engine().seek ((juce::int64) (5.0 * rig.engine().getSampleRate()));
        Hand::wait (200);
        post (id, inSong);
        rig.expect (waitFor ([&] { return (int) rig.project().tracks.size() == tracks + 2; }) && std::abs (rig.project().tracks[(size_t) tracks].clips[0].start - start) < 1.0e-6, what);
        rig.say ("    " + UiProbe::message (view));
        rig.hand.key ('z', juce::ModifierKeys::commandModifier);
        rig.expect (waitFor ([&] { return rig.json() == before; }), "and undo takes it out");
    };
    const double bar = rig.project().secondsPerBar();
    comesInAt ("jam", false, std::floor (5.0 / bar) * bar + 0.5, "A jam begins at the playhead's bar");
    comesInAt ("sung", true, 0.5, "A take sung to the song keeps its place");
    rig.session().save();
    UiProbe::close (view);
    Hand::wait (300);
    sent = post ("two");
    rig.expect (waitFor ([&] { return view.isProjectOpen() && rig.project().name.startsWith ("Beat Room jam"); }), "Without a song open it starts one");
    rig.expect (rig.project().tracks.size() == 2 && std::abs (rig.project().bpm - 92.0) < 1.0e-9 && rig.project().key == 9, "with its tracks, tempo and key");
    Hand::wait (500);
    takePicture ("new song from Soul");
    view.takeFrom ({});
}

void tryGuide (Rig& rig, const juce::File& song)
{
    rig.comeToFront();
    auto& view = rig.view();
    using K = juce::KeyPress;
    UiProbe::close (view);
    rig.settings.setValue ("guideSeen", "");
    rig.settings.setValue ("guide", true);
    Guide::setOn (true);
    rig.expect (waitFor ([&] { return view.guide.isWalking(); }), "The guide starts by itself on the first screen");
    Hand::wait (300);
    takePicture ("guide 1");
    const auto pressIn = [&] (const char* name)
    {
        auto* c = findNamed (view.guide, name);
        if (rig.expect (c != nullptr, juce::String ("The guide has a ") + name))
            rig.hand.click (c->getScreenBounds().getCentre());
        Hand::wait (200);
    };
    pressIn ("Next");
    takePicture ("guide 2");
    pressIn ("Next");
    pressIn ("Next");
    pressIn ("Done");
    rig.expect (! view.guide.isWalking(), "Done ends it");
    Hand::wait (600);
    rig.expect (! view.guide.isWalking(), "It doesn't come back by itself");
    view.openProject (song);
    rig.expect (waitFor ([&] { return view.guide.isWalking(); }), "A song has a walk of its own, the first time");
    for (int i = 1; i <= 6; ++i)
    {
        Hand::wait (250);
        takePicture ("guide song " + juce::String (i));
        rig.hand.key (K::returnKey);
    }
    rig.expect (waitFor ([&] { return ! view.guide.isWalking(); }), "Enter goes through it");
    for (const auto app : { App::kiln, App::echo, App::stomp })
    {
        UiProbe::show (view, app);
        rig.expect (waitFor ([&] { return view.guide.isWalking(); }), juce::String (lookOf (app).name) + " has one too");
        Hand::wait (250);
        takePicture (juce::String ("guide ") + lookOf (app).name);
        rig.hand.key (K::escapeKey);
        rig.expect (waitFor ([&] { return ! view.guide.isWalking(); }), "Escape leaves it");
    }

    // Every control on every screen, one by one: what would it say?
    juce::StringArray silent;
    int spoken = 0;
    const auto look = [&] (const juce::String& screen)
    {
        Hand::wait (200);
        forEach (view, [&] (juce::Component& c)
        {
            if (! c.isShowing() || c.getWidth() < 6 || c.getHeight() < 6 || &c == &view || view.guide.isParentOf (&c) || &c == &view.guide || dynamic_cast<juce::TooltipWindow*> (&c) != nullptr)
                return;
            bool takes = false, under = false;
            c.getInterceptsMouseClicks (takes, under);
            if (! takes)
                return;
            // What only holds other things, and what everybody knows how to use, may keep quiet.
            for (const char* quiet : { "TitleBar", "TransportBar", "Sidebar", "SongPage", "KilnPage", "EchoPage", "StompPage", "Timeline", "Mixer", "NoteEditor", "MasterView", "PitchEditor", "Rack", "Rack::Content", "Component", "Switch", "ScrollBar" })
                if (typeOf (c) == quiet)
                    return;
            const auto words = Guide::explain (c, view);
            if ((words.name + words.text).isNotEmpty())
                ++spoken;
            else
            {
                juce::String path;
                for (auto* p = &c; p != nullptr && p != &view; p = p->getParentComponent())
                    path = typeOf (*p) + (path.isEmpty() ? "" : " > ") + path;
                silent.addIfNotAlreadyThere (screen + ": " + path + " \"" + nameOf (c) + "\"");
            }
        });
    };
    UiProbe::show (view, App::root);
    for (int dock = 0; dock < 3; ++dock)
    {
        UiProbe::song (view).showDock (dock);
        look ("Root " + juce::String (dock));
    }
    UiProbe::song (view).showDock (0);
    for (const auto app : { App::kiln, App::echo, App::stomp })
    {
        UiProbe::show (view, app);
        look (lookOf (app).name);
    }
    for (const auto& line : silent)
        std::cout << "  nothing to say: " << line << std::endl;
    rig.expect (silent.isEmpty(), "The guide has something to say about everything");
    std::cout << "  The guide explains " << spoken << " controls" << std::endl;

    // Pointing at something lights it up.
    UiProbe::show (view, App::root);
    Hand::wait (200);
    if (auto* loop = findNamed (view, "Export"))
        rig.hand.moveTo (loop->getScreenBounds().getCentre());
    Hand::wait (400);
    takePicture ("guide points");
    rig.hand.key (K::F4Key);
    rig.expect (waitFor ([] { return ! Guide::isOn(); }), "F4 turns it off");
    Hand::wait (200);
    rig.expect (! view.guide.isVisible(), "and it's gone");

    // Help
    rig.hand.key (K::F1Key, juce::ModifierKeys::shiftModifier);
    auto* search = &UiProbe::help (view);
    rig.expect (waitFor ([&] { return search->isShowing(); }), "Shift+F1 opens Help");
    Hand::wait (300);
    takePicture ("help");
    rig.hand.click (search->getSearch()->getScreenBounds().getCentre());
    rig.hand.type ("latency");
    Hand::wait (300);
    takePicture ("help search");
    rig.hand.key (K::escapeKey);
    rig.expect (waitFor ([&] { return ! search->isShowing(); }), "Escape closes Help from its search box");
    rig.hand.key (K::F1Key, juce::ModifierKeys::shiftModifier);
    rig.expect (waitFor ([&] { return search->isShowing(); }), "and the keys work right away");
    if (auto* echo = findNamed (view, "Echo"))
        rig.hand.click (echo->getScreenBounds().getCentre());
    rig.expect (waitFor ([&] { return ! search->isShowing() && view.getApp() == App::echo; }), "A program in the side bar takes its place");
    if (auto* its = findNamed (view, "Help"))
        rig.hand.click (its->getScreenBounds().getCentre());
    rig.expect (waitFor ([&] { return search->isShowing(); }), "Help is in the side bar");
    for (const auto app : { App::root, App::kiln, App::echo, App::stomp })
        search->open (app);
    takePicture ("help Stomp");
    search->open (App::kiln, "More effects");
    Hand::wait (200);
    takePicture ("help Kiln");
    rig.hand.key (K::escapeKey);
    rig.expect (waitFor ([&] { return ! search->isShowing(); }), "Escape closes it");
    rig.hand.key (K::F1Key);
    Hand::wait (400);
    takePicture ("keys");
    rig.hand.key (K::escapeKey);
}

} // namespace

int testUi (const juce::File& folder, const juce::StringArray& only)
{
    Rig rig (folder.getChildFile ("ui"));
    if (! rig.hand.works())
    {
        std::cout << "  There's no screen here, so the windows weren't tried" << std::endl;
        return 0;
    }
    const auto wanted = [&] (const char* part) { return only.isEmpty() || only.contains (part); };
    auto& view = rig.view();
    const auto song = makeSong (rig);
    if (song == juce::File())
        return 1;
    Walker walker (rig, song);
    const auto select = [&] (const char* track, bool withClip = false)
    {
        const int id = juce::String (track) == "master" ? (int) Project::kMaster : rig.trackId (track);
        const auto* t = rig.project().findTrack (id);
        rig.state().select (id, withClip && t != nullptr && ! t->clips.empty() ? t->clips[0].id : 0);
    };
    if (wanted ("root"))
    {
        walker.visit ("Root, mixer", [&] { UiProbe::putAllBack (view); UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("Voice", true); });
        walker.visit ("Root, notes", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (1); select ("Keys", true); });
        walker.visit ("Root, a group", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("Room"); });
        walker.visit ("Root, the Mix Bus", [&] { UiProbe::show (view, App::root); UiProbe::song (view).showDock (0); select ("master"); });
    }
    if (wanted ("kiln"))
        walker.visit ("Kiln", [&] { UiProbe::show (view, App::kiln); select ("Keys"); });
    if (wanted ("echo"))
        walker.visit ("Echo", [&] { UiProbe::show (view, App::echo); select ("Voice", true); });
    if (wanted ("stomp"))
        walker.visit ("Stomp", [&] { UiProbe::show (view, App::stomp); select ("Guitar"); });
    if (wanted ("mastering"))
        walker.visit ("Mastering", [&]
        {
            UiProbe::putAllBack (view);
            UiProbe::show (view, App::root);
            UiProbe::song (view).showDock (2);
            if (rig.project().masterDevices.size() == 1)
                rig.session().edit ([] (Project& p) { p.addDevice (Project::kMaster, "root.master"); });
        });
    if (wanted ("dialogs"))
    {
        static constexpr const char* kPages[] = { "Settings, audio", "Settings, recording", "Settings, plugins", "Settings, look", "Settings, about" };
        for (int page = 0; page < 5; ++page)
            walker.visit (kPages[page], [&, page] { UiProbe::settings (view, page); Hand::wait (150); });
        // Every way out of it: its light, the button, and the keys.
        for (const juce::String way : { "Close", "Done", "Escape", "Ctrl+W", "Alt+F4" })
        {
           #if JUCE_LINUX || JUCE_MAC
            if (way == "Alt+F4")
                continue;    // the window manager keeps that one, and a Mac has Cmd+W instead
           #endif
            walker.reset();
            UiProbe::settings (view, 0);
            Hand::wait (200);
            juce::Component::SafePointer<juce::Component> window (juce::Component::getCurrentlyModalComponent());
            if (way == "Escape")
                rig.hand.key (juce::KeyPress::escapeKey);
            else if (way == "Ctrl+W")
                rig.hand.key ('w', juce::ModifierKeys::commandModifier);
            else if (way == "Alt+F4")
                rig.hand.key (juce::KeyPress::F4Key, juce::ModifierKeys::altModifier);
            else if (window != nullptr)
            {
                juce::Point<int> at;
                forEach (*window, [&] (juce::Component& c)
                {
                    if (auto* button = dynamic_cast<juce::Button*> (&c); button != nullptr && button->getName() == way && button->isShowing())
                        at = button->getScreenBounds().getCentre();
                });
                rig.hand.click (at);
            }
            Hand::wait (200);
            rig.expect (window == nullptr || ! window->isCurrentlyModal(), "Settings closes with " + way);
        }
        walker.visit ("Export", [&] { UiProbe::exportDialog (view); Hand::wait (150); });
        walker.visit ("The keys", [&] { showShortcuts (view); Hand::wait (150); });
        walker.visit ("The launcher", [&] { UiProbe::close (view); Hand::wait (150); });
    }
    if (wanted ("templates"))
        tryTemplates (rig);
    if (wanted ("inbox"))
    {
        tryInbox (rig);
        view.openProject (song);
    }
    if (wanted ("guide"))
        tryGuide (rig, song);
    if (wanted ("apart"))
        walker.visit ("Separate windows", [&] { if (UiProbe::apart (view, App::kiln) == nullptr) { UiProbe::takeAllOut (view); Hand::wait (300); } select ("Voice", true); }, 5);
    Jobs jobs (rig, walker);
    if (wanted ("jobs") || only.contains ("timeline"))
        jobs.timeline();
    if (wanted ("jobs") || only.contains ("poor"))
        jobs.poorButton();
    if (wanted ("jobs"))
    {
        jobs.notes();
        jobs.pitch();
        jobs.record();
        jobs.machinesByMouse();
        jobs.mastering();
        jobs.magnets();
    }
    if (wanted ("keys"))
        jobs.keys();
    for (const auto* module : { "kiln", "echo", "stomp", "root" })
        if (only.isEmpty() || only.contains ("machines") || only.contains (juce::String ("machines-") + module))
            jobs.machines (module);
    if (wanted ("sizes"))
        jobs.sizes();
    rig.expect (! PretendDevice::bad, "Something that isn't a number came out of the speakers");
    std::cout << "  Loudest thing heard: " << juce::Decibels::gainToDecibels (PretendDevice::loudest.load()) << " dB" << std::endl;
    return 0;
}
