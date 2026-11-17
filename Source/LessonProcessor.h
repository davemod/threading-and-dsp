#pragma once
#include "MessageThread.h"
#include "ThreadRaces.h"
#include "AudioThread.h"
#include "DspRack.h"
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
    MessageThreadProcessor message;
    ThreadRacesProcessor races;
    AudioThreadProcessor audioThread;
    DspRack rack;
    std::array<ExampleProcessor*, 4> examples { &message, &races, &audioThread, &rack };
    std::unique_ptr<FilePlayer> player;
private:
    int lastProcessed = -1;
};
