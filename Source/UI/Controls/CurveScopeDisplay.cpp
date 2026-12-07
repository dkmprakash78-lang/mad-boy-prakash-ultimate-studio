#include "CurveScopeDisplay.h"
#include "../Theme/Glass3DEffects.h"

namespace mbp::ui
{

void CurveScopeDisplay::setSamples (const std::array<float, 128>& data,
                                    const PageThemeColors& colors,
                                    float glow,
                                    float glassIntensity,
                                    bool enable3DGlass)
{
    samples = data;
    theme = colors;
    glowIntensity = glow;
    glass = glassIntensity;
    glassEnabled = enable3DGlass;
    repaint();
}

void CurveScopeDisplay::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (4.0f);
    Glass3DEffects::drawRecessed3DGlassWell (g, bounds, 8.0f, theme, glass, glassEnabled);

    // Subtle internal scope grid lines
    g.setColour (theme.panelBorder.withAlpha (0.20f));
    const float midY = bounds.getCentreY();
    g.drawHorizontalLine (static_cast<int> (midY), bounds.getX() + 6.0f, bounds.getRight() - 6.0f);
    for (int i = 1; i < 6; ++i)
    {
        const float gx = bounds.getX() + (bounds.getWidth() / 6.0f) * static_cast<float> (i);
        g.drawVerticalLine (static_cast<int> (gx), bounds.getY() + 6.0f, bounds.getBottom() - 6.0f);
    }

    juce::Path wavePath;
    juce::Path fillPath;
    const float stepX = (bounds.getWidth() - 12.0f) / static_cast<float> (samples.size() - 1);
    const float ampY = bounds.getHeight() * 0.40f;

    fillPath.startNewSubPath (bounds.getX() + 6.0f, midY);
    for (size_t i = 0; i < samples.size(); ++i)
    {
        const float px = bounds.getX() + 6.0f + static_cast<float> (i) * stepX;
        const float py = midY - samples[i] * ampY;
        if (i == 0)
            wavePath.startNewSubPath (px, py);
        else
            wavePath.lineTo (px, py);

        fillPath.lineTo (px, py);
    }
    fillPath.lineTo (bounds.getRight() - 6.0f, midY);
    fillPath.closeSubPath();

    // Gradient under-fill glow
    juce::ColourGradient underGrad (theme.accentPrimary.withAlpha (0.22f * glowIntensity),
                                    { bounds.getCentreX(), bounds.getY() + 8.0f },
                                    juce::Colours::transparentBlack,
                                    { bounds.getCentreX(), bounds.getBottom() - 8.0f }, false);
    g.setGradientFill (underGrad);
    g.fillPath (fillPath);

    // Outer bloom stroke
    g.setColour (theme.accentPrimary.withAlpha (0.28f * glowIntensity));
    g.strokePath (wavePath, juce::PathStrokeType (6.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Crisp luminous core trace
    juce::ColourGradient traceGrad (theme.accentPrimary, bounds.getTopLeft(),
                                    theme.accentSecondary, bounds.getBottomRight(), false);
    g.setGradientFill (traceGrad);
    g.strokePath (wavePath, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

} // namespace mbp::ui
