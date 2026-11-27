#pragma once
#include "AudioThreadExampleProcessor.h"

class AudioThreadExampleEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit AudioThreadExampleEditor(AudioThreadExampleProcessor& p);

    void mouseDown(const juce::MouseEvent& e) override;
    void paint(juce::Graphics& g) override;
private:
    void drawMessageThreadPlane(juce::Graphics& g) const;
    void timerCallback() override;
    const double animationStart = juce::Time::getMillisecondCounterHiRes();
    AudioThreadExampleProcessor& processor;
};
