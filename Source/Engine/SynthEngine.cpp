#include "SynthEngine.h"
#include <cmath>

namespace mbp::engine
{

void SynthEngine::prepare (const juce::dsp::ProcessSpec& spec)
{
    currentSampleRate = juce::jmax (1.0, spec.sampleRate);

    filterL.prepare (spec);
    filterR.prepare (spec);
    filterL.setType (juce::dsp::StateVariableTPTFilterType::lowpass);
    filterR.setType (juce::dsp::StateVariableTPTFilterType::lowpass);

    arp.prepare (currentSampleRate);
    scopeBuffer.fill (0.0f);
    reset();
}

void SynthEngine::reset()
{
    phaseA = 0.0;
    phaseB = 0.0;
    phaseSub = 0.0;
    envLevel = 0.0f;
    activeVoices = 0;
    gateHeld = false;
    filterL.reset();
    filterR.reset();
    arp.reset();
}

float SynthEngine::getScopeSample (int index) const noexcept
{
    if (index < 0 || index >= kScopeSize)
        return 0.0f;

    const int idx = (scopeWriteIndex + index) % kScopeSize;
    return scopeBuffer[static_cast<size_t> (idx)];
}

void SynthEngine::renderNextBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages,
                                   float masterGainDb, float morph, float subLevel,
                                   float cutoffHz, float resonance, float driveAmount,
                                   float stereoWidth, float arpRateHz, float arpGate,
                                   bool arpEnabled)
{
    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    juce::MidiBuffer workingMidi;
    for (const auto metadata : midiMessages)
        workingMidi.addEvent (metadata.getMessage(), metadata.samplePosition);

    if (arpEnabled)
        arp.processBlock (numSamples, arpRateHz, arpGate, workingMidi);

    filterL.setCutoffFrequency (juce::jlimit (40.0f, 18000.0f, cutoffHz));
    filterR.setCutoffFrequency (juce::jlimit (40.0f, 18000.0f, cutoffHz * (1.0f + 0.08f * (stereoWidth - 1.0f))));
    filterL.setResonance (juce::jlimit (0.1f, 0.95f, resonance));
    filterR.setResonance (juce::jlimit (0.1f, 0.95f, resonance));

    const float gainLinear = juce::Decibels::decibelsToGain (masterGainDb);
    const float driveGain = 1.0f + driveAmount * 5.0f;
    const double detuneRatio = 1.004 + morph * 0.012;

    auto midiIt = workingMidi.cbegin();

    for (int i = 0; i < numSamples; ++i)
    {
        while (midiIt != workingMidi.cend() && (*midiIt).samplePosition <= i)
        {
            const auto msg = (*midiIt).getMessage();
            if (msg.isNoteOn() && msg.getVelocity() > 0)
            {
                currentFreq = juce::MidiMessage::getMidiNoteInHertz (msg.getNoteNumber());
                gateHeld = true;
                activeVoices = juce::jmin (16, activeVoices + 1);
            }
            else if (msg.isNoteOff() || (msg.isNoteOn() && msg.getVelocity() == 0))
            {
                gateHeld = false;
                activeVoices = juce::jmax (0, activeVoices - 1);
            }
            ++midiIt;
        }

        const float targetEnv = gateHeld ? 1.0f : 0.0f;
        const float coeff = gateHeld ? 0.002f : 0.0005f;
        envLevel += (targetEnv - envLevel) * coeff;

        const double incA = (juce::MathConstants<double>::twoPi * currentFreq) / currentSampleRate;
        const double incB = incA * detuneRatio;
        const double incSub = incA * 0.5;

        const float oscA = static_cast<float> (std::sin (phaseA));
        const float oscB = static_cast<float> (2.0 * (phaseB / juce::MathConstants<double>::twoPi) - 1.0);
        const float oscSub = static_cast<float> (std::sin (phaseSub));

        phaseA = std::fmod (phaseA + incA, juce::MathConstants<double>::twoPi);
        phaseB = std::fmod (phaseB + incB, juce::MathConstants<double>::twoPi);
        phaseSub = std::fmod (phaseSub + incSub, juce::MathConstants<double>::twoPi);

        float mixed = ((1.0f - morph) * oscA + morph * oscB) * 0.45f + oscSub * subLevel * 0.35f;
        mixed *= envLevel;

        if (driveAmount > 0.001f)
            mixed = std::tanh (mixed * driveGain) / std::tanh (driveGain);

        float lSample = filterL.processSample (0, mixed);
        float rSample = numChannels > 1 ? filterR.processSample (0, mixed * (0.85f + 0.15f * morph)) : lSample;

        const float mid = 0.5f * (lSample + rSample);
        const float side = 0.5f * (lSample - rSample) * stereoWidth;

        lSample = (mid + side) * gainLinear;
        rSample = (mid - side) * gainLinear;

        if (numChannels > 0)
            buffer.setSample (0, i, lSample);
        if (numChannels > 1)
            buffer.setSample (1, i, rSample);

        if ((i & 7) == 0)
        {
            scopeBuffer[static_cast<size_t> (scopeWriteIndex)] = juce::jlimit (-1.0f, 1.0f, 0.5f * (lSample + rSample));
            scopeWriteIndex = (scopeWriteIndex + 1) % kScopeSize;
        }
    }
}

} // namespace mbp::engine
