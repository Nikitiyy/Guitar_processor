/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <iostream>
#include "EffectType.h"

//==============================================================================
Guitar_processorAudioProcessor::Guitar_processorAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    ),
    apvts(std::make_unique<juce::AudioProcessorValueTreeState>(*this, nullptr, "PARAMETERS", createParameterLayout())),
    audioEngine(std::make_unique<AudioEngine>())
    
#endif
{
    juce::File userDataDirectory =
        juce::File::getSpecialLocation(
            juce::File::userApplicationDataDirectory)
        .getChildFile("GuitarProcessor");
	juce::File NAMModelsDirectory = userDataDirectory.getChildFile("Models").getChildFile("NAM");
	auto result = NAMModelsDirectory.createDirectory();
    namModelManager = std::make_unique<NAMModelManager>(NAMModelsDirectory);

    presetsManager = std::make_unique<PresetsManager>(userDataDirectory);

    currentPreset = presetsManager->initialize();

    std::vector<EffectCreationInfo> creationInfo;
    if (createEffectCreationInfos(currentPreset, creationInfo))
        audioEngine->loadEffectChain(creationInfo);
    startTimer(50);
}

Guitar_processorAudioProcessor::~Guitar_processorAudioProcessor()
{
    stopTimer();
}

//==============================================================================
#pragma region CLOSE
const juce::String Guitar_processorAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool Guitar_processorAudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool Guitar_processorAudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool Guitar_processorAudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double Guitar_processorAudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int Guitar_processorAudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int Guitar_processorAudioProcessor::getCurrentProgram()
{
    return 0;
}

void Guitar_processorAudioProcessor::setCurrentProgram (int index)
{
}

const juce::String Guitar_processorAudioProcessor::getProgramName (int index)
{
    return {};
}

void Guitar_processorAudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}
#pragma endregion  
//==============================================================================
void Guitar_processorAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
	audioEngine->prepareToPlay(sampleRate, samplesPerBlock);
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void Guitar_processorAudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool Guitar_processorAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void Guitar_processorAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    for (int channel = totalNumInputChannels; channel < totalNumOutputChannels; ++channel)
    {
        buffer.clear(channel, 0, buffer.getNumSamples());
    }
	audioEngine->process(buffer);
    
}

//==============================================================================
bool Guitar_processorAudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* Guitar_processorAudioProcessor::createEditor()
{
    return new Guitar_processorAudioProcessorEditor (*this);
}

//==============================================================================
void Guitar_processorAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void Guitar_processorAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new Guitar_processorAudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout Guitar_processorAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID{ "gain", 1 },
        "Gain",
        juce::NormalisableRange<float> { 0.0f, 5.0f },
        1.0f
    ));

    return layout;
}

const std::vector<NAMModelInfo>& Guitar_processorAudioProcessor::getNAMModels()
{
	namModelManager->scanModels();
    return namModelManager->getModels();
}

const NAMModelInfo* Guitar_processorAudioProcessor::getNAMModelById(const juce::String& id)
{
	return namModelManager->getModelById(id);
}

bool Guitar_processorAudioProcessor::createEffectCreationInfos(const juce::ValueTree& preset, std::vector<EffectCreationInfo>& result)
{
    result.clear();
	auto effects = preset.getChildWithName("EffectChain");
    if (!effects.isValid()) return false;
	for (int i = 0; i < effects.getNumChildren(); i++)
	{
		auto effect = effects.getChild(i);
        if(!effect.hasProperty("id"))
			return false;
        if (effect.getProperty("id").toString().isEmpty())
            return false;
		EffectCreationInfo info;
        if (!(EffectSerialization::stringToEffectType(effect.getProperty("type"), info.type)&&
            EffectSerialization::stringToEffectModel(effect.getProperty("model"), info.model)))
		{
			return false;
		}
        info.id = effect.getProperty("id");
		if (info.model == EffectModel::NAM)
		{
			if (!effect.hasProperty("modelId"))
				return false;
            if (effect.getProperty("modelId").toString().isEmpty())
                return false;
			auto modelInfo = namModelManager->getModelById(effect.getProperty("modelId"));
			if (modelInfo != nullptr)
			{
				info.filePath = modelInfo->filePath;
			}
            else
            {
                return false;
            }
		}
        result.push_back(info);
	}
    return true;
}

bool Guitar_processorAudioProcessor::loadPreset(const juce::String& presetId)
{
    auto preset = presetsManager->loadPreset(presetId);
    if (!preset.isValid())
        return false;

    std::vector<EffectCreationInfo> creationInfo;

    if (!createEffectCreationInfos(preset, creationInfo))
        return false;

    if (!audioEngine->loadEffectChain(creationInfo))
        return false;

    currentPreset = preset;
    presetsManager->setLastPresetID(presetId);
    return true;
}

void Guitar_processorAudioProcessor::timerCallback()
{
    if (audioEngine)
        audioEngine->serviceQueues();
}