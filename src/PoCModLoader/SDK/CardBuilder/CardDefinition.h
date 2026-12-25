#pragma once

#include <cstdint>
#include <vector>
#include "../../Shared/Types/Types.h"
#include "../Effect/EffectCallbacks.h"
#include "../Game/Duel.h"
#include "../Export.h"
#include "SummonDefinition.h"
#include "../Game/Zone.h"

namespace YGO
{
	using CardTag = Shared::Types::CardTag;
	using CardLimit = Shared::Types::CardLimit;
	using SpellSpeed = Shared::Types::SpellSpeed;
	
	struct MOD_API CardDefinition
	{
		uint16_t cardID = 0;
		EffectCallbacks effect = {};
		std::vector<CardTag> tags;
		bool isTuner = false;
		bool isSynchro = false;
		bool isSpirit = false;
		bool isFlip = false;
		bool hasNormalSummonTrigger = false;
		bool hasFlipSummonTrigger = false;
		bool staysAfterResolution = false;
		void (*customNormalSummonTrigger)(Zone zone) = nullptr;
		bool hasSpecialSummonTrigger = false;
		void (*customSpecialSummonTrigger)(Zone zone) = nullptr;
		bool hasSentToGraveTrigger = false;
		void (*customSentToGraveTrigger)(Zone zone) = nullptr;
		bool hasDestroyedByBattleTrigger = false;
		void (*customDestroyedByBattleTrigger)(Zone zone) = nullptr;
		bool hasDamageInflictedTrigger = false;
		bool hasSynchroSummonTrigger = false;
		bool isActivatable = false;
		bool isActivatableGrave = false;
		bool isActivatableSt = false;
		bool isActivatableHand = false;
		SpellSpeed spellSpeed = SpellSpeed::Normal;
		CardLimit limitStatus = CardLimit::Unlimited;
		void* summonProcedure = nullptr;
		SummonDefinition summonDefinition = {};
		bool isUnrevivable = false;
		bool unSummonableByEffect = false;
		bool(*untargetableCondition)(Zone zone) = nullptr;
		bool(*unaffectedBySpellsCondition)(Zone zone) = nullptr;
		std::vector<uint16_t> fusionMaterials;
		void(*statModifier)(Zone zone, uint32_t& atk, uint32_t& def) = nullptr;
		void(*effectStatModifier)(Zone zone, uint32_t& atk, uint32_t& def) = nullptr;
		void(*equipModifier)(Zone zone, uint32_t& atk, uint32_t& def) = nullptr;
		bool(*attackCondition)(Zone zone) = nullptr;
		bool (*piercingCondition)(Zone zone) = nullptr;
		bool (*battleProtectionCondition)(Zone zone) = nullptr;
	};
}
