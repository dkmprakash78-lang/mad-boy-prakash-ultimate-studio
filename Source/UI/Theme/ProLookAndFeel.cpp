#include "ProLookAndFeel.h"
#include <cmath>

namespace mbp::ui
{

ProLookAndFeel::ProLookAndFeel()
{
    currentColors = getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal);
    setColour (juce::Slider::textBoxTextColourId, currentColors.textPrimary);
    setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    setColour (juce::ComboBox::backgroundColourId, currentColors.panelFill);
    setColour (juce::ComboBox::textColourId, currentColors.textPrimary);
    setColour (juce::ComboBox::outlineColourId, currentColors.panelBorder);
}

void ProLookAndFeel::applyPageLook (const PageThemeColors& colors,
                                    core::KnobCapStyle knobStyle,
                                    float glowIntensity,
                                    float glassIntensity,
                                    bool enable3DGlass,
                                    float animPhase)
{
    currentColors = colors;
    currentKnobStyle = knobStyle;
    currentGlow = juce::jlimit (0.1f, 1.0f, glowIntensity);
    currentGlass = juce::jlimit (0.0f, 1.0f, glassIntensity);
    glassEnabled = enable3DGlass;
    currentPhase = animPhase;

    setColour (juce::Slider::textBoxTextColourId, currentColors.textPrimary);
    setColour (juce::ComboBox::backgroundColourId, currentColors.panelFill);
    setColour (juce::ComboBox::textColourId, currentColors.textPrimary);
    setColour (juce::ComboBox::outlineColourId, currentColors.panelBorder);
}

void ProLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPosProportional, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider& slider)
{
    juce::ignoreUnused (slider);
    const auto bounds = juce::Rectangle<float> (static_cast<float> (x), static_cast<float> (y),
                                                static_cast<float> (width), static_cast<float> (height)).reduced (6.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const auto centre = bounds.getCentre();
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    // 1. Multi-layer 3D Ambient Bloom & Pulsing Halo
    const float pulse = 0.86f + 0.14f * std::sin (currentPhase * juce::MathConstants<float>::twoPi);
    const float glowAlpha = 0.24f * currentGlow * pulse;
    for (int ring = 1; ring <= 3; ++ring)
    {
        const float expand = static_cast<float> (ring) * 2.2f;
        g.setColour (currentColors.accentPrimary.withAlpha (glowAlpha / static_cast<float> (ring)));
        g.drawEllipse (centre.x - radius - expand, centre.y - radius - expand,
                       (radius + expand) * 2.0f, (radius + expand) * 2.0f, 2.2f);
    }

    // 2. Recessed 3D Outer Track Groove
    juce::Path bgArc;
    bgArc.addCentredArc (centre.x, centre.y, radius - 2.0f, radius - 2.0f,
                         0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.strokePath (bgArc, juce::PathStrokeType (5.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
    g.setColour (currentColors.panelBorder.withAlpha (0.45f));
    g.strokePath (bgArc, juce::PathStrokeType (3.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 3. Glowing Gradient Value Arc
    juce::Path valArc;
    valArc.addCentredArc (centre.x, centre.y, radius - 2.0f, radius - 2.0f,
                          0.0f, rotaryStartAngle, angle, true);
    g.setColour (currentColors.accentPrimary.withAlpha (0.35f * currentGlow));
    g.strokePath (valArc, juce::PathStrokeType (7.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::ColourGradient arcGrad (currentColors.accentPrimary, centre.x - radius, centre.y,
                                  currentColors.accentSecondary, centre.x + radius, centre.y, false);
    g.setGradientFill (arcGrad);
    g.strokePath (valArc, juce::PathStrokeType (4.2f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 4. 3D Cast Shadow beneath the Machined Knob Cap
    const float capRadius = radius * 0.72f;
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.fillEllipse (centre.x - capRadius + 2.0f, centre.y - capRadius + 4.5f,
                   capRadius * 2.0f, capRadius * 2.0f);

    // 5. 3D Machined Metallic Cap Body with Conic/Linear Specular Gradient
    juce::ColourGradient capGrad (currentColors.panelFill.brighter (0.42f),
                                  centre.x - capRadius * 0.55f, centre.y - capRadius * 0.55f,
                                  currentColors.bgBottom.darker (0.2f),
                                  centre.x + capRadius * 0.65f, centre.y + capRadius * 0.65f, false);
    capGrad.addColour (0.48, currentColors.panelFill);
    g.setGradientFill (capGrad);
    g.fillEllipse (centre.x - capRadius, centre.y - capRadius, capRadius * 2.0f, capRadius * 2.0f);

    // 3D Outer Metallic Chamfer Rim
    juce::ColourGradient chamferGrad (juce::Colours::white.withAlpha (0.38f),
                                      centre.x - capRadius, centre.y - capRadius,
                                      juce::Colours::black.withAlpha (0.7f),
                                      centre.x + capRadius, centre.y + capRadius, false);
    g.setGradientFill (chamferGrad);
    g.drawEllipse (centre.x - capRadius, centre.y - capRadius, capRadius * 2.0f, capRadius * 2.0f, 1.8f);

    // Inner Recessed Dish / Dual-Ring Orb Detail
    const float innerR = capRadius * 0.74f;
    juce::ColourGradient dishGrad (currentColors.bgBottom,
                                   centre.x - innerR * 0.4f, centre.y - innerR * 0.4f,
                                   currentColors.panelFill.brighter (0.18f),
                                   centre.x + innerR * 0.5f, centre.y + innerR * 0.5f, false);
    g.setGradientFill (dishGrad);
    g.fillEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);

    if (currentKnobStyle == core::KnobCapStyle::DualRingOrb)
    {
        g.setColour (currentColors.accentSecondary.withAlpha (0.82f));
        g.drawEllipse (centre.x - capRadius * 0.56f, centre.y - capRadius * 0.56f,
                       capRadius * 1.12f, capRadius * 1.12f, 1.4f);
    }

    // 6. 3D Glass Dome Lens Overlay on Knob Cap (when 3D Glass enabled)
    if (glassEnabled && currentGlass > 0.01f)
    {
        juce::Path domeClip;
        domeClip.addEllipse (centre.x - capRadius, centre.y - capRadius, capRadius * 2.0f, capRadius * 2.0f);
        g.saveState();
        g.reduceClipRegion (domeClip);

        juce::ColourGradient glassCrescent (juce::Colours::white.withAlpha (0.28f * currentGlass),
                                            centre.x - capRadius * 0.35f, centre.y - capRadius * 0.85f,
                                            juce::Colours::transparentWhite,
                                            centre.x, centre.y + capRadius * 0.15f, false);
        g.setGradientFill (glassCrescent);
        g.fillEllipse (centre.x - capRadius * 0.85f, centre.y - capRadius * 0.92f,
                       capRadius * 1.7f, capRadius * 1.1f);

        g.restoreState();
    }

    // 7. Glowing 3D Indicator Pointer Needle
    juce::Path pointerGlow;
    pointerGlow.startNewSubPath (0.0f, -capRadius * 0.18f);
    pointerGlow.lineTo (0.0f, -capRadius * 0.88f);
    pointerGlow.applyTransform (juce::AffineTransform::rotation (angle).translated (centre.x, centre.y));

    g.setColour (currentColors.accentSecondary.withAlpha (0.4f * currentGlow));
    g.strokePath (pointerGlow, juce::PathStrokeType (5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    g.setColour (currentColors.accentSecondary);
    g.strokePath (pointerGlow, juce::PathStrokeType (2.4f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
}

void ProLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                           const juce::Colour& backgroundColour,
                                           bool shouldDrawButtonAsHighlighted,
                                           bool shouldDrawButtonAsDown)
{
    juce::ignoreUnused (backgroundColour);
    auto area = button.getLocalBounds().toFloat().reduced (1.5f);

    // 3D button drop shadow
    if (! shouldDrawButtonAsDown)
    {
        g.setColour (juce::Colours::black.withAlpha (0.45f));
        g.fillRoundedRectangle (area.translated (0.0f, 2.0f), 6.0f);
    }

    juce::Colour topCol = currentColors.panelFill.brighter (0.16f);
    juce::Colour botCol = currentColors.bgBottom.brighter (0.08f);

    if (button.getToggleState())
    {
        topCol = currentColors.accentPrimary.withAlpha (0.42f);
        botCol = currentColors.panelFill;
    }
    if (shouldDrawButtonAsHighlighted)
        topCol = topCol.brighter (0.14f);
    if (shouldDrawButtonAsDown)
    {
        topCol = topCol.darker (0.15f);
        area = area.translated (0.0f, 1.0f);
    }

    juce::ColourGradient btnGrad (topCol, area.getTopLeft(), botCol, area.getBottomLeft(), false);
    g.setGradientFill (btnGrad);
    g.fillRoundedRectangle (area, 6.0f);

    // 3D Glass top highlight strip
    if (glassEnabled && currentGlass > 0.01f)
    {
        auto topHalf = area.withHeight (area.getHeight() * 0.48f);
        g.setColour (juce::Colours::white.withAlpha (0.10f * currentGlass));
        g.fillRoundedRectangle (topHalf, 5.0f);
    }

    g.setColour (button.getToggleState() ? currentColors.accentPrimary : currentColors.panelBorder);
    g.drawRoundedRectangle (area, 6.0f, button.getToggleState() ? 1.8f : 1.1f);
}

} // namespace mbp::ui
