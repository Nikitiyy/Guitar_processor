/*
  ==============================================================================

    EffectFactory.cpp
    Created: 22 Dec 2026 10:28:07am
    Author:  VICTUS

  ==============================================================================
*/

#include "EffectFactory.h"
#include "BossDS1.h"
std::unique_ptr<AudioEffect> EffectFactory::createEffect(const EffectCreationInfo& info)
{
    switch (info.type)
    {
	case EffectType::Distortion:
		switch (info.model)
		{
		case EffectModel::BOSS_DS1:
			return std::make_unique<BossDS1>(info.id);
		default: return nullptr;
		} break;
	case EffectType::Reverb:
	case EffectType::Chorus:
	case EffectType::Delay:
	case EffectType::AMP:
	case EffectType::Flanger:
	case EffectType::Phaser:
	case EffectType::Tremolo:
	case EffectType::WahWah:
	case EffectType::NAM:
	default: return nullptr;
    }
}