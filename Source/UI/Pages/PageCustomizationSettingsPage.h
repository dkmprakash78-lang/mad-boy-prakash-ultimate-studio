#pragma once
#include "PageInterfaces.h"
#include "../Controls/LayerStackPanel.h"

namespace mbp::ui
{

class PageCustomizationSettingsPage : public IStudioPage
{
public:
    using OnOverrideChanged = std::function<void (int targetPageIndex, const core::PageVisualOverride&)>;

    PageCustomizationSettingsPage (juce::AudioProcessorValueTreeState& apvts, OnOverrideChanged cb)
        : settingsCard ("Per-Page 3D Glass, Gradient & Texture Customizer"),
          onOverrideChanged (std::move (cb))
    {
        juce::ignoreUnused (apvts);
        addAndMakeVisible (settingsCard);

        targetPageBox.addItem ("Page 1: HOME", 1);
        targetPageBox.addItem ("Page 2: SOUND", 2);
        targetPageBox.addItem ("Page 3: PERFORM", 3);
        targetPageBox.addItem ("Page 4: PAGE LOOK", 4);
        targetPageBox.setSelectedId (1, juce::dontSendNotification);
        targetPageBox.onChange = [this] { syncControlsFromSelectedPage(); };
        addAndMakeVisible (targetPageBox);

        surfaceBox.addItem ("Brushed Gunmetal", 1);
        surfaceBox.addItem ("Warm Analog Amber", 2);
        surfaceBox.addItem ("Emerald Studio Console", 3);
        surfaceBox.addItem ("Vintage Ivory Slate", 4);
        surfaceBox.onChange = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (surfaceBox);

        knobStyleBox.addItem ("Machined Halo (3D Glass Dome)", 1);
        knobStyleBox.addItem ("Classic Pointer Cap", 2);
        knobStyleBox.addItem ("Dual Ring Orb", 3);
        knobStyleBox.onChange = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (knobStyleBox);

        textureBox.addItem ("Subtle 3D Grain", 1);
        textureBox.addItem ("Balanced 3D Brushed", 2);
        textureBox.addItem ("Rich Embossed Grain", 3);
        textureBox.onChange = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (textureBox);

        setupSlider (glowSlider, glowLabel, "Glow Intensity");
        setupSlider (depthSlider, depthLabel, "3D Layer Depth");
        setupSlider (glassSlider, glassLabel, "3D Glass Sheen");
        setupSlider (gradientSlider, gradientLabel, "Gradient Richness");

        gridToggle.setButtonText ("3D Engraved Grid");
        gridToggle.setToggleState (true, juce::dontSendNotification);
        gridToggle.onClick = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (gridToggle);

        glassToggle.setButtonText ("3D Glass Effects");
        glassToggle.setToggleState (true, juce::dontSendNotification);
        glassToggle.onClick = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (glassToggle);
    }

    core::StudioPageId getPageId() const noexcept override { return core::StudioPageId::PageSettings; }
    juce::String getPageTitle() const override { return "PAGE LOOK"; }

    void applySnapshotAndAnimation (const core::StudioSnapshot& snapshot,
                                    const ResolvedPageLook& look,
                                    float,
                                    const std::array<float, 128>&) override
    {
        if (! initialized)
        {
            latestOverrides = snapshot.pageOverrides;
            syncControlsFromSelectedPage();
            initialized = true;
        }
        else
        {
            latestOverrides = snapshot.pageOverrides;
        }

        const auto& ov = look.overrideData;
        settingsCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                               ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (14);
        settingsCard.setBounds (area);

        auto inner = area.reduced (24, 44);
        auto row1 = inner.removeFromTop (30);
        targetPageBox.setBounds (row1.removeFromLeft (200));
        surfaceBox.setBounds (row1.removeFromLeft (230).withTrimmedLeft (10));
        knobStyleBox.setBounds (row1.withTrimmedLeft (10));

        inner.removeFromTop (12);
        auto row2 = inner.removeFromTop (30);
        textureBox.setBounds (row2.removeFromLeft (220));
        gridToggle.setBounds (row2.removeFromLeft (180).withTrimmedLeft (16));
        glassToggle.setBounds (row2.withTrimmedLeft (10));

        auto layoutSliderRow = [&] (juce::Label& lbl, juce::Slider& sld)
        {
            inner.removeFromTop (12);
            auto r = inner.removeFromTop (26);
            lbl.setBounds (r.removeFromLeft (155));
            sld.setBounds (r);
        };

        layoutSliderRow (glowLabel, glowSlider);
        layoutSliderRow (depthLabel, depthSlider);
        layoutSliderRow (glassLabel, glassSlider);
        layoutSliderRow (gradientLabel, gradientSlider);
    }

private:
    void setupSlider (juce::Slider& s, juce::Label& lbl, const juce::String& text)
    {
        lbl.setText (text, juce::dontSendNotification);
        lbl.setJustificationType (juce::Justification::centredLeft);
        addAndMakeVisible (lbl);

        s.setRange (0.1, 1.0, 0.01);
        s.setSliderStyle (juce::Slider::LinearHorizontal);
        s.setTextBoxStyle (juce::Slider::TextBoxRight, false, 54, 20);
        s.onValueChange = [this] { pushOverrideFromControls(); };
        addAndMakeVisible (s);
    }

    void syncControlsFromSelectedPage()
    {
        updating = true;
        const int idx = juce::jlimit (0, 3, targetPageBox.getSelectedId() - 1);
        const auto& ov = latestOverrides[static_cast<size_t> (idx)];
        surfaceBox.setSelectedId (static_cast<int> (ov.surfacePreset) + 1, juce::dontSendNotification);
        knobStyleBox.setSelectedId (static_cast<int> (ov.knobStyle) + 1, juce::dontSendNotification);
        textureBox.setSelectedId (static_cast<int> (ov.textureDensity) + 1, juce::dontSendNotification);
        glowSlider.setValue (ov.glowIntensity, juce::dontSendNotification);
        depthSlider.setValue (ov.layerDepth, juce::dontSendNotification);
        glassSlider.setValue (ov.glassIntensity, juce::dontSendNotification);
        gradientSlider.setValue (ov.gradientRichness, juce::dontSendNotification);
        gridToggle.setToggleState (ov.showGridOverlay, juce::dontSendNotification);
        glassToggle.setToggleState (ov.enable3DGlass, juce::dontSendNotification);
        updating = false;
    }

    void pushOverrideFromControls()
    {
        if (updating)
            return;

        const int idx = juce::jlimit (0, 3, targetPageBox.getSelectedId() - 1);
        core::PageVisualOverride ov = latestOverrides[static_cast<size_t> (idx)];
        ov.customEnabled = true;
        ov.surfacePreset = static_cast<core::SurfaceStylePreset> (juce::jlimit (0, 3, surfaceBox.getSelectedId() - 1));
        ov.knobStyle = static_cast<core::KnobCapStyle> (juce::jlimit (0, 2, knobStyleBox.getSelectedId() - 1));
        ov.textureDensity = static_cast<core::TextureDensity> (juce::jlimit (0, 2, textureBox.getSelectedId() - 1));
        ov.glowIntensity = static_cast<float> (glowSlider.getValue());
        ov.layerDepth = static_cast<float> (depthSlider.getValue());
        ov.glassIntensity = static_cast<float> (glassSlider.getValue());
        ov.gradientRichness = static_cast<float> (gradientSlider.getValue());
        ov.showGridOverlay = gridToggle.getToggleState();
        ov.enable3DGlass = glassToggle.getToggleState();

        latestOverrides[static_cast<size_t> (idx)] = ov;
        if (onOverrideChanged)
            onOverrideChanged (idx, ov);
    }

    LayerStackPanel settingsCard;
    OnOverrideChanged onOverrideChanged;
    juce::ComboBox targetPageBox, surfaceBox, knobStyleBox, textureBox;
    juce::Slider glowSlider, depthSlider, glassSlider, gradientSlider;
    juce::Label glowLabel, depthLabel, glassLabel, gradientLabel;
    juce::ToggleButton gridToggle, glassToggle;
    std::array<core::PageVisualOverride, 4> latestOverrides {};
    bool updating { false };
    bool initialized { false };
};

} // namespace mbp::ui
