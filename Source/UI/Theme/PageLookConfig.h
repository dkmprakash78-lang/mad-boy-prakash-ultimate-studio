#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"
#include "ClassicPalette.h"

namespace mbp::ui
{

struct ResolvedPageLook
{
    core::PageVisualOverride overrideData;
    PageThemeColors palette;
};

inline ResolvedPageLook resolvePageLook (const core::StudioSnapshot& snapshot, int pageIndex)
{
    ResolvedPageLook resolved;
    const int safeIdx = juce::jlimit (0, static_cast<int> (core::StudioPageId::NumPages) - 1, pageIndex);
    resolved.overrideData = snapshot.pageOverrides[static_cast<size_t> (safeIdx)];
    resolved.palette = getThemeForPreset (resolved.overrideData.surfacePreset);
    return resolved;
}

} // namespace mbp::ui
