#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

class StereoPingPongDelay
{
public:
    void prepare(double sampleRate, int maximumBlockSize, int numberOfChannels)
    {
        juce::ignoreUnused(sampleRate, maximumBlockSize, numberOfChannels);
        reset();
    }

    void reset() noexcept {}

    void processBlock(juce::AudioBuffer<float>& buffer) noexcept
    {
        juce::ignoreUnused(buffer);
    }
};
