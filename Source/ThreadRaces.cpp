#include "ThreadRaces.h"

void ThreadRacesProcessor::inc()
{
    for (int i = 0; i < 10000; ++i)
        counter++;
}

void ThreadRacesProcessor::start()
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

ThreadRacesProcessor::~ThreadRacesProcessor()
{
    startGate.signal();
    pool.removeAllJobs(false, -1);
}

namespace
{
class RaceEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit RaceEditor(ThreadRacesProcessor& p) : AudioProcessorEditor(p), processor(p)
    {
        addAndMakeVisible(start);
        start.onClick = [this] { processor.start(); update(); };
        startTimerHz(25);
        update();
    }
    void resized() override { start.setBounds(getWidth() / 2 - 60, getHeight() / 2 + 30, 120, 34); }
    void paint(juce::Graphics& g) override
    {
        g.setColour(juce::Colours::white);
        g.setFont(30.0f);
        g.drawText(value, 0, getHeight() / 2 - 44, getWidth(), 40, juce::Justification::centred);
        g.setFont(16.0f);
        g.drawText("Expected 20,000", 0, getHeight() / 2, getWidth(), 24, juce::Justification::centred);
    }
private:
    void timerCallback() override { update(); }
    void update()
    {
        auto busy = processor.running();
        start.setEnabled(!busy);
        value = busy ? "Running..." : juce::String(juce::jmax(0, processor.lastResult()));
        repaint();
    }
    ThreadRacesProcessor& processor;
    juce::TextButton start { "Start" };
    juce::String value;
};
}
juce::AudioProcessorEditor* ThreadRacesProcessor::createEditor() { return new RaceEditor(*this); }
