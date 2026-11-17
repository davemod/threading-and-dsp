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

void AudioThreadProcessor::trigger(juce::Point<float> centre)
{
    for (auto& voice : voices)
        if (voice.progress.load() == idle)
        {
            voice.centre = centre;
            voice.progress = requested;
            return;
        }
}

void AudioThreadProcessor::releaseResources()
{
    for (auto& voice : voices)
    {
        voice.sound.reset();
        voice.progress = idle;
    }
}

void AudioThreadProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    for (auto& voice : voices)
    {
        if (voice.progress.load() == requested)
        {
            const auto start = juce::Time::getMillisecondCounterHiRes();
            voice.sound = std::make_unique<OneShotSound>(); // Deliberately load on the audio thread.
            lastLoadMs = static_cast<float>(juce::Time::getMillisecondCounterHiRes() - start);
            deadlineMs = static_cast<float>(1000.0 * audio.getNumSamples() / playbackRate);
        }
        if (!voice.sound)
            continue;

        if (voice.sound->render(audio, playbackRate))
        {
            voice.sound.reset(); // Deliberately destroy on the audio thread.
            voice.progress = idle;
        }
        else
        {
            voice.progress = static_cast<float>(voice.sound->position / voice.sound->file.samples.getNumSamples());
        }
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
        processor.trigger(e.position);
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
        for (int i = 0; i < AudioThreadProcessor::maxVoices; ++i)
        {
            const float progress = processor.playbackProgress(i);
            if (progress < 0)
                continue;

            const auto centre = processor.circleCentre(i);
            const float radius = 5 + progress * 90;
            g.setColour(juce::Colours::seagreen.withAlpha(1.0f - 0.75f * progress));
            g.drawEllipse(centre.x - radius, centre.y - radius, radius * 2, radius * 2, 3);
        }

        drawMessageThreadPlane(g);
    }
private:
    void drawMessageThreadPlane(juce::Graphics& g) const
    {
        constexpr double flightMs = 15000.0;
        constexpr double legMs = flightMs + 3000.0;
        const double elapsed = juce::Time::getMillisecondCounterHiRes() - animationStart;
        const double cycle = std::fmod(elapsed, 2.0 * legMs);
        const bool flyingLeft = cycle < legMs;
        const double legTime = flyingLeft ? cycle : cycle - legMs;
        if (legTime >= flightMs)
            return;

        constexpr float bannerStart = 82.0f;
        constexpr float bannerWidth = 108.0f;
        constexpr float totalLength = bannerStart + bannerWidth;
        const float distance = static_cast<float>(legTime / flightMs) * (getWidth() + totalLength);
        const float noseX = flyingLeft ? getWidth() - distance : distance;
        const float y = getHeight() - 26.0f;

        // Draw nose-first, mirroring the plane, tow line and flag on the return flight.
        {
            juce::Graphics::ScopedSaveState saved(g);
            g.addTransform(juce::AffineTransform::scale(flyingLeft ? 1.0f : -1.0f, 1.0f).translated(noseX, y));
            g.setColour(juce::Colours::darkslategrey);
            g.drawLine(55, -5, bannerStart, 0);

            // Outline of the nose, far wing, tail fin, stabiliser and near wing.
            juce::Path plane;
            plane.startNewSubPath(1, 6);
            plane.quadraticTo(3, 0, 15, -5);
            plane.quadraticTo(17, -18, 20, -13);
            plane.lineTo(25, -7);
            plane.quadraticTo(34, -9, 44, -8);
            plane.lineTo(57, -22);
            plane.quadraticTo(61, -25, 60, -20);
            plane.lineTo(56, -8);
            plane.quadraticTo(61, -7, 65, -4);
            plane.quadraticTo(59, -3, 54, -4);
            plane.quadraticTo(48, 0, 39, 4);
            plane.quadraticTo(50, 9, 58, 15);
            plane.quadraticTo(63, 20, 54, 18);
            plane.lineTo(20, 11);
            plane.cubicTo(9, 12, -2, 12, 1, 6);
            plane.closeSubPath();
            g.setColour(juce::Colours::white);
            g.fillPath(plane);

            // Wing roots and tailplane seams preserve the three-quarter view.
            plane.startNewSubPath(15, -5);
            plane.quadraticTo(20, -6.5f, 25, -7);
            plane.startNewSubPath(44, -8);
            plane.lineTo(56, -8);
            plane.quadraticTo(44, -7, 54, -4);
            plane.startNewSubPath(20, 11);
            plane.quadraticTo(18, 8, 39, 4);
            g.setColour(juce::Colours::darkslategrey);
            g.strokePath(plane, juce::PathStrokeType(1.25f, juce::PathStrokeType::curved));

            juce::Path cockpit;
            cockpit.startNewSubPath(4.5f, 2.5f);
            cockpit.lineTo(7, 0);
            cockpit.quadraticTo(9, 1.5f, 13, 1.5f);
            cockpit.lineTo(13, 4.5f);
            cockpit.quadraticTo(8, 5, 4.5f, 2.5f);
            cockpit.closeSubPath();
            g.fillPath(cockpit);

            juce::Path flag;
            flag.startNewSubPath(bannerStart, -9);
            flag.lineTo(totalLength, -9);
            flag.lineTo(totalLength - 5, 0);
            flag.lineTo(totalLength, 9);
            flag.lineTo(bannerStart, 9);
            flag.closeSubPath();
            g.setColour(juce::Colours::seagreen);
            g.fillPath(flag);
        }

        const float textX = flyingLeft ? noseX + bannerStart : noseX - totalLength + 5;
        g.setColour(juce::Colours::white);
        g.setFont(13.0f);
        g.drawText("Message Thread", juce::Rectangle<float>(textX, y - 9, bannerWidth - 5, 18),
                   juce::Justification::centred);
    }
    void timerCallback() override { repaint(); }
    const double animationStart = juce::Time::getMillisecondCounterHiRes();
    AudioThreadProcessor& processor;
};
}
juce::AudioProcessorEditor* AudioThreadProcessor::createEditor() { return new AudioThreadEditor(*this); }
