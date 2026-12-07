#pragma once
#include <JuceHeader.h>

namespace mbp::presets
{

class FactoryPresets
{
public:
    static int count() noexcept;
    static juce::String nameAt (int index);
    static void applyPreset (int index, juce::AudioProcessorValueTreeState& apvts);
};

} // namespace mbp::presets
