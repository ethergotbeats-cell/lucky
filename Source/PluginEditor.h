#pragma once

#include <juce_audio_utils/juce_audio_utils.h>

class VocalChainVSTAudioProcessor;

class VocalChainVSTAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit VocalChainVSTAudioProcessorEditor(VocalChainVSTAudioProcessor&);
    ~VocalChainVSTAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    juce::Label title;
    juce::Label status;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VocalChainVSTAudioProcessorEditor)
};
