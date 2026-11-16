/*
  ==============================================================================

    Distortion.h
    Created: 3 Nov 2026 9:59:17am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include "AudioEffect.h"
#include <JuceHeader.h>
#include "EffectParameter.h"
class Distortion : public AudioEffect
{
protected:
	EffectParameter level;
public:
	Distortion(int id, const juce::String name, float level = 1.0f)
		: AudioEffect(id, EffectType::Distortion, name), level("Level", level)
	{
	}
	virtual ~Distortion() {}
	//virtual void process(juce::AudioBuffer<float>& buffer);
	void setLevel(float newLevel) { level.setValue(newLevel); }
	float getLevel() const { return level.getValue(); }
};