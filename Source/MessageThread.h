#pragma once
#include "ExampleProcessor.h"
#include "SampleFile.h"

class MessageThreadProcessor final : public ExampleProcessor
{
public:
    MessageThreadProcessor() : ExampleProcessor("Message Thread") {}
    void loadLongFile();
    juce::AudioProcessorEditor* createEditor() override;
    juce::String result;
private:
    SampleFile file;
};
