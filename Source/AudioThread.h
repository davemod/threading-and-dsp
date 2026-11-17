#pragma once
#include "ExampleProcessor.h"
#include "SampleFile.h"

class AudioThreadProcessor final : public ExampleProcessor
{
public:
    AudioThreadProcessor() : ExampleProcessor("Audio Thread") {}
    void trigger() { pending.fetch_add(1); }
    void prepareToPlay(double rate, int) override { playbackRate = rate; }
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    std::atomic<float> lastLoadMs { 0 }, deadlineMs { 0 };

private:
    struct OneShotSound
    {
        OneShotSound();
        bool render(juce::AudioBuffer<float>&, double playbackRate);
        SampleFile file;
        double position = 0;
    };
    std::array<std::unique_ptr<OneShotSound>, 8> voices;
    std::atomic<int> pending { 0 };
    double playbackRate = 48000;

    // Session exercise: prepare sounds on the pool and exchange ownership.
    juce::ThreadPool loaderPool { 2 };
    juce::SpinLock readyLock, retiredLock;
};
