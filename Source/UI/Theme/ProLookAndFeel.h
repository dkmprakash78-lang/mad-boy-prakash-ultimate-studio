#pragma once
#include <JuceHeader.h>
#include "ClassicPalette.h"
#include "../../Core/ProjectTypes.h"

namespace mbp::ui
{

class ProLookAndFeel : public juce::LookAndFeel_V4
{
public:
    ProLookAndFeel();

    void applyPageLook (const PageThemeColors& colors,
                        core::KnobCapStyle knobStyle,
                        float glowIntensity,
                        float glassIntensity,
                        bool enable3DGlass,
                        float animPhase);

    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider& slider) override;

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool shouldDrawButtonAsHighlighted,
                               bool shouldDrawButtonAsDown) override;

private:
    PageThemeColors currentColors;
    core::KnobCapStyle currentKnobStyle { core::KnobCapStyle::MachinedHalo };
    float currentGlow { 0.88f };
    float currentGlass { 0.78f };
    bool glassEnabled { true };
    float currentPhase { 0.0f };
};

} // namespace mbp::ui
