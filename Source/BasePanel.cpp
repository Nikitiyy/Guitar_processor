/*
  ==============================================================================

    BasePanel.cpp
    Created: 21 Oct 2026 5:05:10pm
    Author:  VICTUS

  ==============================================================================
*/

#include <JuceHeader.h>
#include "BasePanel.h"
#include "UIColours.h"

BasePanel::BasePanel()
{

}

void BasePanel::paint (juce::Graphics& g)
{
    g.setColour(UIColours::panels);
    float indent = 0.5f,
        filletRadius = 2.5f;//радиус скругления
    auto area = getLocalBounds().toFloat().reduced(indent);
    g.fillRoundedRectangle(area, filletRadius);
}


