#include "LessonProcessor.h"
#include "LessonEditor.h"

LessonProcessor::LessonProcessor() : ExampleProcessor("Threading and DSP")
{
    if (wrapperType == wrapperType_Standalone)
        player = std::make_unique<FilePlayer>();
}

void LessonProcessor::prepareToPlay(double rate, int size)
{
    for (auto* example : examples)
    {
        example->setPlayConfigDetails(getTotalNumInputChannels(), getTotalNumOutputChannels(), rate, size);
        example->prepareToPlay(rate, size);
    }
    if (player) player->transport.prepareToPlay(size, rate);
}

void LessonProcessor::releaseResources()
{
    for (auto* example : examples) example->releaseResources();
    if (player) player->transport.releaseResources();
    lastProcessed = -1;
}

void LessonProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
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

void LessonProcessor::getStateInformation(juce::MemoryBlock& data)
{
    juce::ValueTree state("ThreadingAndDSP");
    state.setProperty("selected", selected.load(), nullptr);
    state.appendChild(rack.save(), nullptr);
    copyXmlToBinary(*state.createXml(), data);
}

void LessonProcessor::setStateInformation(const void* data, int size)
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

juce::AudioProcessorEditor* LessonProcessor::createEditor() { return new LessonEditor(*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new LessonProcessor(); }
