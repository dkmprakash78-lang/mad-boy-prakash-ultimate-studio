#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Core/ParameterIds.h"

MadBoyPrakashAudioProcessor::MadBoyPrakashAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
#else
     :
#endif
       apvts (*this, nullptr, "STUDIO_STATE", mbp::core::StateStore::createParameterLayout())
{
}

const juce::String MadBoyPrakashAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MadBoyPrakashAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MadBoyPrakashAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MadBoyPrakashAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MadBoyPrakashAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MadBoyPrakashAudioProcessor::getNumPrograms()
{
    return mbp::presets::FactoryPresets::count();
}

int MadBoyPrakashAudioProcessor::getCurrentProgram()
{
    return stateStore.getActivePreset();
}

void MadBoyPrakashAudioProcessor::setCurrentProgram (int index)
{
    const int safeIdx = juce::jlimit (0, mbp::presets::FactoryPresets::count() - 1, index);
    stateStore.setActivePreset (safeIdx);
    mbp::presets::FactoryPresets::applyPreset (safeIdx, apvts);
}

const juce::String MadBoyPrakashAudioProcessor::getProgramName (int index)
{
    return mbp::presets::FactoryPresets::nameAt (index);
}

void MadBoyPrakashAudioProcessor::changeProgramName (int, const juce::String&)
{
}

void MadBoyPrakashAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (juce::jmax (1, samplesPerBlock));
    spec.numChannels = static_cast<juce::uint32> (juce::jmax (1, getTotalNumOutputChannels()));
    synthEngine.prepare (spec);
}

void MadBoyPrakashAudioProcessor::releaseResources()
{
    synthEngine.reset();
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MadBoyPrakashAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    return true;
}
#endif

void MadBoyPrakashAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    const float masterGain = apvts.getRawParameterValue (mbp::params::kMasterGain)->load();
    const float morph      = apvts.getRawParameterValue (mbp::params::kOscMorph)->load();
    const float subLevel   = apvts.getRawParameterValue (mbp::params::kSubLevel)->load();
    const float cutoff     = apvts.getRawParameterValue (mbp::params::kFilterCutoff)->load();
    const float reso       = apvts.getRawParameterValue (mbp::params::kFilterReso)->load();
    const float drive      = apvts.getRawParameterValue (mbp::params::kDriveAmount)->load();
    const float width      = apvts.getRawParameterValue (mbp::params::kStereoWidth)->load();
    const float arpRate    = apvts.getRawParameterValue (mbp::params::kArpRateHz)->load();
    const float arpGate    = apvts.getRawParameterValue (mbp::params::kArpGate)->load();

    synthEngine.renderNextBlock (buffer, midiMessages, masterGain, morph, subLevel,
                                 cutoff, reso, drive, width, arpRate, arpGate, false);

    float lRms = 0.0f, rRms = 0.0f, lPeak = 0.0f, rPeak = 0.0f;
    const int numSamples = buffer.getNumSamples();
    if (numSamples > 0)
    {
        if (buffer.getNumChannels() > 0)
        {
            lRms = buffer.getRMSLevel (0, 0, numSamples);
            lPeak = buffer.getMagnitude (0, 0, numSamples);
        }
        if (buffer.getNumChannels() > 1)
        {
            rRms = buffer.getRMSLevel (1, 0, numSamples);
            rPeak = buffer.getMagnitude (1, 0, numSamples);
        }
        else
        {
            rRms = lRms;
            rPeak = lPeak;
        }
    }

    stateStore.updateMeterAndVoices (lRms, rRms, lPeak, rPeak, synthEngine.getActiveVoiceCount());
}

std::array<float, 128> MadBoyPrakashAudioProcessor::copyScopeBuffer() const
{
    std::array<float, 128> out {};
    for (int i = 0; i < 128; ++i)
        out[static_cast<size_t> (i)] = synthEngine.getScopeSample (i);
    return out;
}

bool MadBoyPrakashAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* MadBoyPrakashAudioProcessor::createEditor()
{
    return new MadBoyPrakashAudioProcessorEditor (*this);
}

void MadBoyPrakashAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MadBoyPrakashAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MadBoyPrakashAudioProcessor();
}
