#pragma once
#include "../ExampleProcessor.h"
using namespace juce;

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
    
    // juce::Atomic<int> counter = 0; // Deliberate classroom data race. Only the two jobs touch it during a run.
    std::atomic<int> counter = 0;
    // int counter = 0;

    juce::CriticalSection criticalSection;
    juce::SpinLock spinLock;

    // int counter = 0;

    std::atomic<bool> busy { false };
    std::atomic<int> result { -1 }, ready { 0 }, finished { 0 };
    juce::WaitableEvent startGate { true };
    juce::ThreadPool pool { 2 };
};
