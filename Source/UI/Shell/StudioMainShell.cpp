#include "StudioMainShell.h"
#include "../Theme/TextureSynthesizer.h"
#include <cmath>

namespace mbp::ui
{

StudioMainShell::StudioMainShell (juce::AudioProcessorValueTreeState& apvts,
                                 core::StateStore& store,
                                 ScopeProvider scopeCb,
                                 PresetApplyCallback presetCb)
    : stateStore (store),
      getScopeSamples (std::move (scopeCb)),
      applyPresetIndex (std::move (presetCb)),
      topBar ([this] (int idx) { switchPage (idx); },
              [this] {
                  const int next = (stateStore.getActivePreset() + 1) % presets::FactoryPresets::count();
                  stateStore.setActivePreset (next);
                  if (applyPresetIndex)
                      applyPresetIndex (next);
              }),
      homePage (apvts),
      soundPage (apvts),
      perfPage (apvts),
      settingsPage (apvts, [this] (int targetIdx, const core::PageVisualOverride& ov) {
          stateStore.setPageOverride (targetIdx, ov);
      }),
      pages { &homePage, &soundPage, &perfPage, &settingsPage }
{
    setLookAndFeel (&lookAndFeel);

    addAndMakeVisible (topBar);
    addAndMakeVisible (footerBar);

    for (size_t i = 0; i < pages.size(); ++i)
        addChildComponent (*pages[i]);

    switchPage (stateStore.getActivePage());
    startTimerHz (60);
}

StudioMainShell::~StudioMainShell()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void StudioMainShell::switchPage (int pageIndex)
{
    const int safeIdx = juce::jlimit (0, 3, pageIndex);
    stateStore.setActivePage (safeIdx);
    for (int i = 0; i < 4; ++i)
        pages[static_cast<size_t> (i)]->setVisible (i == safeIdx);
    resized();
    repaint();
}

void StudioMainShell::timerCallback()
{
    const auto snap = stateStore.getSnapshot();
    const int activeIdx = juce::jlimit (0, 3, snap.activePageIndex);
    const auto look = resolvePageLook (snap, activeIdx);

    const float speed = juce::jlimit (0.2f, 3.0f, look.overrideData.animationSpeed);
    animPhase = std::fmod (animPhase + (0.016f * speed), 1.0f);

    lookAndFeel.applyPageLook (look.palette,
                               look.overrideData.knobStyle,
                               look.overrideData.glowIntensity,
                               look.overrideData.glassIntensity,
                               look.overrideData.enable3DGlass,
                               animPhase);
    topBar.updateState (activeIdx,
                        presets::FactoryPresets::nameAt (snap.activePresetIndex),
                        look.palette,
                        look.overrideData.glassIntensity,
                        look.overrideData.enable3DGlass);
    footerBar.updateState (snap, look.palette);

    std::array<float, 128> scopeData {};
    if (getScopeSamples)
        scopeData = getScopeSamples();

    pages[static_cast<size_t> (activeIdx)]->applySnapshotAndAnimation (snap, look, animPhase, scopeData);
    repaint();
}

void StudioMainShell::paint (juce::Graphics& g)
{
    const auto snap = stateStore.getSnapshot();
    const int activeIdx = juce::jlimit (0, 3, snap.activePageIndex);
    const auto look = resolvePageLook (snap, activeIdx);
    const auto& ov = look.overrideData;

    TextureSynthesizer::drawStudioSurface (g,
                                           getLocalBounds().toFloat(),
                                           look.palette,
                                           ov.textureDensity,
                                           ov.layerDepth,
                                           ov.gradientRichness,
                                           ov.showGridOverlay);
}

void StudioMainShell::resized()
{
    auto area = getLocalBounds();
    topBar.setBounds (area.removeFromTop (44));
    footerBar.setBounds (area.removeFromBottom (28));

    for (auto* p : pages)
        p->setBounds (area);
}

} // namespace mbp::ui
