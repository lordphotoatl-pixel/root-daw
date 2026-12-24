#pragma once

#include "Controls.h"
#include "Cursor.h"
#include "Visuals.h"

namespace root
{

/** Everything about the chosen track and clip, down the right of the song. */
class Inspector : public juce::Component,
                  private juce::ChangeListener,
                  private juce::Timer
{
public:
    explicit Inspector (Context context);
    ~Inspector() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    /** Whether the frequencies of the mix go at the bottom: not when the mixer has them. */
    void setShowsMix (bool shows)    { if (std::exchange (showsMix, shows) != shows) resized(); }
    static constexpr int kWidth = 248;

private:
    class DeviceRow;
    struct Line { juce::String name; juce::Component* control; juce::Label* value; };

    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;
    void refresh();
    void follow();
    void addMachine();
    const Clip* getClip() const;
    void changeClip (const std::function<void (Clip&)>&);

    Context c;
    Liquid liquid;
    SpectrumView spectrum;
    juce::Label name;
    LetterButton arm { "R", "Arm for recording", Colours::record }, mute { "M", "Mute", Colours::mute }, solo { "S", "Solo", Colours::solo };
    LetterButton listen { "Listen", "Hear the input live. Use headphones, or a microphone will feed back", Colours::listen };
    MenuSlider volume, pan;
    juce::Label volumeValue, panValue;
    struct SendLine { int group; std::unique_ptr<MenuSlider> slider; std::unique_ptr<juce::Label> value; };
    std::vector<SendLine> sends;
    juce::TextButton output, vca, add { "Add a machine" };
    std::vector<std::unique_ptr<DeviceRow>> devices;

    MenuSlider gain, fadeIn, fadeOut;
    juce::Label gainValue, fadeInValue, fadeOutValue, clipName;
    std::vector<std::pair<juce::String, juce::Rectangle<int>>> captions;
    bool showsMix = true;
    int shownTrack = 0, clipTop = 0;
};

} // namespace root
