#include "ThreadRacesExampleProcessor.h"
#include "ThreadRacesExampleEditor.h"
void ThreadRacesExampleProcessor::inc()
{
    double time;
    {
        // Writes elapsed seconds into time when this scope ends.
        ScopedTimeMeasurement stm{ time };
        for (int i = 0; i < 10000; ++i)
        {
            // With a plain int, enable one lock below to protect each increment.
            // Both jobs must acquire the same lock before accessing the counter.
            // juce::ScopedLock sl{ criticalSection };
            // juce::SpinLock::ScopedLockType sl{ spinLock };
            counter++; // ++counter when using juce::Atomic
        }
    }
    
    // Each job reports its own elapsed time, including scheduling and contention.
    DBG ("Time: " + String (time * 1000.) + " ms");
}

void ThreadRacesExampleProcessor::start()
{
    if (running())
        return;

    counter = 0;
    ready = 0;
    busy = true;
    startGate.reset();
    for (int job = 0; job < 2; ++job)
        pool.addJob([this]
        {
            if (++ready == 2)
                startGate.signal();
            startGate.wait();
            inc();
            // Publish the result after both jobs have completed all 10,000 increments.
            if (finished.fetch_add(1) == 1)
            {
                // result.store (counter); // plain int
                // result.store (counter.get ()); // juce::Atomic
                result.store(counter.load ()); // std::atomic

                finished = 0;
                busy = false;
            }
        });
}

ThreadRacesExampleProcessor::~ThreadRacesExampleProcessor()
{
    startGate.signal();
    pool.removeAllJobs(false, -1);
}

juce::AudioProcessorEditor* ThreadRacesExampleProcessor::createEditor() { return new ThreadRacesExampleEditor(*this); }
