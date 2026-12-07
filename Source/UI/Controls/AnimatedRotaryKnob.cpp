#include "AnimatedRotaryKnob.h"

namespace mbp::ui
{

AnimatedRotaryKnob::AnimatedRotaryKnob (const juce::String& labelText,
                                        juce::AudioProcessorValueTreeState& apvts,
                                        const juce::String& paramId)
    : title (labelText), attachment (apvts, paramId, slider)
{
    theme = getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal);
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 74, 18);
    addAndMakeVisible (slider);
}

void AnimatedRotaryKnob::setTheme (const PageThemeColors& colors, float glowIntensity, float phase)
{
    theme = colors;
    glow = glowIntensity;
    animPhase = phase;
    repaint();
}

void AnimatedRotaryKnob::resized()
{
    auto area = getLocalBounds();
    area.removeFromTop (22);
    slider.setBounds (area);
}

void AnimatedRotaryKnob::paint (juce::Graphics& g)
{
    auto header = getLocalBounds().removeFromTop (22).toFloat();
    // Subtle 3D text drop shadow
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawFittedText (title, header.translated (0.0f, 1.0f).toNearestInt(), juce::Justification::centred, 1);

    g.setColour (theme.textPrimary);
    g.drawFittedText (title, header.toNearestInt(), juce::Justification::centred, 1);
}

} // namespace mbp::ui
