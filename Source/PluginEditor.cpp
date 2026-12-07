#include "PluginProcessor.h"
#include "PluginEditor.h"

MadBoyPrakashAudioProcessorEditor::MadBoyPrakashAudioProcessorEditor (MadBoyPrakashAudioProcessor& p)
    : AudioProcessorEditor (&p),
      audioProcessor (p),
      mainShell (p.apvts,
                 p.stateStore,
                 [&p] { return p.copyScopeBuffer(); },
                 [&p] (int presetIdx) { p.setCurrentProgram (presetIdx); })
{
    setSize (920, 560);
    setResizable (true, true);
    setResizeLimits (760, 460, 1600, 1000);
    addAndMakeVisible (mainShell);
}

void MadBoyPrakashAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff0b0d11));
}

void MadBoyPrakashAudioProcessorEditor::resized()
{
    mainShell.setBounds (getLocalBounds());
}
