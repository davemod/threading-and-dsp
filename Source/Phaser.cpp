#include "Phaser.h"

PhaserProcessor::PhaserProcessor() : ExampleProcessor("Phaser")
{
    addParameter(rate = new juce::AudioParameterFloat({"rate", 1}, "Rate (Hz)", 0.1f, 8.0f, 0.6f));
    addParameter(depth = new juce::AudioParameterFloat({"depth", 1}, "Depth", 0.0f, 1.0f, 0.75f));
}

void PhaserProcessor::prepareToPlay(double sampleRate, int blockSize)
{
    phaser.prepare({sampleRate, static_cast<juce::uint32>(blockSize),
                    static_cast<juce::uint32>(getTotalNumOutputChannels())});
}

void PhaserProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    phaser.setRate(rate->get());
    phaser.setDepth(depth->get());
    juce::dsp::AudioBlock<float> block(audio);
    phaser.process(juce::dsp::ProcessContextReplacing<float>(block));
}
