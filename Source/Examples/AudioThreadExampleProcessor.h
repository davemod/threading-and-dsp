#pragma once
#include "../ExampleProcessor.h"
#include "../SampleFile.h"

class AudioThreadExampleProcessor final : public ExampleProcessor
{
public:
    AudioThreadExampleProcessor() : ExampleProcessor("Audio Thread") {}
    static constexpr int maxVoices = 8;
    void trigger(juce::Point<float> centre);
    float playbackProgress(int slot) const { return voices[slot].progress.load(); }
    juce::Point<float> circleCentre(int slot) const { return voices[slot].centre; }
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
    static constexpr float idle = -2.0f, requested = -1.0f;
    struct Voice
    {
        std::unique_ptr<OneShotSound> sound; // Audio thread only.
        juce::Point<float> centre;           // Message thread only.
        std::atomic<float> progress { idle };
    };
    std::array<Voice, maxVoices> voices;
    double playbackRate = 48000;

    // Session exercise: prepare sounds on the pool and exchange ownership.
    juce::ThreadPool loaderPool { 2 };
    juce::SpinLock readyLock, retiredLock;
};
