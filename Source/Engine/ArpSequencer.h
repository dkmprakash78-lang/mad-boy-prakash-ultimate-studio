#pragma once
#include <JuceHeader.h>
#include <array>

namespace mbp::engine
{

class ArpSequencer
{
public:
    void prepare (double sampleRate);
    void reset();
    void processBlock (int numSamples, float rateHz, float gateRatio,
                       juce::MidiBuffer& midiMessages, int currentVelocity = 96);

    int getCurrentStep() const noexcept { return currentStep; }
    float getStepPhase() const noexcept { return stepPhase; }

private:
    double sr { 44100.0 };
    double phaseAccumulator { 0.0 };
    float stepPhase { 0.0f };
    int currentStep { 0 };
    int activeNote { -1 };
    const std::array<int, 8> scaleOffsets { 0, 2, 4, 7, 9, 12, 9, 7 };
};

} // namespace mbp::engine
