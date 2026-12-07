#pragma once
#include <JuceHeader.h>
#include "ArpSequencer.h"

namespace mbp::engine
{

class SynthEngine
{
public:
    void prepare (const juce::dsp::ProcessSpec& spec);
    void reset();
    void renderNextBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages,
                        float masterGainDb, float morph, float subLevel,
                        float cutoffHz, float resonance, float driveAmount,
                        float stereoWidth, float arpRateHz, float arpGate,
                        bool arpEnabled);

    int getActiveVoiceCount() const noexcept { return activeVoices; }
    float getScopeSample (int index) const noexcept;

private:
    double currentSampleRate { 44100.0 };
    double phaseA { 0.0 };
    double phaseB { 0.0 };
    double phaseSub { 0.0 };
    double currentFreq { 220.0 };
    float envLevel { 0.0f };
    int activeVoices { 0 };
    bool gateHeld { false };

    juce::dsp::StateVariableTPTFilter<float> filterL;
    juce::dsp::StateVariableTPTFilter<float> filterR;
    ArpSequencer arp;

    static constexpr int kScopeSize = 128;
    std::array<float, kScopeSize> scopeBuffer {};
    int scopeWriteIndex { 0 };
};

} // namespace mbp::engine
