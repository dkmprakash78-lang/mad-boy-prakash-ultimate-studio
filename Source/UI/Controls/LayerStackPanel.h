#pragma once
#include <JuceHeader.h>
#include "../Theme/ClassicPalette.h"
#include "../../Core/ProjectTypes.h"

namespace mbp::ui
{

class LayerStackPanel : public juce::Component
{
public:
    explicit LayerStackPanel (const juce::String& sectionTitle);

    void setStyle (const PageThemeColors& colors,
                   core::TextureDensity density,
                   float layerDepth,
                   float glassIntensity,
                   float gradientRichness,
                   bool showGrid,
                   bool enable3DGlass);

    void paint (juce::Graphics& g) override;

private:
    juce::String title;
    PageThemeColors theme { getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal) };
    core::TextureDensity textureDensity { core::TextureDensity::Balanced };
    float depth { 0.85f };
    float glass { 0.78f };
    float gradRichness { 0.85f };
    bool gridEnabled { true };
    bool glassEnabled { true };
};

} // namespace mbp::ui
