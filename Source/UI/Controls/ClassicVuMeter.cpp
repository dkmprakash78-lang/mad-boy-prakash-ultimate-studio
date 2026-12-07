#include "ClassicVuMeter.h"
#include "../Theme/Glass3DEffects.h"

namespace mbp::ui
{

void ClassicVuMeter::setLevels (float leftLevel, float rightLevel, const PageThemeColors& colors,
                                float glassIntensity, bool enable3DGlass)
{
    lVal = juce::jlimit (0.0f, 1.0f, leftLevel);
    rVal = juce::jlimit (0.0f, 1.0f, rightLevel);
    theme = colors;
    glass = glassIntensity;
    glassEnabled = enable3DGlass;
    repaint();
}

void ClassicVuMeter::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f);
    Glass3DEffects::drawRecessed3DGlassWell (g, bounds, 7.0f, theme, glass, glassEnabled);

    const float halfH = (bounds.getHeight() - 18.0f) * 0.5f;
    auto drawBar = [&] (juce::Rectangle<float> barArea, float val, const juce::String& tag)
    {
        g.setColour (theme.textMuted);
        g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText (tag, barArea.removeFromLeft (18.0f), juce::Justification::centredLeft);

        g.setColour (theme.bgBottom.darker (0.25f));
        g.fillRoundedRectangle (barArea, 3.0f);

        constexpr int numSegments = 20;
        const float segGap = 2.0f;
        const float segW = (barArea.getWidth() - segGap * (numSegments - 1)) / static_cast<float> (numSegments);
        const int activeSegs = static_cast<int> (std::round (val * static_cast<float> (numSegments)));

        for (int s = 0; s < numSegments; ++s)
        {
            const float sx = barArea.getX() + static_cast<float> (s) * (segW + segGap);
            juce::Rectangle<float> segRect (sx, barArea.getY() + 1.5f, segW, barArea.getHeight() - 3.0f);
            const float ratio = static_cast<float> (s + 1) / static_cast<float> (numSegments);
            juce::Colour segCol = ratio > 0.85f ? theme.meterRed : (ratio > 0.62f ? theme.meterAmber : theme.meterGreen);

            if (s < activeSegs)
            {
                juce::ColourGradient ledGrad (segCol.brighter (0.35f), segRect.getTopLeft(),
                                              segCol.darker (0.25f), segRect.getBottomLeft(), false);
                g.setGradientFill (ledGrad);
                g.fillRoundedRectangle (segRect, 1.5f);
            }
            else
            {
                g.setColour (segCol.withAlpha (0.12f));
                g.fillRoundedRectangle (segRect, 1.5f);
            }
        }
    };

    drawBar (bounds.reduced (8.0f, 4.0f).removeFromTop (halfH), lVal, "L");
    drawBar (bounds.reduced (8.0f, 4.0f).removeFromBottom (halfH), rVal, "R");
}

} // namespace mbp::ui
