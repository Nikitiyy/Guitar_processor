/*
  ==============================================================================

    AudioEffect.h
    Created: 21 Oct 2026 9:19:35pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include "EffectType.h"
#include <JuceHeader.h>
class AudioEffect
{
protected:
	int id;
	EffectType type;
	juce::String name;
	bool enabled;
public:
	AudioEffect(int id, EffectType type, const juce::String name)
		: id(id), type(type), name(name), enabled(true)
	{
	}
	virtual ~AudioEffect() {}
	int getId() const { return id; }
	EffectType getType() const { return type; }
	const	juce::String& getName() const { return name; }
	bool isEnabled() const { return enabled; }
	void setEnabled(bool isEnabled) { enabled = isEnabled; }
	virtual void process(juce::AudioBuffer<float>& buffer) = 0;
	virtual void prepareToPlay(double sampleRate, int samplesPerBlock) = 0;
	virtual void reset() = 0;
};