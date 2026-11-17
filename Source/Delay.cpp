#include "Delay.h"

DelayProcessor::DelayProcessor() : ExampleProcessor("Delay")
{
    addParameter(timeMs = new juce::AudioParameterFloat({"time", 1}, "Time (ms)", 1.0f, 1000.0f, 280.0f));
    addParameter(mix = new juce::AudioParameterFloat({"mix", 1}, "Mix", 0.0f, 1.0f, 0.4f));
}

void DelayProcessor::prepareToPlay(double sampleRate, int blockSize)
{
    rate = sampleRate;
    delay.setMaximumDelayInSamples(static_cast<int>(std::ceil(rate)));
    delay.prepare({rate, static_cast<juce::uint32>(blockSize),
                   static_cast<juce::uint32>(getTotalNumOutputChannels())});
    delaySamples.reset(rate, 0.02);
    delaySamples.setCurrentAndTargetValue(static_cast<float>(rate * timeMs->get() / 1000));
}

void DelayProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    delaySamples.setTargetValue(static_cast<float>(rate * timeMs->get() / 1000));
    const float wet = mix->get();
    for (int i = 0; i < audio.getNumSamples(); ++i)
    {
        const float length = delaySamples.getNextValue();
        for (int ch = 0; ch < audio.getNumChannels(); ++ch)
        {
            const float dry = audio.getSample(ch, i);
            delay.pushSample(ch, dry);
            const float echo = delay.popSample(ch, length);
            audio.setSample(ch, i, dry + wet * (echo - dry));
        }
    }
}
