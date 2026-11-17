#include "DspRack.h"
#include "Phaser.h"
#include "Delay.h"

void DspRack::prepare(ExampleProcessor& effect)
{
    effect.setPlayConfigDetails(getTotalNumInputChannels(), getTotalNumOutputChannels(), sampleRate, blockSize);
    effect.prepareToPlay(sampleRate, blockSize);
}

void DspRack::prepareToPlay(double rate, int size)
{
    const juce::ScopedLock guard(lock);
    sampleRate = rate;
    blockSize = size;
    for (auto& effect : slots)
        if (effect)
            prepare(*effect);
}

void DspRack::releaseResources()
{
    const juce::ScopedLock guard(lock);
    sampleRate = 0;
    for (auto& effect : slots)
        if (effect)
            effect->releaseResources();
}

void DspRack::load(int slot, const juce::String& name)
{
    std::shared_ptr<ExampleProcessor> effect;
    if (name == "Phaser") effect = std::make_shared<PhaserProcessor>();
    if (name == "Delay") effect = std::make_shared<DelayProcessor>();

    const juce::ScopedLock guard(lock);
    if (effect && sampleRate > 0)
        prepare(*effect);
    slots[slot] = std::move(effect);
}

std::shared_ptr<ExampleProcessor> DspRack::getSlot(int slot) const
{
    const juce::ScopedLock guard(lock);
    return slots[slot];
}

void DspRack::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    const juce::ScopedTryLock guard(lock);
    if (guard.isLocked())
        for (auto& effect : slots)
            if (effect)
                effect->processBlock(audio, midi);
}

juce::ValueTree DspRack::save() const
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

void DspRack::restore(const juce::ValueTree& rack)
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

namespace
{
class SlotView final : public juce::Component
{
public:
    SlotView(DspRack& r, int i) : rack(r), index(i)
    {
        addAndMakeVisible(select);
        select.onClick = [this]
        {
            juce::PopupMenu menu;
            menu.addItem(1, "Phaser");
            menu.addItem(2, "Delay");
            if (effect) menu.addItem(3, "Empty");
            menu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&select),
                [safe = juce::Component::SafePointer<SlotView>(this)](int choice)
                {
                    if (safe && choice > 0)
                    {
                        safe->rack.load(safe->index, choice == 1 ? "Phaser" : choice == 2 ? "Delay" : "");
                        safe->refresh();
                    }
                });
        };
        refresh();
    }
    void refresh()
    {
        auto current = rack.getSlot(index);
        if (current == effect) return;
        editor.reset();
        effect = std::move(current);
        select.setButtonText(effect ? effect->getName() : "+");
        if (effect)
        {
            editor.reset(effect->createEditor());
            addAndMakeVisible(*editor);
        }
        resized();
    }
    void resized() override
    {
        auto area = getLocalBounds().reduced(4);
        select.setBounds(area.removeFromTop(32));
        if (editor) editor->setBounds(area.reduced(0, 6));
    }
private:
    DspRack& rack;
    int index;
    juce::TextButton select { "+" };
    std::shared_ptr<ExampleProcessor> effect;
    std::unique_ptr<juce::AudioProcessorEditor> editor;
};

class RackEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit RackEditor(DspRack& rack) : AudioProcessorEditor(rack)
    {
        for (int i = 0; i < 3; ++i)
            addAndMakeVisible(slots.add(new SlotView(rack, i)));
        startTimerHz(10);
    }
    void resized() override
    {
        auto area = getLocalBounds().reduced(10);
        const auto width = area.getWidth() / 3;
        for (auto* slot : slots) slot->setBounds(area.removeFromLeft(width));
    }
private:
    void timerCallback() override { for (auto* slot : slots) slot->refresh(); }
    juce::OwnedArray<SlotView> slots;
};
}
juce::AudioProcessorEditor* DspRack::createEditor() { return new RackEditor(*this); }
