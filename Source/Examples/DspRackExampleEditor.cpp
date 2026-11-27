#include "DspRackExampleEditor.h"

class DspRackExampleEditor::SlotView final : public juce::Component
{
public:
    SlotView(DspRackExampleProcessor& r, int i) : rack(r), index(i)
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
    DspRackExampleProcessor& rack;
    int index;
    juce::TextButton select { "+" };
    std::shared_ptr<ExampleProcessor> effect;
    std::unique_ptr<juce::AudioProcessorEditor> editor;
};

DspRackExampleEditor::DspRackExampleEditor(DspRackExampleProcessor& rack) : AudioProcessorEditor(rack)
{
    for (int i = 0; i < 3; ++i)
        addAndMakeVisible(slots.add(new SlotView(rack, i)));
    startTimerHz(10);
}

DspRackExampleEditor::~DspRackExampleEditor() = default;

void DspRackExampleEditor::resized()
{
    auto area = getLocalBounds().reduced(10);
    const auto width = area.getWidth() / 3;
    for (auto* slot : slots) slot->setBounds(area.removeFromLeft(width));
}

void DspRackExampleEditor::timerCallback() { for (auto* slot : slots) slot->refresh(); }
