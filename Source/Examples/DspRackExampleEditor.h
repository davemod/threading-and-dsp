#pragma once
#include "DspRackExampleProcessor.h"

class DspRackExampleEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DspRackExampleEditor(DspRackExampleProcessor& rack);
    ~DspRackExampleEditor() override;
    void resized() override;
private:
    class SlotView;
    void timerCallback() override;
    juce::OwnedArray<SlotView> slots;
};
