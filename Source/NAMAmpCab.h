/*
  ==============================================================================

    NAMAmpCab.h
    Created: 24 Nov 2026 9:36:39am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include "NAMEffect.h"
class NAMAmpCab: NAMEffect
{
private:
	std::unique_ptr<nam::DSP> model;
	int numChannels;
	std::vector<std::vector<double>> inputBuffers;
	std::vector<std::vector<double>> outputBuffers;
	std::vector<double*> inputPointers;
	std::vector<double*> outputPointers;
	bool isLoaded;
public:
	NAMEffect(int id, EffectType type, const std::string name, std::string path);
	~NAMEffect() override;
	void process(juce::AudioBuffer<float>& buffer) override;
	void prepareToPlay(double sampleRate, int samplesPerBlock) override;
	void reset() override;
	void prepareInputChannels(juce::AudioBuffer<float>& buffer);
	void writeOutputChannels(juce::AudioBuffer<float>& buffer);
};