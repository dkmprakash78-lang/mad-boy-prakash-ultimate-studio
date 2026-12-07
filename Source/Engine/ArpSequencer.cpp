#include "ArpSequencer.h"

namespace mbp::engine
{

void ArpSequencer::prepare (double sampleRate)
{
    sr = juce::jmax (1.0, sampleRate);
    reset();
}

void ArpSequencer::reset()
{
    phaseAccumulator = 0.0;
    stepPhase = 0.0f;
    currentStep = 0;
    activeNote = -1;
}

void ArpSequencer::processBlock (int numSamples, float rateHz, float gateRatio,
                                  juce::MidiBuffer& midiMessages, int currentVelocity)
{
    const double safeRate = juce::jlimit (0.5, 24.0, static_cast<double> (rateHz));
    const double samplesPerStep = sr / safeRate;
    const double gateSamples = samplesPerStep * juce::jlimit (0.05, 0.95, static_cast<double> (gateRatio));

    for (int i = 0; i < numSamples; ++i)
    {
        if (activeNote >= 0 && phaseAccumulator >= gateSamples)
        {
            midiMessages.addEvent (juce::MidiMessage::noteOff (1, activeNote), i);
            activeNote = -1;
        }

        if (phaseAccumulator >= samplesPerStep)
        {
            phaseAccumulator -= samplesPerStep;
            currentStep = (currentStep + 1) % static_cast<int> (scaleOffsets.size());
            const int note = 60 + scaleOffsets[static_cast<size_t> (currentStep)];
            midiMessages.addEvent (juce::MidiMessage::noteOn (1, note, static_cast<juce::uint8> (currentVelocity)), i);
            activeNote = note;
        }

        stepPhase = static_cast<float> (juce::jlimit (0.0, 1.0, phaseAccumulator / samplesPerStep));
        phaseAccumulator += 1.0;
    }
}

} // namespace mbp::engine
