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
    
    // Atomic increment prevents lost updates when both jobs modify the counter.
    std::atomic<int> counter = 0;

    // Alternative atomic implementation:
    // juce::Atomic<int> counter = 0;

    // Deliberately unsafe alternative: concurrent increments cause a data race.
    // int counter = 0;

    // Teaching placeholders for the locking alternatives in inc().
    juce::CriticalSection criticalSection;
    juce::SpinLock spinLock;

    std::atomic<bool> busy { false };
    std::atomic<int> result { -1 }, ready { 0 }, finished { 0 };
    juce::WaitableEvent startGate { true };
    juce::ThreadPool pool { 2 };
};
