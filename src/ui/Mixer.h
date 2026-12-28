#pragma once

#include "Visuals.h"

namespace root
{

class ChannelStrip;
class VcaStrip;
class LoudnessPanel;

class Mixer : public juce::Component,
              private juce::ChangeListener,
              private juce::Timer
{
public:
    explicit Mixer (Context context);
    ~Mixer() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    bool isShowingMix() const    { return isVisible() && spectrum.isVisible(); }
    std::function<void()> onLayout;

private:
    void changeListenerCallback (juce::ChangeBroadcaster*) override;
    void timerCallback() override;

    Context c;
    juce::Viewport viewport;
    juce::Component content;
    std::vector<std::unique_ptr<ChannelStrip>> strips;
    std::vector<std::unique_ptr<VcaStrip>> vcas;
    std::unique_ptr<ChannelStrip> master;
    std::unique_ptr<LoudnessPanel> loudness;
    SpectrumView spectrum { c };
};

} // namespace root
