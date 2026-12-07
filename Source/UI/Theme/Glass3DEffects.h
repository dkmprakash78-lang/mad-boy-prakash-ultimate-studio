#pragma once
#include <JuceHeader.h>
#include "ClassicPalette.h"

namespace mbp::ui
{

class Glass3DEffects
{
public:
    // Draws a 3D beveled card chassis with frosted glass refraction, top-left specular rim,
    // and bottom-right deep ambient shadow.
    static void draw3DGlassCard (juce::Graphics& g,
                                 juce::Rectangle<float> bounds,
                                 float cornerRadius,
                                 const PageThemeColors& theme,
                                 float glassIntensity,
                                 float layerDepth,
                                 bool enableGlass)
    {
        if (bounds.isEmpty())
            return;

        const float depth = juce::jlimit (0.1f, 1.0f, layerDepth);
        const float glass = enableGlass ? juce::jlimit (0.0f, 1.0f, glassIntensity) : 0.0f;

        // 1. Multi-layer 3D drop shadow underneath the card
        for (int s = 1; s <= 4; ++s)
        {
            const float offset = static_cast<float> (s) * (1.4f * depth);
            const float alpha = (0.18f - 0.03f * static_cast<float> (s)) * depth;
            g.setColour (juce::Colours::black.withAlpha (juce::jmax (0.0f, alpha)));
            g.fillRoundedRectangle (bounds.translated (offset * 0.6f, offset), cornerRadius + 1.0f);
        }

        // 2. Base 3D metallic-slate gradient body
        juce::ColourGradient bodyGrad (theme.panelFill.brighter (0.18f * depth),
                                       bounds.getTopLeft(),
                                       theme.bgBottom.brighter (0.06f),
                                       bounds.getBottomRight(), false);
        bodyGrad.addColour (0.45, theme.panelFill);
        g.setGradientFill (bodyGrad);
        g.fillRoundedRectangle (bounds, cornerRadius);

        // 3. 3D Frosted Glass translucent tint & diagonal sheen
        if (glass > 0.01f)
        {
            juce::Path cardClip;
            cardClip.addRoundedRectangle (bounds.reduced (0.5f), cornerRadius);
            g.saveState();
            g.reduceClipRegion (cardClip);

            // Frosted glass body tint
            juce::ColourGradient glassBody (theme.glassTint.withAlpha (0.09f * glass),
                                            bounds.getTopLeft(),
                                            theme.accentPrimary.withAlpha (0.04f * glass),
                                            bounds.getBottomRight(), false);
            g.setGradientFill (glassBody);
            g.fillRect (bounds);

            // Upper curved glass reflection sweep
            juce::Path sheenPath;
            const float w = bounds.getWidth();
            const float h = bounds.getHeight();
            sheenPath.startNewSubPath (bounds.getX(), bounds.getY());
            sheenPath.lineTo (bounds.getRight(), bounds.getY());
            sheenPath.lineTo (bounds.getRight(), bounds.getY() + h * 0.34f);
            sheenPath.quadraticTo (bounds.getX() + w * 0.45f, bounds.getY() + h * 0.22f,
                                   bounds.getX(), bounds.getY() + h * 0.46f);
            sheenPath.closeSubPath();

            juce::ColourGradient sheenGrad (juce::Colours::white.withAlpha (0.13f * glass),
                                            bounds.getTopLeft(),
                                            juce::Colours::white.withAlpha (0.0f),
                                            { bounds.getX() + w * 0.5f, bounds.getY() + h * 0.45f }, false);
            g.setGradientFill (sheenGrad);
            g.fillPath (sheenPath);

            g.restoreState();
        }

        // 4. 3D Bevel Edge: bright top-left specular highlight + dark bottom-right bevel
        g.setColour (theme.panelBorder.withAlpha (0.85f));
        g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.2f);

        juce::ColourGradient rimGrad (juce::Colours::white.withAlpha (0.28f * (0.4f + 0.6f * glass)),
                                      bounds.getTopLeft(),
                                      juce::Colours::black.withAlpha (0.45f * depth),
                                      bounds.getBottomRight(), false);
        g.setGradientFill (rimGrad);
        g.drawRoundedRectangle (bounds.reduced (1.5f), juce::jmax (1.0f, cornerRadius - 1.0f), 1.1f);
    }

    // Draws a recessed 3D dark glass well (ideal for VU meters, scopes, and readout bays)
    static void drawRecessed3DGlassWell (juce::Graphics& g,
                                         juce::Rectangle<float> bounds,
                                         float cornerRadius,
                                         const PageThemeColors& theme,
                                         float glassIntensity,
                                         bool enableGlass)
    {
        if (bounds.isEmpty())
            return;

        // Deep sunken well gradient
        juce::ColourGradient wellGrad (theme.bgBottom.darker (0.35f),
                                       bounds.getTopLeft(),
                                       theme.panelFill.darker (0.25f),
                                       bounds.getBottomRight(), false);
        g.setGradientFill (wellGrad);
        g.fillRoundedRectangle (bounds, cornerRadius);

        // Inner top shadow for recessed 3D depth
        juce::ColourGradient innerShadow (juce::Colours::black.withAlpha (0.55f),
                                          bounds.getTopLeft(),
                                          juce::Colours::transparentBlack,
                                          { bounds.getX(), bounds.getY() + 14.0f }, false);
        g.setGradientFill (innerShadow);
        g.fillRoundedRectangle (bounds, cornerRadius);

        // Subtle glass cover reflection
        if (enableGlass && glassIntensity > 0.01f)
        {
            juce::ColourGradient coverGloss (theme.glassTint.withAlpha (0.07f * glassIntensity),
                                             bounds.getTopLeft(),
                                             juce::Colours::transparentBlack,
                                             bounds.getCentre(), false);
            g.setGradientFill (coverGloss);
            g.fillRoundedRectangle (bounds.reduced (1.0f), cornerRadius);
        }

        // Bottom-right rim catchlight
        juce::ColourGradient wellRim (juce::Colours::black.withAlpha (0.65f),
                                      bounds.getTopLeft(),
                                      theme.panelBorder.brighter (0.2f).withAlpha (0.55f),
                                      bounds.getBottomRight(), false);
        g.setGradientFill (wellRim);
        g.drawRoundedRectangle (bounds.reduced (0.5f), cornerRadius, 1.2f);
    }
};

} // namespace mbp::ui
