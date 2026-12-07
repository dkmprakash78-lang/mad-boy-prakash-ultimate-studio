#pragma once
#include <JuceHeader.h>
#include "../../Core/ProjectTypes.h"
#include "../Theme/PageLookConfig.h"
#include <array>

namespace mbp::ui
{

class IStudioPage : public juce::Component
{
public:
    ~IStudioPage() override = default;
    virtual core::StudioPageId getPageId() const noexcept = 0;
    virtual juce::String getPageTitle() const = 0;
    virtual void applySnapshotAndAnimation (const core::StudioSnapshot& snapshot,
                                            const ResolvedPageLook& look,
                                            float animPhase,
                                            const std::array<float, 128>& scopeSamples) = 0;
};

} // namespace mbp::ui
