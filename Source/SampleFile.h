#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include <limits>

inline juce::File lessonFile(const juce::String& name)
{
    auto bundled = juce::File::getSpecialLocation(juce::File::currentExecutableFile)
                       .getParentDirectory().getSiblingFile("Resources").getChildFile(name);
    return bundled.existsAsFile() ? bundled : juce::File(LESSON_SAMPLE_DIR).getChildFile(name);
}

struct SampleFile
{
    bool load(const juce::File& file)
    {
        juce::WavAudioFormat wav;
        auto stream = file.createInputStream();
        if (!stream)
            return false;
        std::unique_ptr<juce::AudioFormatReader> reader(wav.createReaderFor(stream.release(), true));
        if (!reader || reader->lengthInSamples <= 0 || reader->lengthInSamples > std::numeric_limits<int> ().max ())
            return false;

        samples.setSize(static_cast<int>(reader->numChannels), static_cast<int>(reader->lengthInSamples));
        rate = reader->sampleRate;
        return reader->read(&samples, 0, samples.getNumSamples(), 0, true, true);
    }
    juce::AudioBuffer<float> samples;
    double rate = 0;
};
