/*
  ==============================================================================

    SideMenuComponent.h
    Created: 20 Oct 2026 6:14:28pm
    Author:  VICTUS

  ==============================================================================
*/

#pragma once
#include <JuceHeader.h>
#include "BasePanel.h"
class SideMenuComponent: public BasePanel
{
public:
    SideMenuComponent();
    ~SideMenuComponent() override;
    void resized() override;
};