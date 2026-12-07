#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"
#include "ClassicPalette.h"

namespace mbp::ui
{

class TextureSynthesizer
{
public:
    static void drawStudioSurface (juce::Graphics& g,
                                   juce::Rectangle<float> bounds,
                                   const PageThemeColors& colors,
                                   core::TextureDensity density,
                                   float layerDepth,
                                   float gradientRichness,
                                   bool showGrid)
    {
        if (bounds.isEmpty())
            return;

        const float gradBoost = juce::jlimit (0.2f, 1.4f, gradientRichness);

        // Layer 1: Rich multi-stop studio gradient with warm/cool ambient lighting
        juce::ColourGradient baseGrad (colors.bgTop.brighter (0.14f * gradBoost),
                                       bounds.getTopLeft(),
                                       colors.bgBottom,
                                       bounds.getBottomRight(), false);
        baseGrad.addColour (0.38, colors.bgMid);
        baseGrad.addColour (0.72, colors.bgBottom.interpolatedWith (colors.panelFill, 0.35f));
        g.setGradientFill (baseGrad);
        g.fillRect (bounds);

        // Layer 1B: Ambient radial studio spotlight glow
        juce::ColourGradient spotlight (colors.accentPrimary.withAlpha (0.11f * gradBoost),
                                        { bounds.getCentreX(), bounds.getY() + bounds.getHeight() * 0.22f },
                                        juce::Colours::transparentBlack,
                                        { bounds.getRight(), bounds.getBottom() }, true);
        g.setGradientFill (spotlight);
        g.fillRect (bounds);

        // Layer 2: 3D Embossed Brushed Metal & Micro-Grain Texture (Highlight + Shadow pair)
        int lineStep = 5;
        float alpha = 0.032f;
        if (density == core::TextureDensity::Subtle)
        {
            lineStep = 9;
            alpha = 0.018f;
        }
        else if (density == core::TextureDensity::RichGrain)
        {
            lineStep = 3;
            alpha = 0.052f;
        }

        alpha *= juce::jlimit (0.35f, 1.5f, 0.5f + layerDepth * 0.75f);

        juce::Random rng (42077);
        for (float y = bounds.getY(); y < bounds.getBottom(); y += static_cast<float> (lineStep))
        {
            const float jitter = rng.nextFloat() * 0.016f;
            const int iy = static_cast<int> (y);
            // 3D micro-ridge highlight
            g.setColour (juce::Colours::white.withAlpha (alpha + jitter));
            g.drawHorizontalLine (iy, bounds.getX(), bounds.getRight());
            // Paired 3D micro-groove shadow 1px below
            g.setColour (juce::Colours::black.withAlpha ((alpha + jitter) * 0.85f));
            g.drawHorizontalLine (iy + 1, bounds.getX(), bounds.getRight());
        }

        // Layer 2B: Diagonal 3D cross-hatch micro-weave for tactile hardware feel
        if (density != core::TextureDensity::Subtle)
        {
            g.setColour (colors.glassTint.withAlpha (0.016f * layerDepth));
            const float stepDiag = (density == core::TextureDensity::RichGrain) ? 18.0f : 28.0f;
            for (float x = bounds.getX() - bounds.getHeight(); x < bounds.getRight(); x += stepDiag)
            {
                g.drawLine (x, bounds.getBottom(), x + bounds.getHeight(), bounds.getY(), 0.75f);
            }
        }

        // Layer 3: 3D Engraved Precision Studio Grid (Dark groove + light edge)
        if (showGrid)
        {
            const float gridSize = 32.0f;
            for (float x = bounds.getX(); x < bounds.getRight(); x += gridSize)
            {
                const int ix = static_cast<int> (x);
                g.setColour (juce::Colours::black.withAlpha (0.24f * layerDepth));
                g.drawVerticalLine (ix, bounds.getY(), bounds.getBottom());
                g.setColour (colors.panelBorder.withAlpha (0.14f));
                g.drawVerticalLine (ix + 1, bounds.getY(), bounds.getBottom());
            }
            for (float y = bounds.getY(); y < bounds.getBottom(); y += gridSize)
            {
                const int iy = static_cast<int> (y);
                g.setColour (juce::Colours::black.withAlpha (0.24f * layerDepth));
                g.drawHorizontalLine (iy, bounds.getX(), bounds.getRight());
                g.setColour (colors.panelBorder.withAlpha (0.14f));
                g.drawHorizontalLine (iy + 1, bounds.getX(), bounds.getRight());
            }
        }

        // Layer 4: Deep 3D Studio Vignette
        juce::ColourGradient vignette (juce::Colours::transparentBlack,
                                      bounds.getCentre(),
                                      juce::Colours::black.withAlpha (0.48f * layerDepth),
                                      { bounds.getRight(), bounds.getBottom() }, true);
        g.setGradientFill (vignette);
        g.fillRect (bounds);
    }
};

} // namespace mbp::ui
