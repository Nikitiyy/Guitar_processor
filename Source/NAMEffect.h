/*
  ==============================================================================

    NAMEffect.h
    Created: 9 Nov 2026 3:29:07pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "AudioEffect.h"
#include <atomic>
#include "EffectModel.h"
class NAMEffect : public AudioEffect
{
protected:
	std::unique_ptr<nam::DSP> NAMModel;
	juce::File modelFilePath;

	int numChannels;
	std::vector<std::vector<double>> inputBuffers;
	std::vector<std::vector<double>> outputBuffers;
	std::vector<double*> inputPointers;
	std::vector<double*> outputPointers;
	bool isLoaded;
	void prepareInputChannels(juce::AudioBuffer<float>& buffer);
	void writeOutputChannels(juce::AudioBuffer<float>& buffer);
	virtual void processParameter(juce::AudioBuffer<float>& buffer);
public:
	NAMEffect(juce::String id, EffectType type, EffectModel model, const std::string name, std::string path);
	virtual void process(juce::AudioBuffer<float>& buffer) override;
	virtual void prepareToPlay(double sampleRate, int samplesPerBlock) override;
	virtual void reset() override;

	const juce::File& getModelFilePath() const;
};