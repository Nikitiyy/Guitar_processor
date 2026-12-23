#include "EffectChainExchange.h"

bool EffectChainExchange::publishNewChain(std::unique_ptr<EffectChain>& chain)
{
    if (chain == nullptr)
        return false;

    int startIndex1, blockSize1;
    int startIndex2, blockSize2;
    newChainsFifo.prepareToWrite(
        1,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    if (blockSize1 + blockSize2 == 0)
        return false;

    int index = blockSize1 > 0 ? startIndex1 : startIndex2;
    newChains[index] = chain.release();
    newChainsFifo.finishedWrite(1);
    return true;
}

EffectChain* EffectChainExchange::getPendingChain()
{
    int startIndex1, blockSize1;
    int startIndex2, blockSize2;
    newChainsFifo.prepareToRead(
        1,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    if (blockSize1 + blockSize2 == 0)
        return nullptr;
    int index = blockSize1 > 0 ? startIndex1 : startIndex2;
    EffectChain* chain = newChains[index];
    newChainsFifo.finishedRead(1);
    return chain;
}

bool EffectChainExchange::returnOldChain(EffectChain* chain)
{
    if (chain == nullptr)
        return false;
    int startIndex1, blockSize1;
    int startIndex2, blockSize2;
    retiredChainsFifo.prepareToWrite(
        1,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    if (blockSize1 + blockSize2 == 0)
        return false;
    int index = blockSize1 > 0 ? startIndex1 : startIndex2;
    retiredChains[index] = chain;
    retiredChainsFifo.finishedWrite(1);
    return true;
}

void EffectChainExchange::collectRetiredChains()
{
    int startIndex1, blockSize1;
    int startIndex2, blockSize2;
    retiredChainsFifo.prepareToRead(
        QUEUE_SIZE,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    if (blockSize1 + blockSize2 == 0)
        return;
    for (int i = 0; i < blockSize1;i++)
    {
        delete retiredChains[startIndex1 + i];
        retiredChains[startIndex1 + i] = nullptr;
    }
    for (int i = 0; i < blockSize2;i++)
    {
        delete retiredChains[startIndex2 + i];
        retiredChains[startIndex2 + i] = nullptr;
    }
    retiredChainsFifo.finishedRead(blockSize1 + blockSize2);
}

EffectChainExchange::~EffectChainExchange()
{
    int startIndex1, blockSize1;
    int startIndex2, blockSize2;

    newChainsFifo.prepareToRead(
        QUEUE_SIZE,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    for (int i = 0;i < blockSize1;i++)
    {
        delete newChains[startIndex1 + i];
    }
    for (int i = 0;i < blockSize2;i++)
    {
        delete newChains[startIndex2 + i];
    }
    newChainsFifo.finishedRead(blockSize1 + blockSize2);

    retiredChainsFifo.prepareToRead(
        QUEUE_SIZE,
        startIndex1,
        blockSize1,
        startIndex2,
        blockSize2
    );
    for (int i = 0;i < blockSize1;i++)
    {
        delete retiredChains[startIndex1 + i];
    }
    for (int i = 0;i < blockSize2;i++)
    {
        delete retiredChains[startIndex2 + i];
    }
    retiredChainsFifo.finishedRead(blockSize1 + blockSize2);
}