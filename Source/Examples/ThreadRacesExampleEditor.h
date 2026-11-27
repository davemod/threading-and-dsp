#pragma once
#include "ThreadRacesExampleProcessor.h"

class ThreadRacesExampleEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit ThreadRacesExampleEditor(ThreadRacesExampleProcessor& p);
    void resized() override;
    void paint(juce::Graphics& g) override;
private:
    void timerCallback() override;
    void update();
    ThreadRacesExampleProcessor& processor;
    juce::TextButton start { "Start" };
    juce::String value;
};
