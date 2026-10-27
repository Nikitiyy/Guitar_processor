/*
  ==============================================================================

    Head.h
    Created: 13 Oct 2026 11:02:37am
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"
class HeadComponent : public BasePanel {
public:
	HeadComponent();
	~HeadComponent() override;
	void paint(juce::Graphics& g) override;
	void resized() override;
private:
	std::unique_ptr<juce::Label> title;	
};