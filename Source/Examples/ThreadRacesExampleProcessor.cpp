#include "ThreadRacesExampleProcessor.h"
#include "ThreadRacesExampleEditor.h"

void ThreadRacesExampleProcessor::inc()
{
    for (int i = 0; i < 10000; ++i)
        counter++;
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
            // Publish the result after both increments have finished.
            if (finished.fetch_add(1) == 1)
            {
                result.store(counter);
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
