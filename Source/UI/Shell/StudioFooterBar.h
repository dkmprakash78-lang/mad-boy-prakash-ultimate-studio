#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"
#include "../Theme/ClassicPalette.h"

namespace mbp::ui
{

class StudioFooterBar : public juce::Component
{
public:
    void updateState (const core::StudioSnapshot& snap, const PageThemeColors& colors)
    {
        snapshot = snap;
        theme = colors;
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        juce::ColourGradient ftrGrad (theme.bgBottom.brighter (0.04f), b.getTopLeft(),
                                      theme.bgBottom.darker (0.25f), b.getBottomLeft(), false);
        g.setGradientFill (ftrGrad);
        g.fillRect (b);

        g.setColour (theme.panelBorder);
        g.drawHorizontalLine (0, 0.0f, b.getWidth());

        g.setColour (theme.textMuted);
        g.setFont (juce::FontOptions (11.0f));
        juce::String status = "VOICES: " + juce::String (snapshot.activeVoices)
                          + "  |  3D GLASS & GRADIENT ENGINE ACTIVE  |  PER-PAGE LOOK READY";
        g.drawText (status, 16, 0, getWidth() - 32, getHeight(), juce::Justification::centredLeft);
    }

private:
    core::StudioSnapshot snapshot;
    PageThemeColors theme { getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal) };
};

} // namespace mbp::ui
