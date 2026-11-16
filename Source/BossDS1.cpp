/*
  ==============================================================================

    BossDS1.cpp
    Created: 3 Nov 2026 11:00:07am
    Author:  VICTUS

  ==============================================================================
*/

#include "BossDS1.h"
#include <JuceHeader.h>

BossDS1::BossDS1(int id, const juce::String name, float level, float tone, float dist)
    : Distortion(id, name, level), tone("Tone", tone), dist("Dist", dist)
{
}

void BossDS1::process(juce::AudioBuffer<float>& buffer) 
{
    float* channelData;
    float gain = calcGain();//calculating gain value
    for (int channel = 0; channel < buffer.getNumChannels(); channel++)
    {
        channelData = buffer.getWritePointer(channel);
        applyDist(channelData, buffer.getNumSamples(), gain);//appling distortion to channel

    }
}

void BossDS1::applyDist(float* channelData, int size, float gain)
{
    for (int sample = 0; sample < size; sample++)
    {
        channelData[sample] = std::tanh(channelData[sample] * gain) / gain;
    }
}
float BossDS1::calcGain()
{
    const float minGain = 0.1f;
    const float maxGain = 20.0f;
    float distValue = dist.getValue();
    return minGain * std::pow(maxGain / minGain, distValue);
}
void BossDS1::applyTone(float* channelData, int size, int tone)
{
    
}
float BossDS1::calcTone()
{
    return 0;
}
void BossDS1::prepareToPlay(double sampleRate, int samplesPerBlock)
{

}
void BossDS1::reset()
{

}