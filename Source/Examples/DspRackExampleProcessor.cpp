#include "DspRackExampleProcessor.h"
#include "DspRackExampleEditor.h"
#include "../Phaser.h"
#include "../Delay.h"

void DspRackExampleProcessor::prepare(ExampleProcessor& effect)
{
    effect.setPlayConfigDetails(getTotalNumInputChannels(), getTotalNumOutputChannels(), sampleRate, blockSize);
    effect.prepareToPlay(sampleRate, blockSize);
}

void DspRackExampleProcessor::prepareToPlay(double rate, int size)
{
    const juce::ScopedLock guard(lock);
    sampleRate = rate;
    blockSize = size;
    for (auto& effect : slots)
        if (effect)
            prepare(*effect);
}

void DspRackExampleProcessor::releaseResources()
{
    const juce::ScopedLock guard(lock);
    sampleRate = 0;
    for (auto& effect : slots)
        if (effect)
            effect->releaseResources();
}

void DspRackExampleProcessor::load(int slot, const juce::String& name)
{
    std::shared_ptr<ExampleProcessor> effect;
    if (name == "Phaser") effect = std::make_shared<PhaserProcessor>();
    if (name == "Delay") effect = std::make_shared<DelayProcessor>();

    const juce::ScopedLock guard(lock);
    if (effect && sampleRate > 0)
        prepare(*effect);
    slots[slot] = std::move(effect);
}

std::shared_ptr<ExampleProcessor> DspRackExampleProcessor::getSlot(int slot) const
{
    const juce::ScopedLock guard(lock);
    return slots[slot];
}

void DspRackExampleProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    const juce::ScopedTryLock guard(lock);
    if (guard.isLocked())
        for (auto& effect : slots)
            if (effect)
                effect->processBlock(audio, midi);
}

juce::ValueTree DspRackExampleProcessor::save() const
{
    const juce::ScopedLock guard(lock);
    juce::ValueTree rack("Rack");
    for (const auto& effect : slots)
    {
        juce::ValueTree slot("Slot");
        if (effect)
        {
            slot.setProperty("effect", effect->getName(), nullptr);
            for (auto* param : effect->getParameters())
                slot.setProperty("p" + juce::String(param->getParameterIndex()), param->getValue(), nullptr);
        }
        rack.appendChild(slot, nullptr);
    }
    return rack;
}

void DspRackExampleProcessor::restore(const juce::ValueTree& rack)
{
    const juce::ScopedLock guard(lock);
    for (int i = 0; i < 3; ++i)
    {
        auto slot = rack.getChild(i);
        load(i, slot["effect"].toString());
        if (auto effect = slots[i])
            for (auto* param : effect->getParameters())
                param->setValueNotifyingHost(slot.getProperty("p" + juce::String(param->getParameterIndex()),
                                                              param->getDefaultValue()));
    }
}

juce::AudioProcessorEditor* DspRackExampleProcessor::createEditor() { return new DspRackExampleEditor(*this); }
