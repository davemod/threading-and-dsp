#pragma once
#include "ExampleProcessor.h"

class ThreadRacesProcessor final : public ExampleProcessor
{
public:
    ThreadRacesProcessor() : ExampleProcessor("Thread Races and Deadlocks") {}
    ~ThreadRacesProcessor() override;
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
