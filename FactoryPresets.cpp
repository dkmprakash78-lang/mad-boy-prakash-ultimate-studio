#include "FactoryPresets.h"
#include "../Core/ParameterIds.h"

namespace mbp::presets
{

int FactoryPresets::count() noexcept
{
    return 3;
}

juce::String FactoryPresets::nameAt (int index)
{
    switch (index % count())
    {
        case 0:  return "Studio Warmth";
        case 1:  return "Emerald Pulse";
        default: return "Analog Punch";
    }
}

void FactoryPresets::applyPreset (int index, juce::AudioProcessorValueTreeState& apvts)
{
    auto setParam = [&] (const char* id, float val)
    {
        if (auto* p = apvts.getParameter (id))
            p->setValueNotifyingHost (p->convertTo0to1 (val));
    };

    switch (index % count())
    {
        case 0:
            setParam (params::kMasterGain, 0.0f);
            setParam (params::kOscMorph, 0.35f);
            setParam (params::kSubLevel, 0.45f);
            setParam (params::kFilterCutoff, 2800.0f);
            setParam (params::kFilterReso, 0.25f);
            setParam (params::kDriveAmount, 0.20f);
            setParam (params::kStereoWidth, 1.0f);
            break;

        case 1:
            setParam (params::kMasterGain, -1.0f);
            setParam (params::kOscMorph, 0.72f);
            setParam (params::kSubLevel, 0.55f);
            setParam (params::kFilterCutoff, 5200.0f);
            setParam (params::kFilterReso, 0.42f);
            setParam (params::kDriveAmount, 0.35f);
            setParam (params::kStereoWidth, 1.25f);
            break;

        default:
            setParam (params::kMasterGain, -0.5f);
            setParam (params::kOscMorph, 0.55f);
            setParam (params::kSubLevel, 0.70f);
            setParam (params::kFilterCutoff, 1950.0f);
            setParam (params::kFilterReso, 0.50f);
            setParam (params::kDriveAmount, 0.55f);
            setParam (params::kStereoWidth, 1.10f);
            break;
    }
}

} // namespace mbp::presets
