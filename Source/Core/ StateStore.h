#pragma once
#include <JuceHeader.h>
#include "ProjectTypes.h"
#include "ParameterIds.h"
#include <atomic>
#include <array>

namespace mbp::core
{

class StateStore
{
public:
    StateStore()
    {
        for (auto& ov : pageOverrides)
            ov = PageVisualOverride {};

        // Page 0: 3D Brushed Gunmetal & Cyan Glass Home
        pageOverrides[0].surfacePreset = SurfaceStylePreset::BrushedGunmetal;
        pageOverrides[0].knobStyle = KnobCapStyle::MachinedHalo;
        pageOverrides[0].glowIntensity = 0.88f;
        pageOverrides[0].layerDepth = 0.88f;
        pageOverrides[0].glassIntensity = 0.80f;
        pageOverrides[0].gradientRichness = 0.88f;
        pageOverrides[0].enable3DGlass = true;

        // Page 1: Luminous Emerald 3D Glass Synth Deck
        pageOverrides[1].surfacePreset = SurfaceStylePreset::EmeraldStudioConsole;
        pageOverrides[1].knobStyle = KnobCapStyle::DualRingOrb;
        pageOverrides[1].glowIntensity = 0.95f;
        pageOverrides[1].layerDepth = 0.90f;
        pageOverrides[1].glassIntensity = 0.84f;
        pageOverrides[1].gradientRichness = 0.92f;
        pageOverrides[1].enable3DGlass = true;

        // Page 2: Warm Analog Amber & 3D CRT/Glass Scope Perform Deck
        pageOverrides[2].surfacePreset = SurfaceStylePreset::WarmAnalogAmber;
        pageOverrides[2].knobStyle = KnobCapStyle::ClassicPointerCap;
        pageOverrides[2].glowIntensity = 0.90f;
        pageOverrides[2].layerDepth = 0.86f;
        pageOverrides[2].glassIntensity = 0.76f;
        pageOverrides[2].gradientRichness = 0.90f;
        pageOverrides[2].enable3DGlass = true;

        // Page 3: Vintage Slate & Gold 3D Glass Customizer
        pageOverrides[3].surfacePreset = SurfaceStylePreset::VintageIvorySlate;
        pageOverrides[3].knobStyle = KnobCapStyle::MachinedHalo;
        pageOverrides[3].glowIntensity = 0.80f;
        pageOverrides[3].layerDepth = 0.82f;
        pageOverrides[3].glassIntensity = 0.85f;
        pageOverrides[3].gradientRichness = 0.85f;
        pageOverrides[3].enable3DGlass = true;
    }

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
    {
        std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kMasterGain, 1 }, "Master Gain",
            juce::NormalisableRange<float> (-24.0f, 12.0f, 0.1f), 0.0f, "dB"));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kOscMorph, 1 }, "Flux Morph",
            juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.35f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kSubLevel, 1 }, "Sub Depth",
            juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.45f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kFilterCutoff, 1 }, "Filter Cutoff",
            juce::NormalisableRange<float> (60.0f, 16000.0f, 1.0f, 0.35f), 2800.0f, "Hz"));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kFilterReso, 1 }, "Resonance",
            juce::NormalisableRange<float> (0.1f, 0.95f, 0.001f), 0.25f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kDriveAmount, 1 }, "Heat Drive",
            juce::NormalisableRange<float> (0.0f, 1.0f, 0.001f), 0.20f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kStereoWidth, 1 }, "Stereo Spread",
            juce::NormalisableRange<float> (0.0f, 1.5f, 0.001f), 1.0f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kGlowIntensity, 1 }, "Glow Intensity",
            juce::NormalisableRange<float> (0.1f, 1.0f, 0.01f), 0.88f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kAnimSpeed, 1 }, "Animation Speed",
            juce::NormalisableRange<float> (0.25f, 2.5f, 0.01f), 1.0f));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kArpRateHz, 1 }, "Pulse Rate",
            juce::NormalisableRange<float> (1.0f, 16.0f, 0.05f), 4.0f, "Hz"));

        p.push_back (std::make_unique<juce::AudioParameterFloat> (
            juce::ParameterID { params::kArpGate, 1 }, "Pulse Gate",
            juce::NormalisableRange<float> (0.05f, 0.95f, 0.01f), 0.55f));

        return { p.begin(), p.end() };
    }

    void setActivePage (int index) noexcept
    {
        activePage.store (juce::jlimit (0, static_cast<int> (StudioPageId::NumPages) - 1, index),
                          std::memory_order_release);
    }

    int getActivePage() const noexcept
    {
        return activePage.load (std::memory_order_acquire);
    }

    void setActivePreset (int index) noexcept
    {
        activePreset.store (juce::jmax (0, index), std::memory_order_release);
    }

    int getActivePreset() const noexcept
    {
        return activePreset.load (std::memory_order_acquire);
    }

    void setCpuEcoMode (bool enabled) noexcept
    {
        cpuEco.store (enabled, std::memory_order_release);
    }

    bool isCpuEcoMode() const noexcept
    {
        return cpuEco.load (std::memory_order_acquire);
    }

    void updateMeterAndVoices (float lRms, float rRms, float lPeak, float rPeak, int voices) noexcept
    {
        meterLRms.store (lRms, std::memory_order_relaxed);
        meterRRms.store (rRms, std::memory_order_relaxed);
        meterLPeak.store (lPeak, std::memory_order_relaxed);
        meterRPeak.store (rPeak, std::memory_order_relaxed);
        voiceCount.store (voices, std::memory_order_relaxed);
    }

    void setPageOverride (int pageIdx, const PageVisualOverride& ov)
    {
        if (pageIdx >= 0 && pageIdx < static_cast<int> (StudioPageId::NumPages))
        {
            const juce::SpinLock::ScopedLockType lock (overrideLock);
            pageOverrides[static_cast<size_t> (pageIdx)] = ov;
            overrideRevision.fetch_add (1, std::memory_order_acq_rel);
        }
    }

    PageVisualOverride getPageOverride (int pageIdx) const
    {
        if (pageIdx >= 0 && pageIdx < static_cast<int> (StudioPageId::NumPages))
        {
            const juce::SpinLock::ScopedLockType lock (overrideLock);
            return pageOverrides[static_cast<size_t> (pageIdx)];
        }
        return {};
    }

    uint64_t getOverrideRevision() const noexcept
    {
        return overrideRevision.load (std::memory_order_acquire);
    }

    StudioSnapshot getSnapshot() const
    {
        StudioSnapshot snap;
        snap.activePageIndex = getActivePage();
        snap.activePresetIndex = getActivePreset();
        snap.leftRms = meterLRms.load (std::memory_order_acquire);
        snap.rightRms = meterRRms.load (std::memory_order_acquire);
        snap.leftPeak = meterLPeak.load (std::memory_order_acquire);
        snap.rightPeak = meterRPeak.load (std::memory_order_acquire);
        snap.activeVoices = voiceCount.load (std::memory_order_acquire);
        snap.cpuEcoMode = isCpuEcoMode();

        const juce::SpinLock::ScopedLockType lock (overrideLock);
        snap.pageOverrides = pageOverrides;
        return snap;
    }

private:
    std::atomic<int> activePage { 0 };
    std::atomic<int> activePreset { 0 };
    std::atomic<bool> cpuEco { false };
    std::atomic<float> meterLRms { 0.0f };
    std::atomic<float> meterRRms { 0.0f };
    std::atomic<float> meterLPeak { 0.0f };
    std::atomic<float> meterRPeak { 0.0f };
    std::atomic<int> voiceCount { 0 };
    std::atomic<uint64_t> overrideRevision { 1 };

    mutable juce::SpinLock overrideLock;
    std::array<PageVisualOverride, static_cast<size_t> (StudioPageId::NumPages)> pageOverrides {};
};

} // namespace mbp::core
