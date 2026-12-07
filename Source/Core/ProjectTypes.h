#pragma once
#include <JuceHeader.h>
#include <array>
#include <cstdint>

namespace mbp::core
{

enum class StudioPageId : int
{
    Home = 0,
    Sound = 1,
    Performance = 2,
    PageSettings = 3,
    NumPages = 4
};

enum class SurfaceStylePreset : int
{
    BrushedGunmetal = 0,
    WarmAnalogAmber = 1,
    EmeraldStudioConsole = 2,
    VintageIvorySlate = 3
};

enum class KnobCapStyle : int
{
    MachinedHalo = 0,
    ClassicPointerCap = 1,
    DualRingOrb = 2
};

enum class TextureDensity : int
{
    Subtle = 0,
    Balanced = 1,
    RichGrain = 2
};

struct PageVisualOverride
{
    bool customEnabled { false };
    SurfaceStylePreset surfacePreset { SurfaceStylePreset::BrushedGunmetal };
    KnobCapStyle knobStyle { KnobCapStyle::MachinedHalo };
    TextureDensity textureDensity { TextureDensity::Balanced };
    float glowIntensity { 0.88f };
    float layerDepth { 0.85f };
    float glassIntensity { 0.78f };
    float gradientRichness { 0.85f };
    float animationSpeed { 1.0f };
    bool showGridOverlay { true };
    bool enable3DGlass { true };
};

struct StudioSnapshot
{
    int activePageIndex { 0 };
    int activePresetIndex { 0 };
    float masterGainDb { 0.0f };
    float leftRms { 0.0f };
    float rightRms { 0.0f };
    float leftPeak { 0.0f };
    float rightPeak { 0.0f };
    int activeVoices { 0 };
    bool cpuEcoMode { false };
    std::array<PageVisualOverride, static_cast<size_t> (StudioPageId::NumPages)> pageOverrides {};
};

} // namespace mbp::core
