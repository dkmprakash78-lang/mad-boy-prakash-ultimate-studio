#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"
#include "../Theme/ClassicPalette.h"
#include <array>
#include <functional>

namespace mbp::ui
{

class StudioTopBar : public juce::Component
{
public:
    using OnPageSelected = std::function<void (int)>;
    using OnPresetCycle = std::function<void()>;

    StudioTopBar (OnPageSelected pageCb, OnPresetCycle presetCb)
        : onPageSelected (std::move (pageCb)), onPresetCycle (std::move (presetCb))
    {
        const std::array<const char*, 4> labels { "HOME", "SOUND", "PERFORM", "PAGE LOOK" };
        for (int i = 0; i < 4; ++i)
        {
            auto& btn = pageButtons[static_cast<size_t> (i)];
            btn.setButtonText (labels[static_cast<size_t> (i)]);
            btn.setRadioGroupId (1001);
            btn.setClickingTogglesState (true);
            btn.onClick = [this, i] {
                if (onPageSelected)
                    onPageSelected (i);
            };
            addAndMakeVisible (btn);
        }
        pageButtons[0].setToggleState (true, juce::dontSendNotification);

        presetBtn.setButtonText ("PRESET NEXT");
        presetBtn.onClick = [this] {
            if (onPresetCycle)
                onPresetCycle();
        };
        addAndMakeVisible (presetBtn);
    }

    void updateState (int activePage, const juce::String& presetName,
                      const PageThemeColors& colors, float glassIntensity = 0.78f, bool enable3DGlass = true)
    {
        theme = colors;
        currentPresetName = presetName;
        glass = glassIntensity;
        glassEnabled = enable3DGlass;
        for (int i = 0; i < 4; ++i)
            pageButtons[static_cast<size_t> (i)].setToggleState (i == activePage, juce::dontSendNotification);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        auto b = getLocalBounds().toFloat();
        juce::ColourGradient hdrGrad (theme.panelFill.brighter (0.12f), b.getTopLeft(),
                                      theme.bgBottom.withAlpha (0.96f), b.getBottomLeft(), false);
        g.setGradientFill (hdrGrad);
        g.fillRect (b);

        if (glassEnabled && glass > 0.01f)
        {
            g.setColour (theme.glassTint.withAlpha (0.07f * glass));
            g.fillRect (b.withHeight (b.getHeight() * 0.45f));
        }

        g.setColour (theme.panelBorder);
        g.drawHorizontalLine (getHeight() - 1, 0.0f, b.getWidth());

        g.setColour (juce::Colours::black.withAlpha (0.65f));
        g.setFont (juce::FontOptions (14.0f, juce::Font::bold));
        g.drawText ("MAD BOY PRAKASH - ULTIMATE STUDIO", 16, 1, 320, getHeight(), juce::Justification::centredLeft);

        g.setColour (theme.accentPrimary);
        g.drawText ("MAD BOY PRAKASH - ULTIMATE STUDIO", 16, 0, 320, getHeight(), juce::Justification::centredLeft);

        g.setColour (theme.textMuted);
        g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
        g.drawText ("PATCH: " + currentPresetName, getWidth() - 250, 0, 130, getHeight(), juce::Justification::centredRight);
    }

    void resized() override
    {
        const int navStartX = 340;
        const int navW = 86;
        for (int i = 0; i < 4; ++i)
            pageButtons[static_cast<size_t> (i)].setBounds (navStartX + i * (navW + 6), 8, navW, getHeight() - 16);

        presetBtn.setBounds (getWidth() - 110, 8, 98, getHeight() - 16);
    }

private:
    OnPageSelected onPageSelected;
    OnPresetCycle onPresetCycle;
    std::array<juce::TextButton, 4> pageButtons;
    juce::TextButton presetBtn;
    juce::String currentPresetName { "Studio Warmth" };
    float glass { 0.78f };
    bool glassEnabled { true };
    PageThemeColors theme { getThemeForPreset (core::SurfaceStylePreset::BrushedGunmetal) };
};

} // namespace mbp::ui
