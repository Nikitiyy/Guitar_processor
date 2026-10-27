/*
  ==============================================================================

    WorkAreaComponent.h
    Created: 20 Oct 2026 6:14:11pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"
class WorkAreaComponent : public BasePanel
{
public:
    WorkAreaComponent();
    ~WorkAreaComponent() override;
    void resized() override;
};