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

    // Для standalone: открыть окно развёрнутым под рабочую область основного дисплея.
    auto area = juce::Desktop::getInstance().getDisplays().getMainDisplay().userArea;
    setSize (area.getWidth(), area.getHeight());
}

Guitar_processorAudioProcessorEditor::~Guitar_processorAudioProcessorEditor()
{
}

//==============================================================================
void Guitar_processorAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Hello World!", getLocalBounds(), juce::Justification::centred, 1);
}

void Guitar_processorAudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
}


