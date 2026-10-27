/*
  ==============================================================================

    Head.cpp
    Created: 13 Oct 2026 11:02:37am
    Author:  VICTUS

  ==============================================================================
*/

#include "HeadComponent.h"
#include "UIColours.h"

HeadComponent::HeadComponent()
{

}

HeadComponent::~HeadComponent()
{

}

void HeadComponent::paint(juce::Graphics& g)
{
    BasePanel::paint(g);
    std::string name = "Guitar processor";
    g.setColour(UIColours::title);
    float fontSize = 35.0f,
        filletRadius = 8.0f;
    g.setFont(fontSize);
    g.drawFittedText(name, getLocalBounds().reduced(filletRadius), juce::Justification::left, 1);
}

void HeadComponent::resized() 
{

}

