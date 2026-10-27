/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "HeadComponent.h"
#include "SideMenuComponent.h"
#include "PresetsComponent.h"
#include "EffectsChainComponent.h"
#include "WorkAreaComponent.h"
#include "TunerComponent.h"
#include "UIColours.h"

//==============================================================================
/**
*/
class Guitar_processorAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    Guitar_processorAudioProcessorEditor (Guitar_processorAudioProcessor&);
    ~Guitar_processorAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    Guitar_processorAudioProcessor& audioProcessor;
    HeadComponent head;
    SideMenuComponent sideMenu;
    EffectsChainComponent effectChain;
    WorkAreaComponent workArea;
    PresetsComponent presets;
    TunerComponent tuner;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Guitar_processorAudioProcessorEditor)
};
