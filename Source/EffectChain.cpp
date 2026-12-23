/*
  ==============================================================================

    EffectChain.cpp
    Created: 26 Nov 2026 2:26:29pm
    Author:  VICTUS

  ==============================================================================
*/

#include "EffectChain.h"
#include "EffectSerialization.h"
#include "NAMEffect.h"

bool EffectChain::addEffect(std::unique_ptr<AudioEffect> effect, int index)
{
    if(!effect)
		return false;
	
	for (auto& e : effects)
	{
		if (e->getType() == effect->getType() || e->getId() == effect->getId())
		{
            return false;
		}
	}
    if (effects.size() < MAX_EFFECTS)
    {
        if (index >= 0 && index <= effects.size())
        {
            effects.insert(effects.begin() + index, std::move(effect));
            if (sampleRate > 0 && samplesPerBlock > 0) 
            {
				effects.at(index)->prepareToPlay(sampleRate, samplesPerBlock);
			}
            return true;
        }
    }
    return false;
}

bool EffectChain::removeEffect(const juce::String& id)
{
	auto it = std::find_if(effects.begin(), effects.end(),
		[&id](const std::unique_ptr<AudioEffect>& effect)
		{
			return effect->getId() == id;
		});
	if (it != effects.end())
	{
		effects.erase(it);
		return true;
	}
	return false;
}

bool EffectChain::moveEffect(const juce::String& id, int newIndex)
{
    if (newIndex < 0 || newIndex >= effects.size())
        return false;

    auto first = std::find_if(effects.begin(), effects.end(),
        [&id](const std::unique_ptr<AudioEffect>& effect)
        {
            return effect->getId() == id;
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

    return true;
}

AudioEffect* EffectChain::getEffect(const juce::String& id)
{
    auto it = std::find_if(effects.begin(), effects.end(),
        [&id](const std::unique_ptr<AudioEffect>& effect)
        {
            return effect->getId() == id;
        });

    if (it == effects.end())
        return nullptr;

    return it->get();
}

void EffectChain::process(juce::AudioBuffer<float>& buffer)
{
	for (auto& effect : effects)
	{
		if (effect->isEnabled())
			effect->process(buffer);
	}
}

void EffectChain::prepareToPlay(double sampleRate, int samplesPerBlock)
{
	this->sampleRate = sampleRate;
	this->samplesPerBlock = samplesPerBlock;
	if (sampleRate <= 0 || samplesPerBlock <= 0)
		return;
	for (auto& effect : effects)
	{
		effect->prepareToPlay(sampleRate, samplesPerBlock);
	}
}

void EffectChain::reset()
{
	for (auto& effect : effects)
	{
		effect->reset();
	}
}

void EffectChain::clear()
{
	effects.clear();
}

std::vector<EffectCreationInfo> EffectChain::getEffectCreationInfos() const
{
    std::vector<EffectCreationInfo> creationInfo;
    for (auto& e : effects)
    {
        EffectCreationInfo temp;
        temp.id = e->getId();
        temp.model = e->getModel();
        temp.type = e->getType();
        if (temp.model == EffectModel::NAM)
        {
            auto namEffect = dynamic_cast<NAMEffect*>(e.get());
            if (namEffect == nullptr)
                return {};
            temp.filePath = namEffect->getModelFilePath();
        }
        creationInfo.push_back(temp);
    }
    return creationInfo;
}