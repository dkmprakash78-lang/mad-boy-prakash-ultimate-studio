#pragma once
#include "PageInterfaces.h"
#include "../Controls/LayerStackPanel.h"
#include "../Controls/AnimatedRotaryKnob.h"

namespace mbp::ui
{

class SynthSoundPage : public IStudioPage
{
public:
    explicit SynthSoundPage (juce::AudioProcessorValueTreeState& apvts)
        : filterCard ("Analog Filter & Drive"),
          cutoffKnob ("Filter Cutoff", apvts, params::kFilterCutoff),
          resoKnob ("Resonance", apvts, params::kFilterReso),
          driveKnob ("Heat Drive", apvts, params::kDriveAmount),
          morphKnob ("Flux Morph", apvts, params::kOscMorph)
    {
        addAndMakeVisible (filterCard);
        addAndMakeVisible (cutoffKnob);
        addAndMakeVisible (resoKnob);
        addAndMakeVisible (driveKnob);
        addAndMakeVisible (morphKnob);
    }

    core::StudioPageId getPageId() const noexcept override { return core::StudioPageId::Sound; }
    juce::String getPageTitle() const override { return "SOUND"; }

    void applySnapshotAndAnimation (const core::StudioSnapshot&,
                                    const ResolvedPageLook& look,
                                    float animPhase,
                                    const std::array<float, 128>&) override
    {
        const auto& ov = look.overrideData;
        filterCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                             ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);
        cutoffKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        resoKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        driveKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        morphKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (14);
        filterCard.setBounds (area);
        auto inner = area.reduced (24, 44);
        const int w = inner.getWidth() / 4;
        cutoffKnob.setBounds (inner.removeFromLeft (w));
        resoKnob.setBounds (inner.removeFromLeft (w));
        driveKnob.setBounds (inner.removeFromLeft (w));
        morphKnob.setBounds (inner);
    }

private:
    LayerStackPanel filterCard;
    AnimatedRotaryKnob cutoffKnob, resoKnob, driveKnob, morphKnob;
};

} // namespace mbp::ui
