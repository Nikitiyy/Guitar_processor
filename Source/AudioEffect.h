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
#include "EffectModel.h"
class AudioEffect
{
protected:
	juce::String id;
	EffectType type;
	EffectModel model;
	juce::String name;
	bool enabled;
public:
	AudioEffect(juce::String id, EffectType type, EffectModel model, const std::string name)
		: id(id), type(type), model(model), name(name), enabled(true)
	{
	}
	virtual ~AudioEffect() {}
	juce::String getId() const { return id; }
	EffectType getType() const { return type; }
	EffectModel getModel() const { return model; }
	const	juce::String& getName() const { return name; }
	bool isEnabled() const { return enabled; }
	void setEnabled(bool isEnabled) { enabled = isEnabled; }
	virtual void process(juce::AudioBuffer<float>& buffer) = 0;
	virtual void prepareToPlay(double sampleRate, int samplesPerBlock) = 0;
	virtual void reset() = 0;
};