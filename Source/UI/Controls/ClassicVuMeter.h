#pragma once
#include <JuceHeader.h>
#include "../Theme/ClassicPalette.h"

namespace mbp::ui
{

class ClassicVuMeter : public juce::Component
{
public:
    void setLevels (float leftLevel, float rightLevel, const PageThemeColors& colors,
                    float glassIntensity = 0.78f, bool enable3DGlass = true);
    void paint (juce::Graphics& g) override;

private:
    float lVal { 0.0f };
    float rVal { 0.0f };
    float glass { 0.78f };
    bool glassEnabled { true };
    PageThemeColors theme { getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal) };
};

} // namespace mbp::ui
