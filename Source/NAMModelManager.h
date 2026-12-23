/*
  ==============================================================================

    NAMModelManager.h
    Created: 21 Dec 2026 6:06:44pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#pragma once

#include <JuceHeader.h>
#include <vector>

#include "NAMModelInfo.h"

class NAMModelManager
{
private:
    juce::File modelsDirectory;
    std::vector<NAMModelInfo> models;

public:
    NAMModelManager(const juce::File& directory);

    void scanModels();

    const std::vector<NAMModelInfo>& getModels() const;
    const NAMModelInfo* getModelById(const juce::String& id) const;
};