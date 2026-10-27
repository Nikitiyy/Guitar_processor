/*
  ==============================================================================

    EffectsChainComponent.h
    Created: 20 Oct 2026 6:13:57pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"

class EffectsChainComponent : public BasePanel
{
public:
    EffectsChainComponent();
    ~EffectsChainComponent() override;
    void paint(juce::Graphics& g) override;
    void resized() override;

};