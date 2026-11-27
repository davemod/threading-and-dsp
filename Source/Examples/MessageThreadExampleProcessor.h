#pragma once
#include "../ExampleProcessor.h"
#include "../SampleFile.h"

class MessageThreadExampleProcessor final : public ExampleProcessor
{
public:
    MessageThreadExampleProcessor() : ExampleProcessor("Message Thread") {}
    void loadLongFile();
    juce::AudioProcessorEditor* createEditor() override;
    juce::String result;
private:
    SampleFile file;
};
