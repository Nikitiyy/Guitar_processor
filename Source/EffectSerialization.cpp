/*
  ==============================================================================

    EffectSerialization.cpp
    Created: 22 Dec 2026 4:27:58pm
    Author:  VICTUS

  ==============================================================================
*/

#include "EffectSerialization.h"
namespace
{
	const std::map<EffectType, juce::String> effectTypeNames = {
		{ EffectType::None, "None" },
		{ EffectType::Distortion, "Distortion" },
		{ EffectType::Chorus, "Chorus" },
		{ EffectType::Delay, "Delay" },
		{ EffectType::Reverb, "Reverb" }
	};

	const std::map<EffectModel, juce::String> effectModelNames = {
		{ EffectModel::NAM, "NAM" },
		{ EffectModel::BOSS_DS1, "BOSS_DS1" }
	};
}

juce::String EffectSerialization::effectTypeToString(EffectType type)
{
	auto it = effectTypeNames.find(type);
	if (it != effectTypeNames.end())
	{
		return it->second;
	}
	return {};
}

bool EffectSerialization::stringToEffectType(const juce::String& value, EffectType& result)
{
	for (const auto& pair : effectTypeNames)
	{
		if (pair.second == value)
		{
			result = pair.first;
			return true;
		}
	}
	return false;
}

juce::String EffectSerialization::effectModelToString(EffectModel model)
{
	auto it = effectModelNames.find(model);
	if (it != effectModelNames.end())
	{
		return it->second;
	}
	return {};
}

bool EffectSerialization::stringToEffectModel(const juce::String& value, EffectModel& result)
{
	for (const auto& pair : effectModelNames)
	{
		if (pair.second == value)
		{
			result = pair.first;
			return true;
		}
	}
	return false;
}