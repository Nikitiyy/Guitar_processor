#pragma once
#include "EffectChain.h"
#include <JuceHeader.h>
#include "EffectChainExchange.h"
#include "EffectFactory.h"
#include "EffectCreationInfo.h"

class AudioEngine
{
private:
	EffectChainExchange chainExchange;
	EffectChain* activeChain = nullptr;
	EffectChain* chainWaitingToReturn = nullptr;
	
	std::unique_ptr<EffectChain> pendingChain;
	bool isPendingChainPrepared = false;
	std::vector<EffectCreationInfo> currentEffectInfos;

	bool isPrepared = false;
	double sampleRate;
	int samplesPerBlock;
public:
	AudioEngine();
	~AudioEngine();

	void serviceQueues();

	bool addEffect(const EffectCreationInfo& info, int index);
	bool loadEffectChain(const std::vector<EffectCreationInfo>& effects);
	bool removeEffect(const juce::String& id);
	bool moveEffect(const juce::String& id, int newIndex);

	void process(juce::AudioBuffer<float>& buffer);
	void prepareToPlay(double sampleRate, int samplesPerBlock);
	void reset();

	AudioEffect* getEffect(const juce::String& id);

};