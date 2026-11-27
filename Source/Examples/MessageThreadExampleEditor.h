#pragma once
#include "MessageThreadExampleProcessor.h"

class MessageThreadExampleEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit MessageThreadExampleEditor(MessageThreadExampleProcessor& p);

    void resized() override;

    void paint(juce::Graphics& g) override;

private:
    void timerCallback() override;
    MessageThreadExampleProcessor& processor;
    juce::TextButton load { "Load long file" };
};
