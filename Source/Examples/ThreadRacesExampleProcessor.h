#pragma once
#include "../ExampleProcessor.h"

class ThreadRacesExampleProcessor final : public ExampleProcessor
{
public:
    ThreadRacesExampleProcessor() : ExampleProcessor("Thread Races and Deadlocks") {}
    ~ThreadRacesExampleProcessor() override;
    void start();
    bool running() const { return busy.load(); }
    int lastResult() const { return result.load(); }
    juce::AudioProcessorEditor* createEditor() override;

private:
    void inc();
    int counter = 0; // Deliberate classroom data race. Only the two jobs touch it during a run.
    std::atomic<bool> busy { false };
    std::atomic<int> result { -1 }, ready { 0 }, finished { 0 };
    juce::WaitableEvent startGate { true };
    juce::ThreadPool pool { 2 };
};
