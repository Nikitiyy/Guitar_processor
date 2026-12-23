/*
  ==============================================================================

    AudioEngine.cpp
    Created: 26 Nov 2026 2:26:15pm
    Author:  VICTUS

  ==============================================================================
*/

#include "AudioEngine.h"

AudioEngine::AudioEngine()
	: sampleRate(0), samplesPerBlock(0)
{
}

AudioEngine::~AudioEngine()
{
	if (activeChain != nullptr)
		delete activeChain;
	if (chainWaitingToReturn != nullptr)
		delete chainWaitingToReturn;
}

bool AudioEngine::addEffect(const EffectCreationInfo& info, int index)
{
	std::vector<EffectCreationInfo> effects = currentEffectInfos;
	if (index<0 || index>effects.size())
		return false;
	effects.insert(effects.begin() + index, info);
	return loadEffectChain(effects);
}

bool AudioEngine::removeEffect(const juce::String& id)
{
	std::vector<EffectCreationInfo> effects = currentEffectInfos;
	auto it = std::find_if(effects.begin(), effects.end(),
		[&id](const EffectCreationInfo& effect)
		{
			return effect.id == id;
		});
	if (it != effects.end())
	{
		effects.erase(it);
		return loadEffectChain(effects);
	}
	return false;
}

bool AudioEngine::moveEffect(const juce::String& id, int newIndex)
{
	std::vector<EffectCreationInfo> effects = currentEffectInfos;

	if (newIndex < 0 || newIndex >= static_cast<int>(effects.size()))
		return false;

	auto first = std::find_if(effects.begin(), effects.end(),
		[&id](const EffectCreationInfo& effect)
		{
			return effect.id == id;
		});
	if (first == effects.end())
		return false;

	int firstIndex = static_cast<int>(
		std::distance(effects.begin(), first));

	if (firstIndex == newIndex)
		return true;

	if (firstIndex < newIndex)
	{
		for (int i = firstIndex; i < newIndex; ++i)
			std::swap(effects[i], effects[i + 1]);
	}
	else
	{
		for (int i = firstIndex; i > newIndex; --i)
			std::swap(effects[i], effects[i - 1]);
	}
	return loadEffectChain(effects);
}

bool AudioEngine::loadEffectChain(const std::vector<EffectCreationInfo>& effects)
{
	std::unique_ptr<EffectChain> newChain = std::make_unique<EffectChain>();
	int i = 0;
	for (auto& info : effects)
	{
		auto effect = EffectFactory().createEffect(info);
		if (effect)
		{
			if (!newChain->addEffect(std::move(effect), i))
			{
				return false; // Failed to add effect to the chain
			}
			i++;
		}
		else
		{
			return false; // Failed to create an effect
		}
	}
	currentEffectInfos = effects;
	if (isPrepared)
	{
		newChain->prepareToPlay(sampleRate, samplesPerBlock);
		if (!chainExchange.publishNewChain(newChain))
		{
			pendingChain = std::move(newChain);
			isPendingChainPrepared = true;
			return false;
		}
		return true;
	} else
	{
		pendingChain = std::move(newChain);
		isPendingChainPrepared = false;
		return true;
	}	
}

void AudioEngine::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	this->sampleRate = sampleRate;
	this->samplesPerBlock = samplesPerBlock;
	isPrepared = true;

	if (pendingChain)
	{
		pendingChain->prepareToPlay(sampleRate, samplesPerBlock);
		isPendingChainPrepared = true;
	}

	if (activeChain != nullptr)
		activeChain->prepareToPlay(sampleRate, samplesPerBlock);
}

void AudioEngine::process(juce::AudioBuffer<float>& buffer)
{
	if (chainWaitingToReturn != nullptr)
	{
		if (chainExchange.returnOldChain(chainWaitingToReturn))
			chainWaitingToReturn = nullptr;
	}

	if (chainWaitingToReturn == nullptr)
	{
		auto newChain = chainExchange.getPendingChain();
		if (newChain != nullptr)
		{
			auto tempChain = activeChain;
			activeChain = newChain;
			chainWaitingToReturn = tempChain;
			if (chainWaitingToReturn != nullptr)
				if (chainExchange.returnOldChain(chainWaitingToReturn))
					chainWaitingToReturn = nullptr;
		
		}
	}

	if (activeChain != nullptr)
		activeChain->process(buffer);
}

void AudioEngine::reset()
{
	if (activeChain != nullptr)
		activeChain->reset();
}

AudioEffect* AudioEngine::getEffect(const juce::String& id)
{
	if (activeChain == nullptr)
		return nullptr;

	return activeChain->getEffect(id);
}

void AudioEngine::serviceQueues()
{
	chainExchange.collectRetiredChains();
	if (pendingChain && isPendingChainPrepared)
	{
		if (chainExchange.publishNewChain(pendingChain))
		{
			pendingChain = nullptr;
			isPendingChainPrepared = false;
		}
	}
}