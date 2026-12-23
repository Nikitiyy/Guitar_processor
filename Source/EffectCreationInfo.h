/*
  ==============================================================================

    EffectCreationInfo.h
    Created: 21 Dec 2026 7:14:08pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include "EffectType.h"
#include <JuceHeader.h>
#include "EffectModel.h"
struct EffectCreationInfo
{
    EffectType type;
	EffectModel model;
    juce::String id;
    juce::File filePath;
};