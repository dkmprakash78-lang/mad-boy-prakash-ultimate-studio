#pragma once
#include "PageInterfaces.h"
#include "../Controls/LayerStackPanel.h"
#include "../Controls/AnimatedRotaryKnob.h"
#include "../Controls/CurveScopeDisplay.h"

namespace mbp::ui
{

class SeqPerformancePage : public IStudioPage
{
public:
    explicit SeqPerformancePage (juce::AudioProcessorValueTreeState& apvts)
        : seqCard ("Performance Pulse & Scope"),
          rateKnob ("Pulse Rate", apvts, params::kArpRateHz),
          gateKnob ("Pulse Gate", apvts, params::kArpGate)
    {
        addAndMakeVisible (seqCard);
        addAndMakeVisible (rateKnob);
        addAndMakeVisible (gateKnob);
        addAndMakeVisible (scope);
    }

    core::StudioPageId getPageId() const noexcept override { return core::StudioPageId::Performance; }
    juce::String getPageTitle() const override { return "PERFORM"; }

    void applySnapshotAndAnimation (const core::StudioSnapshot&,
                                    const ResolvedPageLook& look,
                                    float animPhase,
                                    const std::array<float, 128>& scopeSamples) override
    {
        const auto& ov = look.overrideData;
        seqCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                          ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);
        rateKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        gateKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        scope.setSamples (scopeSamples, look.palette, ov.glowIntensity, ov.glassIntensity, ov.enable3DGlass);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (14);
        seqCard.setBounds (area);
        auto inner = area.reduced (20, 40);
        auto left = inner.removeFromLeft (inner.getWidth() / 2).reduced (8);
        rateKnob.setBounds (left.removeFromLeft (left.getWidth() / 2));
        gateKnob.setBounds (left);
        scope.setBounds (inner.reduced (8));
    }

private:
    LayerStackPanel seqCard;
    AnimatedRotaryKnob rateKnob, gateKnob;
    CurveScopeDisplay scope;
};

} // namespace mbp::ui
