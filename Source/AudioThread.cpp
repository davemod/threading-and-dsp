#include "AudioThread.h"

AudioThreadProcessor::OneShotSound::OneShotSound()
{
    file.load(lessonFile("one-shot.wav"));
}

bool AudioThreadProcessor::OneShotSound::render(juce::AudioBuffer<float>& output, double playbackRate)
{
    const int length = file.samples.getNumSamples();
    for (int i = 0; i < output.getNumSamples() && position < length; ++i)
    {
        const int index = static_cast<int>(position);
        const float fraction = static_cast<float>(position - index);
        for (int ch = 0; ch < output.getNumChannels(); ++ch)
        {
            const auto* data = file.samples.getReadPointer(ch % file.samples.getNumChannels());
            const float next = data[juce::jmin(index + 1, length - 1)];
            output.addSample(ch, i, data[index] + fraction * (next - data[index]));
        }
        position += file.rate / playbackRate;
    }
    return position >= length;
}

void AudioThreadProcessor::releaseResources()
{
    pending = 0;
    for (auto& voice : voices)
        voice.reset();
}

void AudioThreadProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    auto requests = pending.exchange(0);
    for (auto& voice : voices)
    {
        if (!voice && requests > 0)
        {
            const auto start = juce::Time::getMillisecondCounterHiRes();
            voice = std::make_unique<OneShotSound>(); // Deliberately load on the audio thread.
            lastLoadMs = static_cast<float>(juce::Time::getMillisecondCounterHiRes() - start);
            deadlineMs = static_cast<float>(1000.0 * audio.getNumSamples() / playbackRate);
            --requests;
        }
        if (voice && voice->render(audio, playbackRate))
            voice.reset(); // Deliberately destroy on the audio thread.
    }
}

namespace
{
class AudioThreadEditor final : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit AudioThreadEditor(AudioThreadProcessor& p) : AudioProcessorEditor(p), processor(p) { startTimerHz(60); }

    void mouseDown(const juce::MouseEvent& e) override
    {
        processor.trigger();
        ripples.push_back({ e.position, juce::Time::getMillisecondCounterHiRes() });
    }
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colours::white);
        g.setColour(juce::Colours::seagreen);
        g.fillEllipse(16, 18, 10, 10);
        g.setColour(juce::Colours::darkslategrey);
        const auto load = processor.lastLoadMs.load();
        const auto label = load == 0 ? juce::String("Click to play a sound")
            : "Load " + juce::String(load, 2) + " ms    Block " + juce::String(processor.deadlineMs.load(), 2) + " ms";
        g.drawText(label, 35, 10, getWidth() - 45, 26, juce::Justification::centredLeft);
        const auto now = juce::Time::getMillisecondCounterHiRes();
        for (const auto& ripple : ripples)
        {
            const auto age = juce::jlimit(0.0f, 1.0f, static_cast<float>((now - ripple.start) / 800.0));
            const float radius = 5 + age * 90;
            g.setColour(juce::Colours::seagreen.withAlpha(1 - age));
            g.drawEllipse(ripple.centre.x - radius, ripple.centre.y - radius, radius * 2, radius * 2, 3);
        }
    }
private:
    void timerCallback() override
    {
        const auto now = juce::Time::getMillisecondCounterHiRes();
        ripples.erase(std::remove_if(ripples.begin(), ripples.end(), [now](const Ripple& r)
        { return now - r.start >= 800; }), ripples.end());
        repaint();
    }
    struct Ripple { juce::Point<float> centre; double start; };
    AudioThreadProcessor& processor;
    std::vector<Ripple> ripples;
};
}
juce::AudioProcessorEditor* AudioThreadProcessor::createEditor() { return new AudioThreadEditor(*this); }
