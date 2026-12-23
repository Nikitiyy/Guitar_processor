/*
  ==============================================================================

    EffectFactory.h
    Created: 22 Dec 2026 10:28:07am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "AudioEffect.h"
#include "EffectCreationInfo.h"
class EffectFactory
{
public:
    std::unique_ptr<AudioEffect> createEffect(const EffectCreationInfo& info);
};

