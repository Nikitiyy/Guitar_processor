/*
  ==============================================================================

    BossDS1.h
    Created: 3 Nov 2026 11:00:07am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include "Distortion.h"
#include <JuceHeader.h>
#include "EffectParameter.h"
class BossDS1 : public Distortion
{
protected:
    EffectParameter tone;
    EffectParameter dist;
	void applyDist(float* channelData, int size, float gain);
	float calcGain();
	void applyTone(float* channelData, int size, int tone);
	float calcTone();
public:
	BossDS1(int id, const juce::String name, float level, float tone, float dist);
	~BossDS1() {}
	void process(juce::AudioBuffer<float>& buffer) override;
	void prepareToPlay(double samplesRate, int samplePerBlock) override;
	void reset() override;
	void setTone(float newTone) { tone.setValue(newTone); }
	float getTone() const { return tone.getValue(); }
	void setDist(float newDist) { dist.setValue(newDist); }
	float getDist() const { return dist.getValue(); }
};
