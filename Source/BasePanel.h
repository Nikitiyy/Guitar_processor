/*
  ==============================================================================

    BasePanel.h
    Created: 21 Oct 2026 5:05:10pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

//==============================================================================
/*
*/
class BasePanel  : public juce::Component
{
public:
    BasePanel();
    void paint (juce::Graphics&) override;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BasePanel)
};
