#pragma once
#include "ExampleProcessor.h"
#include <juce_dsp/juce_dsp.h>

class PhaserProcessor final : public ExampleProcessor
{
public:
    PhaserProcessor();
    void prepareToPlay(double, int) override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
private:
    juce::AudioParameterFloat* rate;
    juce::AudioParameterFloat* depth;
    juce::dsp::Phaser<float> phaser;
};
