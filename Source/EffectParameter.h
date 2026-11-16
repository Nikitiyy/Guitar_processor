/*
  ==============================================================================

    EffectParameter.h
    Created: 3 Nov 2026 11:06:55am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include <algorithm>
class EffectParameter
{
private:
    float min = 0.0f;
    float max = 1.0f;
    juce::String name;
    float value;
public:
	EffectParameter(const juce::String& name, float value)
		: name(name), value(std::max(min, std::min(max, value)))
    { }
	juce::String getName() const { return name; }
	float getValue() const { return value; }
	void setValue(float newValue)
	{
		value = std::max(min, std::min(max, newValue));
	}
};