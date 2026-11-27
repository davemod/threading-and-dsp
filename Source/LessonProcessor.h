#pragma once
#include "Examples/MessageThreadExampleProcessor.h"
#include "Examples/ThreadRacesExampleProcessor.h"
#include "Examples/AudioThreadExampleProcessor.h"
#include "Examples/DspRackExampleProcessor.h"
#include "FilePlayer.h"

class LessonProcessor final : public ExampleProcessor
{
public:
    LessonProcessor();
    void prepareToPlay(double, int) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    juce::AudioProcessorEditor* createEditor() override;
    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    std::atomic<int> selected { -1 };
    MessageThreadExampleProcessor message;
    ThreadRacesExampleProcessor races;
    AudioThreadExampleProcessor audioThread;
    DspRackExampleProcessor rack;
    std::array<ExampleProcessor*, 4> examples { &message, &races, &audioThread, &rack };
    std::unique_ptr<FilePlayer> player;
private:
    int lastProcessed = -1;
};
