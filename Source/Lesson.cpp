#include "Lesson.h"

Lesson::Lesson() : ExampleProcessor("Threading and DSP")
{
    if (wrapperType == wrapperType_Standalone)
        player = std::make_unique<FilePlayer>();
}

void Lesson::prepareToPlay(double rate, int size)
{
    for (auto* example : examples)
    {
        example->setPlayConfigDetails(getTotalNumInputChannels(), getTotalNumOutputChannels(), rate, size);
        example->prepareToPlay(rate, size);
    }
    if (player) player->transport.prepareToPlay(size, rate);
}

void Lesson::releaseResources()
{
    for (auto* example : examples) example->releaseResources();
    if (player) player->transport.releaseResources();
    lastProcessed = -1;
}

void Lesson::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals guard;
    if (player) player->render(buffer);
    const int index = selected.load();
    if (lastProcessed == 2 && index != 2)
        audioThread.releaseResources();
    if (index >= 0)
        examples[static_cast<size_t>(index)]->processBlock(buffer, midi);
    lastProcessed = index;
}

void Lesson::getStateInformation(juce::MemoryBlock& data)
{
    juce::ValueTree state("ThreadingAndDSP");
    state.setProperty("selected", selected.load(), nullptr);
    state.appendChild(rack.save(), nullptr);
    copyXmlToBinary(*state.createXml(), data);
}

void Lesson::setStateInformation(const void* data, int size)
{
    if (auto xml = getXmlFromBinary(data, size))
    {
        auto state = juce::ValueTree::fromXml(*xml);
        if (!state.hasType("ThreadingAndDSP")) return;
        rack.restore(state.getChildWithName("Rack"));
        const int index = state.getProperty("selected", -1);
        selected = juce::isPositiveAndBelow(index, 4) ? index : -1;
    }
}

namespace
{
class LessonEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit LessonEditor(Lesson& p) : AudioProcessorEditor(p), lesson(p)
    {
        if (p.player)
        {
            bar = std::make_unique<PlaybackBar>(*p.player);
            addAndMakeVisible(*bar);
        }
        for (int i = 0; i < 4; ++i)
        {
            auto& button = buttons[static_cast<size_t>(i)];
            addAndMakeVisible(button);
            button.setButtonText(juce::String(i + 1) + ". " + p.examples[static_cast<size_t>(i)]->getName());
            button.onClick = [this, i] { lesson.selected = i; refresh(); };
        }
        setSize(840, 360);
        refresh();
        startTimerHz(15);
    }

    void paint(juce::Graphics& g) override { g.fillAll(juce::Colour(0xff232830)); }

    void resized() override
    {
        auto area = getLocalBounds().reduced(10);
        if (bar) bar->setBounds(area.removeFromTop(40));
        auto row = area.removeFromTop(38);
        const std::array<int, 4> widths { 175, 285, 170, 190 };
        for (size_t i = 0; i < buttons.size(); ++i)
            buttons[i].setBounds(row.removeFromLeft(widths[i]).reduced(2));
        if (page) page->setBounds(area.reduced(2));
    }

private:
    void timerCallback() override { refresh(); }
    void refresh()
    {
        const auto index = lesson.selected.load();
        if (index == displayed) return;
        displayed = index;
        page.reset();
        for (int i = 0; i < 4; ++i)
            buttons[static_cast<size_t>(i)].setToggleState(i == index, juce::dontSendNotification);
        if (index >= 0)
        {
            page.reset(lesson.examples[static_cast<size_t>(index)]->createEditor());
            addAndMakeVisible(*page);
        }
        resized();
    }
    Lesson& lesson;
    int displayed = -2;
    std::array<juce::TextButton, 4> buttons;
    std::unique_ptr<PlaybackBar> bar;
    std::unique_ptr<juce::AudioProcessorEditor> page;
};
}

juce::AudioProcessorEditor* Lesson::createEditor() { return new LessonEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Lesson(); }
