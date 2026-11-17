#pragma once
#include "LessonProcessor.h"

class LessonEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LessonEditor(LessonProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void refresh();

    LessonProcessor& lesson;
    int displayed = -2;
    std::array<juce::TextButton, 4> buttons;
    std::unique_ptr<PlaybackBar> bar;
    std::unique_ptr<juce::AudioProcessorEditor> page;
};
