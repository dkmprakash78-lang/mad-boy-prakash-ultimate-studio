#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "UI/Shell/StudioMainShell.h"

class MadBoyPrakashAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit MadBoyPrakashAudioProcessorEditor (MadBoyPrakashAudioProcessor&);
    ~MadBoyPrakashAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    MadBoyPrakashAudioProcessor& audioProcessor;
    mbp::ui::StudioMainShell mainShell;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MadBoyPrakashAudioProcessorEditor)
};
