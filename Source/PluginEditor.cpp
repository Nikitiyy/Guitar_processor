/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
Guitar_processorAudioProcessorEditor::Guitar_processorAudioProcessorEditor(Guitar_processorAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.

    auto area = juce::Desktop::getInstance().getDisplays().getMainDisplay().userArea;
    setSize (area.getWidth(), area.getHeight());
    setResizable(true, true);

	addAndMakeVisible(head);
    addAndMakeVisible(sideMenu);
    addAndMakeVisible(effectChain);
    addAndMakeVisible(workArea);
    addAndMakeVisible(presets);
    addAndMakeVisible(tuner);
}

Guitar_processorAudioProcessorEditor::~Guitar_processorAudioProcessorEditor()
{
}

//==============================================================================
void Guitar_processorAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (UIColours::background);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void Guitar_processorAudioProcessorEditor::resized()
{
    auto area = getLocalBounds();
    head.setBounds(area.removeFromTop(area.getHeight() * 0.07f));
    sideMenu.setBounds(area.removeFromLeft(area.getWidth() * 0.15f));
    effectChain.setBounds(area.removeFromTop(area.getHeight() * 0.25f));
    workArea.setBounds(area.removeFromLeft(area.getWidth() * 0.78f));
    presets.setBounds(area.removeFromTop(area.getHeight() * 0.65f));
    tuner.setBounds(area);

    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}


