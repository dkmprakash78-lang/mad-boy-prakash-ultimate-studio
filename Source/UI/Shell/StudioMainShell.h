#pragma once
#include <JuceHeader.h>
#include "../../Core/StateStore.h"
#include "../../Presets/FactoryPresets.h"
#include "../Theme/ProLookAndFeel.h"
#include "../Pages/StudioHomePage.h"
#include "../Pages/SynthSoundPage.h"
#include "../Pages/SeqPerformancePage.h"
#include "../Pages/PageCustomizationSettingsPage.h"
#include "StudioTopBar.h"
#include "StudioFooterBar.h"
#include <array>
#include <functional>

namespace mbp::ui
{

class StudioMainShell : public juce::Component,
                        private juce::Timer
{
public:
    using ScopeProvider = std::function<std::array<float, 128>()>;
    using PresetApplyCallback = std::function<void (int)>;

    StudioMainShell (juce::AudioProcessorValueTreeState& apvts,
                     core::StateStore& store,
                     ScopeProvider scopeCb,
                     PresetApplyCallback presetCb);

    ~StudioMainShell() override;

    void resized() override;
    void paint (juce::Graphics& g) override;

private:
    void timerCallback() override;
    void switchPage (int pageIndex);

    core::StateStore& stateStore;
    ScopeProvider getScopeSamples;
    PresetApplyCallback applyPresetIndex;

    ProLookAndFeel lookAndFeel;
    StudioTopBar topBar;
    StudioFooterBar footerBar;

    StudioHomePage homePage;
    SynthSoundPage soundPage;
    SeqPerformancePage perfPage;
    PageCustomizationSettingsPage settingsPage;

    std::array<IStudioPage*, 4> pages;
    float animPhase { 0.0f };
};

} // namespace mbp::ui
