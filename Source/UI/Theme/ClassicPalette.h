#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"

namespace mbp::ui
{

struct PageThemeColors
{
    juce::Colour bgTop;
    juce::Colour bgMid;
    juce::Colour bgBottom;
    juce::Colour panelFill;
    juce::Colour panelBorder;
    juce::Colour glassTint;
    juce::Colour accentPrimary;
    juce::Colour accentSecondary;
    juce::Colour textPrimary;
    juce::Colour textMuted;
    juce::Colour meterGreen;
    juce::Colour meterAmber;
    juce::Colour meterRed;
};

inline PageThemeColors getThemeForPreset (core::SurfaceStylePreset preset) noexcept
{
    switch (preset)
    {
        case core::SurfaceStylePreset::WarmAnalogAmber:
            return {
                juce::Colour (0xff231811),
                juce::Colour (0xff17100b),
                juce::Colour (0xff0c0806),
                juce::Colour (0xff291e17),
                juce::Colour (0xff634934),
                juce::Colour (0xffffd394),
                juce::Colour (0xfff0a84c),
                juce::Colour (0xffffdb8a),
                juce::Colour (0xfff8efe2),
                juce::Colour (0xffbfa990),
                juce::Colour (0xff72cc96),
                juce::Colour (0xfff0a84c),
                juce::Colour (0xffe65a47)
            };

        case core::SurfaceStylePreset::EmeraldStudioConsole:
            return {
                juce::Colour (0xff112527),
                juce::Colour (0xff0b191a),
                juce::Colour (0xff060d0e),
                juce::Colour (0xff152c2f),
                juce::Colour (0xff2f6166),
                juce::Colour (0xff8cf7e0),
                juce::Colour (0xff2ceaa8),
                juce::Colour (0xff56dcff),
                juce::Colour (0xffeffcf9),
                juce::Colour (0xff9ec7c2),
                juce::Colour (0xff2ceaa8),
                juce::Colour (0xfff5c451),
                juce::Colour (0xffff5964)
            };

        case core::SurfaceStylePreset::VintageIvorySlate:
            return {
                juce::Colour (0xff292e36),
                juce::Colour (0xff1e2228),
                juce::Colour (0xff121519),
                juce::Colour (0xff313842),
                juce::Colour (0xff5f6b7a),
                juce::Colour (0xfff7e2b2),
                juce::Colour (0xffe0ba69),
                juce::Colour (0xff82b9dc),
                juce::Colour (0xfff5f7fa),
                juce::Colour (0xffb4bec9),
                juce::Colour (0xff57be8e),
                juce::Colour (0xffe0ba69),
                juce::Colour (0xffde5753)
            };

        case core::SurfaceStylePreset::BrushedGunmetal:
        default:
            return {
                juce::Colour (0xff1e232c),
                juce::Colour (0xff151920),
                juce::Colour (0xff0b0d11),
                juce::Colour (0xff232934),
                juce::Colour (0xff445066),
                juce::Colour (0xffa8dcff),
                juce::Colour (0xff4cc2ff),
                juce::Colour (0xffffb84d),
                juce::Colour (0xfff4f7fc),
                juce::Colour (0xff9faac0),
                juce::Colour (0xff4ce090),
                juce::Colour (0xffffb84d),
                juce::Colour (0xffff4d5a)
            };
    }
}

} // namespace mbp::ui
