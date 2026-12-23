/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "get_dsp.h"
#include "BossDS1.h"
#include "NAMEffect.h"
#include "NAMModelManager.h"
#include "AudioEngine.h"
#include "PresetsManager.h"
#include "EffectSerialization.h"

//==============================================================================
/**
*/
class Guitar_processorAudioProcessor  : public juce::AudioProcessor, juce::Timer
{
public:
    //==============================================================================
    Guitar_processorAudioProcessor();
    ~Guitar_processorAudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    const std::vector<NAMModelInfo>& getNAMModels();
    const NAMModelInfo* getNAMModelById(const juce::String& id);

    bool createEffectCreationInfos(const juce::ValueTree& preset, std::vector<EffectCreationInfo>& result);

    bool loadPreset(const juce::String& presetId);

    void timerCallback() override;
private:
    //==============================================================================

	juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    
    std::unique_ptr<juce::AudioProcessorValueTreeState> apvts;
    std::unique_ptr<AudioEngine> audioEngine;
	juce::ValueTree currentPreset;
	std::unique_ptr<NAMModelManager> namModelManager;
	std::unique_ptr<PresetsManager> presetsManager;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Guitar_processorAudioProcessor)
};
