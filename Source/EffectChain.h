
#pragma once

#include <vector>
#include <memory>
#include <JuceHeader.h>
#include <algorithm>
#include <iterator>
#include <utility>
#include "AudioEffect.h"
#include "EffectCreationInfo.h"

class EffectChain
{
private:
    std::vector<std::unique_ptr<AudioEffect>> effects;
    double sampleRate = 0.0;
    int samplesPerBlock = 0;
	static constexpr int MAX_EFFECTS = 9;
public:
    EffectChain() = default;
    bool addEffect(std::unique_ptr<AudioEffect> effect, int index);
    bool removeEffect(const juce::String& id);
    bool moveEffect(const juce::String& id, int newIndex);

    AudioEffect* getEffect(const juce::String& id);

    std::vector<EffectCreationInfo> getEffectCreationInfos() const;

    void process(juce::AudioBuffer<float>& buffer);
    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void reset();

    void clear();
};
