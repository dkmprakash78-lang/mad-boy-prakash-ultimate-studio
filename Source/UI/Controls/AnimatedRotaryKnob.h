#pragma once
#include <JuceHeader.h>
#include "../Theme/ClassicPalette.h"

namespace mbp::ui
{

class AnimatedRotaryKnob : public juce::Component
{
public:
    AnimatedRotaryKnob (const juce::String& labelText,
                      juce::AudioProcessorValueTreeState& apvts,
                      const juce::String& paramId);

    void setTheme (const PageThemeColors& colors, float glowIntensity, float phase);
    void resized() override;
    void paint (juce::Graphics& g) override;

private:
    juce::String title;
    juce::Slider slider;
    juce::AudioProcessorValueTreeState::SliderAttachment attachment;
    PageThemeColors theme;
    float glow { 0.88f };
    float animPhase { 0.0f };
};

} // namespace mbp::ui
