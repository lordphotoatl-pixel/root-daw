#include "Testing.h"
#include "engine/Inbox.h"

using namespace root;

static constexpr double kRate = 48000.0;

static void waitForLoading (Session& session)
{
    for (int i = 0; i < 500 && session.isLoading(); ++i)
        juce::MessageManager::getInstance()->runDispatchLoopUntil (10);
}

void testInbox (const juce::File& folder)
{
    const auto inbox = folder.getChildFile ("Inbox");
    CHECK (Inbox::findNext (inbox) == juce::File());    // there may be none yet
    const auto post = [&] (const char* name, const juce::String& list)
    {
        const auto its = inbox.getChildFile (name);
        its.createDirectory();
        writeWav (its.getChildFile ("voice.wav"), sine (440.0, 44100.0, 2.0), 44100.0);
        writeWav (its.getChildFile ("beat.wav"), sine (110.0, 48000.0, 3.0), 48000.0);
        juce::MidiMessageSequence notes;
        for (int i = 0; i < 4; ++i)
        {
            notes.addEvent (juce::MidiMessage::noteOn (10, 36, (juce::uint8) 100), i * 960.0);
            notes.addEvent (juce::MidiMessage::noteOff (10, 36), i * 960.0 + 480.0);
        }
        juce::MidiFile midi;
        midi.setTicksPerQuarterNote (960);
        midi.addTrack (notes);
        its.getChildFile ("kick.mid").deleteFile();
        juce::FileOutputStream stream (its.getChildFile ("kick.mid"));
        midi.writeTo (stream);
        stream.flush();
        if (list.isNotEmpty())
            its.getChildFile ("send.json").replaceWithText (list);
        return its;
    };
    const juce::String good = R"({"version":1,"id":"jam-1","from":"Soul","name":"Jam in the Beat Room","bpm":90,"key":"Bb minor","parts":[
        {"file":"voice.wav","name":"Lead","start":0.5,"kind":"vocals"},{"file":"beat.wav","start":0,"kind":"beat"},{"file":"kick.mid","name":"Kick","start":1,"kind":"drums"}]})";

    // Half a send isn't one, and one that isn't finished says so.
    post ("a", {});
    post ("b.part", good);
    CHECK (Inbox::findNext (inbox) == juce::File());
    const auto jam = post ("c", good);
    CHECK (Inbox::findNext (inbox) == jam);

    Inbox::Send send;
    CHECK (Inbox::read (jam, send).wasOk());
    CHECK (send.id == "jam-1" && send.from == "Soul" && send.name == "Jam in the Beat Room" && send.hasTempo && send.hasKey);
    CHECK (! send.inSong);    // only when it says so
    CHECK (near (send.song.bpm, 90.0, 1.0e-9) && send.song.key == 10 && send.song.scale == 1 && send.song.tracks.size() == 3);
    CHECK (send.song.tracks[0].name == "Lead" && near (send.song.tracks[0].clips[0].start, 0.5, 1.0e-9) && near (send.song.tracks[0].clips[0].length, 2.0, 1.0e-6));
    CHECK (send.song.tracks[1].name == "beat" && send.song.tracks[2].clips[0].isNotes && send.song.tracks[2].clips[0].notes.size() == 4 && send.song.tracks[2].hasInstrument());

    // Into an open song at another tempo: in step with each other, and one step to undo.
    Engine engine;
    engine.prepare (kRate, 0);
    Session session (engine);
    CHECK (session.createProject (folder, "Inbox song").wasOk());
    session.edit ([] (Project& p) { p.bpm = 120.0; });
    int first = 0;
    CHECK (session.addTracks (send.song, 4.0, &first).wasOk());
    CHECK (Inbox::remove (inbox, jam) && ! jam.exists());
    waitForLoading (session);
    const auto& p = session.getProject();
    CHECK (p.tracks.size() == 4 && p.tracks[1].id == first && near (p.tracks[1].clips[0].start, 4.5, 1.0e-9) && near (p.tracks[2].clips[0].start, 4.0, 1.0e-9));
    CHECK (session.getAudio (p.tracks[1].clips[0].file) != nullptr && p.tracks[1].clips[0].file.isAChildOf (session.getAudioFolder()));    // its own copy, still there
    const auto& kick = p.tracks[3].clips[0];
    CHECK (near (kick.start, 5.0, 1.0e-9) && near (kick.notes[1].start * 60.0 / p.bpm, 60.0 / 90.0, 1.0e-9));    // a beat at 90 is still as long
    CHECK (session.undo() && session.getProject().tracks.size() == 1);

    // Nothing is trusted.
    const auto refused = [&] (const juce::String& list)
    {
        const auto its = post ("bad", list);
        Inbox::Send bad;
        const bool no = Inbox::read (its, bad).failed();
        its.deleteRecursively();
        return no;
    };
    folder.getChildFile ("secret.wav").deleteFile();
    writeWav (folder.getChildFile ("secret.wav"), sine (440.0, kRate, 0.1), kRate);
    const auto with = [] (const juce::String& file) { return R"({"version":1,"parts":[{"file":")" + file + R"("}]})"; };
    CHECK (! refused (with ("voice.wav")));
    CHECK (refused ("nonsense") && refused ("[]") && refused ("{}") && refused (R"({"version":2,"parts":[{"file":"voice.wav"}]})") && refused (R"({"version":1,"parts":[]})"));
    CHECK (refused (with ("../../secret.wav")) && refused (with (folder.getChildFile ("secret.wav").getFullPathName())) && refused (with ("..")) && refused (with ("")) && refused (with ("gone.wav")) && refused (with ("send.json")));
    {
        const auto its = post ("sung", R"({"version":1,"inSong":true,"parts":[{"file":"voice.wav","start":12.5}]})");
        Inbox::Send sung;
        CHECK (Inbox::read (its, sung).wasOk() && sung.inSong && near (sung.song.tracks[0].clips[0].start, 12.5, 1.0e-9));
        its.getChildFile ("send.json").replaceWithText (R"({"version":1,"inSong":"yes","parts":[{"file":"voice.wav"}]})");
        CHECK (Inbox::read (its, sung).wasOk() && ! sung.inSong);
        its.deleteRecursively();
    }
    CHECK (! refused (R"({"version":1,"bpm":"fast","key":"H flat","parts":[{"file":"voice.wav","start":-5}]})"));    // what can be left out can be wrong
   #if ! JUCE_WINDOWS
    {
        const auto its = post ("link", with ("other.wav"));
        folder.getChildFile ("secret.wav").createSymbolicLink (its.getChildFile ("other.wav"), true);
        Inbox::Send bad;
        CHECK (Inbox::read (its, bad).failed());
        its.deleteRecursively();
        CHECK (folder.getChildFile ("secret.wav").existsAsFile());
    }
   #endif

    // One that can't be used is kept with the reason.
    const auto broken = post ("broken", "nonsense");
    CHECK (Inbox::putAside (inbox, broken, "It can't be read.") && ! broken.exists());
    CHECK (inbox.getChildFile ("Failed/broken/error.txt").loadFileAsString().contains ("can't be read") && inbox.getChildFile ("Failed/broken/voice.wav").existsAsFile());
    CHECK (Inbox::findNext (inbox) == juce::File());
    CHECK (! Inbox::remove (inbox, inbox) && ! Inbox::remove (inbox, folder) && inbox.isDirectory());
}
