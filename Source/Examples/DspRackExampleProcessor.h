#pragma once
#include "../ExampleProcessor.h"

class DspRackExampleProcessor final : public ExampleProcessor
{
public:
    DspRackExampleProcessor() : ExampleProcessor("juce dsp") {}
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    void load(int slot, const juce::String& effect);
    std::shared_ptr<ExampleProcessor> getSlot(int slot) const;
    juce::ValueTree save() const;
    void restore(const juce::ValueTree&);
private:
    void prepare(ExampleProcessor&);
    mutable juce::CriticalSection lock;
    std::array<std::shared_ptr<ExampleProcessor>, 3> slots;
    double sampleRate = 0;
    int blockSize = 0;
};
