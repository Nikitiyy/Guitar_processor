/*
  ==============================================================================

    PresetsComponent.h
    Created: 20 Oct 2026 6:13:33pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"
class PresetsComponent : public BasePanel
{
public:
    PresetsComponent();
    ~PresetsComponent() override;
    void resized() override;

};