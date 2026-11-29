#pragma once

#include <cstdint>
#include <vector>
#include "../../Shared/Types/Types.h"
#include "../Effects/EffectCallbacks.h"

namespace YGO
{
	using CardTag = Shared::Types::CardTag;

	struct CardDefinition
	{
		uint16_t cardID;
		EffectCallbacks effect = {};
		std::vector<CardTag> tags;
		bool isTuner = false;
		bool isSynchro = false;
		bool isSpirit = false;
		bool isFlip = false;
		bool hasNormalSummonTrigger = false;
		bool hasSpecialSummonTrigger = false;
		bool isActivatable = false;
		bool isActivatableGrave = false;
		bool isActivatableSt = false;
		bool isActivatableHand = false;
		uint8_t spellSpeed = 1;
		CardLimit limitStatus = CardLimit::Unlimited;
		void* summonProcedure = nullptr;
		bool isUnrevivable = false;
		bool(*untargetableCondition)(Zone zone) = nullptr;
		bool(*unaffectedBySpellsCondition)(Zone zone) = nullptr;
		std::vector<uint16_t> fusionMaterials;
	};
}
