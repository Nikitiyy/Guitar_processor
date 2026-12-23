/*
  ==============================================================================

    EffectSerialization.h
    Created: 22 Dec 2026 4:27:58pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "EffectType.h"
#include "EffectModel.h"
class EffectSerialization
{
public:
    static juce::String effectTypeToString(EffectType type);
    static bool stringToEffectType(const juce::String& value, EffectType& result);

    static juce::String effectModelToString(EffectModel model);
    static bool stringToEffectModel(const juce::String& value, EffectModel& result);
};