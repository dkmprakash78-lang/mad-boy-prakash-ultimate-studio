#pragma once
#include <JuceHeader.h>
#include "../Theme/ClassicPalette.h"
#include <array>

namespace mbp::ui
{

class CurveScopeDisplay : public juce::Component
{
public:
    void setSamples (const std::array<float, 128>& data, const PageThemeColors& colors,
                     float glow, float glassIntensity = 0.78f, bool enable3DGlass = true);
    void paint (juce::Graphics& g) override;

private:
    std::array<float, 128> samples {};
    PageThemeColors theme { getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal) };
    float glowIntensity { 0.88f };
    float glass { 0.78f };
    bool glassEnabled { true };
};

} // namespace mbp::ui
