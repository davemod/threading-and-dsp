#pragma once
#include "ExampleProcessor.h"
#include <juce_dsp/juce_dsp.h>

class DelayProcessor final : public ExampleProcessor
{
public:
    DelayProcessor();
    void prepareToPlay(double, int) override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
private:
    juce::AudioParameterFloat* timeMs;
    juce::AudioParameterFloat* mix;
    juce::dsp::DelayLine<float> delay;
    juce::SmoothedValue<float> delaySamples;
    double rate = 48000;
};
