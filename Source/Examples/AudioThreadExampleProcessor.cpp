#include "AudioThreadExampleProcessor.h"
#include "AudioThreadExampleEditor.h"

AudioThreadExampleProcessor::OneShotSound::OneShotSound()
{
    file.load(lessonFile("one-shot.wav"));
}

bool AudioThreadExampleProcessor::OneShotSound::render(juce::AudioBuffer<float>& output, double playbackRate)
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

void AudioThreadExampleProcessor::Voice::prepareToPlay (double sampleRate, int)
{
    sr = sampleRate;
}

void AudioThreadExampleProcessor::Voice::process (juce::AudioBuffer<float>& audio)
{
    jassert (sr > 0);
    if (sr <= 0)
        return;

    auto nextSound = getNewSound ();

    if (nextSound != nullptr)
        sound = nextSound;

    if (sound)
        sound->render (audio, sr);
}

void AudioThreadExampleProcessor::Voice::setNewSound (OneShotSound::Ptr nSound)
{
    juce::SpinLock::ScopedLockType sl{ newSoundLock };
    newSound = nSound;
}

AudioThreadExampleProcessor::OneShotSound::Ptr AudioThreadExampleProcessor::Voice::getNewSound ()
{
    juce::SpinLock::ScopedLockType sl{ newSoundLock };
    
    auto tempNewSound = newSound;
    newSound = nullptr;
    return tempNewSound;
}

void AudioThreadExampleProcessor::trigger(juce::Point<float> centre)
{
    for (auto& voice : voices)
        if (voice.progress.load() == idle)
        {
            voice.centre = centre;
            voice.progress = requested;
            return;
        }
}

void AudioThreadExampleProcessor::releaseResources()
{
    for (auto& voice : voices)
    {
        voice.releaseResources ();
        voice.progress = idle;
    }
}

void AudioThreadExampleProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer&)
{
    for (auto& voice : voices)
        voice.process (audio);

    // for (auto& voice : voices)
    // {
    //     if (voice.progress.load() == requested)
    //     {
    //         const auto start = juce::Time::getMillisecondCounterHiRes();
    //         voice.sound = new OneShotSound (); // Deliberately load on the audio thread.
    //         lastLoadMs = static_cast<float>(juce::Time::getMillisecondCounterHiRes() - start);
    //         deadlineMs = static_cast<float>(1000.0 * audio.getNumSamples() / playbackRate);
    //     }
    //     if (!voice.sound)
    //         continue;

    //     if (voice.sound->render(audio, playbackRate))
    //     {
    //         voice.sound.reset(); // Deliberately destroy on the audio thread.
    //         voice.progress = idle;
    //     }
    //     else
    //     {
    //         voice.progress = static_cast<float>(voice.sound->position / voice.sound->file.samples.getNumSamples());
    //     }
    // }
}

juce::AudioProcessorEditor* AudioThreadExampleProcessor::createEditor() { return new AudioThreadExampleEditor(*this); }
