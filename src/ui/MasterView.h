#pragma once

#include "Knob.h"
#include "Visuals.h"
#include "devices/Mastering.h"
#include "engine/MixCheck.h"

namespace root
{

/** Where a song is finished: the mastering machine on the Mix Bus with all its controls, styles that set them in one go,
    how loud the song is against where it should be, and a finished song to hold it against. */
class MasterView : public juce::Component,
                   public juce::FileDragAndDropTarget,
                   private juce::ChangeListener,
                   private juce::Timer
{
public:
    explicit MasterView (Context context);
    ~MasterView() override;

    std::function<void()> onExport;

    void paint (juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;
    bool isInterestedInFileDrag (const juce::StringArray& files) override;
    void fileDragEnter (const juce::StringArray&, int, int) override    { dropping = true; repaint(); }
    void fileDragExit (const juce::StringArray&) override               { dropping = false; repaint(); }
    void filesDropped (const juce::StringArray& files, int, int) override;

private:
    class Tone;
    class Wave;
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    /** The mastering machine on the Mix Bus, or null. */
    const DeviceState* find() const;
    void apply (const mastering::Style&);
    /** Listens to the song from beginning to end, and with a target turns the level until it's there. */
    void listen (std::optional<float> target);
    void heard (const SoundProfile&);
    void chooseReference();
    void makeKnobs();
    float getMixLoudness() const;
    float getTarget() const;

    Context c;
    int device = 0;                              // what the knobs turn
    juce::OwnedArray<juce::TextButton> styles;
    juce::String chosenStyle;
    std::unique_ptr<Tone> tone;
    std::vector<std::unique_ptr<Knob>> knobs;    // one for each of mastering::Knob, empty where something else sets it
    juce::ToggleButton eq { "EQ" }, even { "Compressor" }, colour { "Warmth and width" }, limit { "Limiter" };
    juce::TextButton start { "Start with everything flat" }, measure { "Measure the song" }, reach { "Reach it" }, exportNow { "Export" };
    juce::ComboBox target;
    std::array<juce::Rectangle<int>, 4> panels;          // compressor, warmth and width, limiter, loudness
    std::array<float, 5> shown {};
    juce::String status;

    MixCheck check;
    std::optional<float> wanted;
    int tries = 0, askedRevision = 0, measuredRevision = -1;
    std::optional<SoundProfile> song, other;
    juce::String otherName;                      // the file that `other` is about
    AudioDataPtr otherData;

    juce::TextButton choose { "Choose a song" }, forget { "Remove" }, mine { "Your song" }, theirs { "The other" };
    std::unique_ptr<Wave> wave;
    juce::Rectangle<int> comparePanel;
    std::unique_ptr<juce::FileChooser> chooser;
    juce::ThreadPool worker { juce::ThreadPoolOptions{}.withNumberOfThreads (1) };
    bool dropping = false;

    JUCE_DECLARE_WEAK_REFERENCEABLE (MasterView)
};

} // namespace root
