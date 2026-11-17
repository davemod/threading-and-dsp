#pragma once
#include <juce_audio_utils/juce_audio_utils.h>

// Common JUCE boilerplate. Each lesson overrides only the callbacks it teaches.
class ExampleProcessor : public juce::AudioProcessor
{
public:
    explicit ExampleProcessor(juce::String title)
        : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo())
                                          .withOutput("Output", juce::AudioChannelSet::stereo())),
          name(std::move(title)) {}

    const juce::String getName() const override { return name; }
    bool isBusesLayoutSupported(const BusesLayout& layout) const override
    {
        const auto outputs = layout.getMainOutputChannelSet();
        return outputs == layout.getMainInputChannelSet()
            && (outputs == juce::AudioChannelSet::mono() || outputs == juce::AudioChannelSet::stereo());
    }
    void prepareToPlay(double, int) override {}
    void releaseResources() override {}
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0; }
    bool hasEditor() const override { return true; }
    juce::AudioProcessorEditor* createEditor() override { return new juce::GenericAudioProcessorEditor(*this); }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override {}
    void setStateInformation(const void*, int) override {}

private:
    juce::String name;
};
