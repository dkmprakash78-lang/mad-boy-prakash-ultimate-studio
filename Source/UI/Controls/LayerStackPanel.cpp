#include "LayerStackPanel.h"
#include "../Theme/TextureSynthesizer.h"
#include "../Theme/Glass3DEffects.h"

namespace mbp::ui
{

LayerStackPanel::LayerStackPanel (const juce::String& sectionTitle) : title (sectionTitle) {}

void LayerStackPanel::setStyle (const PageThemeColors& colors,
                                core::TextureDensity density,
                                float layerDepth,
                                float glassIntensity,
                                float gradientRichness,
                                bool showGrid,
                                bool enable3DGlass)
{
    theme = colors;
    textureDensity = density;
    depth = layerDepth;
    glass = glassIntensity;
    gradRichness = gradientRichness;
    gridEnabled = showGrid;
    glassEnabled = enable3DGlass;
    repaint();
}

void LayerStackPanel::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat().reduced (2.0f);

    // 1. 3D Glass & Bevel Card Frame
    Glass3DEffects::draw3DGlassCard (g, bounds, 9.0f, theme, glass, depth, glassEnabled);

    // 2. Clipped internal 3D micro-texture & precision grid layer
    juce::Path clipPath;
    clipPath.addRoundedRectangle (bounds.reduced (1.5f), 8.0f);
    g.saveState();
    g.reduceClipRegion (clipPath);

    g.setOpacity (0.35f);
    TextureSynthesizer::drawStudioSurface (g, bounds, theme, textureDensity, depth, gradRichness, gridEnabled);
    g.setOpacity (1.0f);

    // Header badge bar with subtle gradient
    auto header = bounds.removeFromTop (28.0f);
    juce::ColourGradient hdrGrad (theme.accentPrimary.withAlpha (0.14f), header.getTopLeft(),
                                  juce::Colours::transparentBlack, header.getBottomLeft(), false);
    g.setGradientFill (hdrGrad);
    g.fillRect (header);

    g.setColour (theme.panelBorder.withAlpha (0.45f));
    g.drawHorizontalLine (static_cast<int> (header.getBottom()), header.getX(), header.getRight());

    auto textArea = header.reduced (12.0f, 2.0f);
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText (title.toUpperCase(), textArea.translated (0.0f, 1.0f), juce::Justification::centredLeft);

    g.setColour (theme.accentSecondary);
    g.drawText (title.toUpperCase(), textArea, juce::Justification::centredLeft);

    g.restoreState();
}

} // namespace mbp::ui
