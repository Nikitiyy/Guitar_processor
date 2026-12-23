#pragma once
#include <JuceHeader.h>
#include "EffectChain.h"
#include <array>
#include <memory>
class EffectChainExchange
{
public:
    EffectChainExchange() = default;
    ~EffectChainExchange();

    bool publishNewChain(std::unique_ptr<EffectChain>& chain);
    EffectChain* getPendingChain();
    bool returnOldChain(EffectChain* chain);
    void collectRetiredChains();
    void preparePendingChains(double sampleRate, int samplesPerBlock);
private:
    static constexpr int QUEUE_SIZE = 4;

    juce::AbstractFifo newChainsFifo{ QUEUE_SIZE };
    juce::AbstractFifo retiredChainsFifo{ QUEUE_SIZE };

    std::array<EffectChain*, QUEUE_SIZE> newChains{};
    std::array<EffectChain*, QUEUE_SIZE> retiredChains{};
};
