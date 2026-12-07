#pragma once
#include "PageInterfaces.h"
#include "../Controls/LayerStackPanel.h"
#include "../Controls/AnimatedRotaryKnob.h"
#include "../Controls/ClassicVuMeter.h"
#include "../Controls/CurveScopeDisplay.h"

namespace mbp::ui
{

class StudioHomePage : public IStudioPage
{
public:
    explicit StudioHomePage (juce::AudioProcessorValueTreeState& apvts)
        : masterCard ("Master Studio Deck"),
          oscCard ("Harmonic Flux & Sub"),
          scopeCard ("Live Signal Curve"),
          masterGainKnob ("Master Gain", apvts, params::kMasterGain),
          morphKnob ("Flux Morph", apvts, params::kOscMorph),
          subKnob ("Sub Depth", apvts, params::kSubLevel),
          widthKnob ("Stereo Spread", apvts, params::kStereoWidth)
    {
        addAndMakeVisible (masterCard);
        addAndMakeVisible (oscCard);
        addAndMakeVisible (scopeCard);
        addAndMakeVisible (masterGainKnob);
        addAndMakeVisible (morphKnob);
        addAndMakeVisible (subKnob);
        addAndMakeVisible (widthKnob);
        addAndMakeVisible (vuMeter);
        addAndMakeVisible (scope);
    }

    core::StudioPageId getPageId() const noexcept override { return core::StudioPageId::Home; }
    juce::String getPageTitle() const override { return "HOME"; }

    void applySnapshotAndAnimation (const core::StudioSnapshot& snapshot,
                                    const ResolvedPageLook& look,
                                    float animPhase,
                                    const std::array<float, 128>& scopeSamples) override
    {
        const auto& ov = look.overrideData;
        masterCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                             ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);
        oscCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                          ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);
        scopeCard.setStyle (look.palette, ov.textureDensity, ov.layerDepth, ov.glassIntensity,
                            ov.gradientRichness, ov.showGridOverlay, ov.enable3DGlass);

        masterGainKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        morphKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        subKnob.setTheme (look.palette, ov.glowIntensity, animPhase);
        widthKnob.setTheme (look.palette, ov.glowIntensity, animPhase);

        vuMeter.setLevels (snapshot.leftRms, snapshot.rightRms, look.palette, ov.glassIntensity, ov.enable3DGlass);
        scope.setSamples (scopeSamples, look.palette, ov.glowIntensity, ov.glassIntensity, ov.enable3DGlass);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (10);
        auto topRow = area.removeFromTop (area.getHeight() / 2).reduced (4);
        auto bottomRow = area.reduced (4);

        auto leftTop = topRow.removeFromLeft (topRow.getWidth() / 2).reduced (4);
        auto rightTop = topRow.reduced (4);

        masterCard.setBounds (leftTop);
        oscCard.setBounds (rightTop);
        scopeCard.setBounds (bottomRow);

        auto mInner = leftTop.reduced (12, 32);
        masterGainKnob.setBounds (mInner.removeFromLeft (mInner.getWidth() / 2));
        vuMeter.setBounds (mInner);

        auto oInner = rightTop.reduced (12, 32);
        const int oW = oInner.getWidth() / 3;
        morphKnob.setBounds (oInner.removeFromLeft (oW));
        subKnob.setBounds (oInner.removeFromLeft (oW));
        widthKnob.setBounds (oInner);

        scope.setBounds (bottomRow.reduced (12, 32));
    }

private:
    LayerStackPanel masterCard, oscCard, scopeCard;
    AnimatedRotaryKnob masterGainKnob, morphKnob, subKnob, widthKnob;
    ClassicVuMeter vuMeter;
    CurveScopeDisplay scope;
};

} // namespace mbp::ui
