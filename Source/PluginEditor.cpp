#include "PluginEditor.h"

#include "PluginProcessor.h"

VocalChainVSTAudioProcessorEditor::VocalChainVSTAudioProcessorEditor(
    VocalChainVSTAudioProcessor& pluginProcessor)
    : AudioProcessorEditor(pluginProcessor)
{
    title.setText("VOCAL CHAIN", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centred);
    title.setFont(juce::Font(juce::FontOptions(24.0f, juce::Font::bold)));
    title.setColour(juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible(title);

    status.setText("DSP modules are ready to be implemented.", juce::dontSendNotification);
    status.setJustificationType(juce::Justification::centred);
    status.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(status);

    setSize(600, 360);
}

void VocalChainVSTAudioProcessorEditor::paint(juce::Graphics& graphics)
{
    graphics.fillAll(juce::Colour(0xff17191d));
    graphics.setColour(juce::Colour(0xff313741));
    graphics.drawRoundedRectangle(getLocalBounds().toFloat().reduced(12.0f), 12.0f, 1.0f);
}

void VocalChainVSTAudioProcessorEditor::resized()
{
    auto area = getLocalBounds().reduced(24);
    title.setBounds(area.removeFromTop(64));
    status.setBounds(area);
}
