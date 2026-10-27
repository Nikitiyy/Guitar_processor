/*
  ==============================================================================

    TunerComponent.h
    Created: 20 Oct 2026 6:13:45pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"

class TunerComponent : public BasePanel
{
public:
    TunerComponent();
    ~TunerComponent() override;
    void resized() override;
};