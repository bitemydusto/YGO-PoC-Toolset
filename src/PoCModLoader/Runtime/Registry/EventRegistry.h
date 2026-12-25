#pragma once

#include <cstdint>
#include <vector>
#include <functional>
#include "../../SDK/Game/Zone.h"
#include "../../SDK/Effect/EffectContext.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../../Shared/Types/Types.h"

// Event subscriptions that the patches dispatch.
namespace Runtime::Registry
{
	// Phases
	using PhaseEvent = void(*)();
	struct PhaseHook
	{
		Shared::Types::Phase phase;
		PhaseEvent event;
		bool resolved;
		bool onBothComputers;
	};
	void RegisterPhaseEvent(Shared::Types::Phase phase, PhaseEvent event, bool onBothComputers = false);
	std::vector<PhaseHook>& GetPhaseHooks();

	// A monster is being summoned
	using SummonEvent = void(*)(YGO::Zone zone);
	void RegisterSummonEvent(SummonEvent event);
	const std::vector<SummonEvent>& GetSummonEvents();

	// An effect was activated and the other side can respond
	using EffectActivatedEvent = void(*)(YGO::EffectContext* ctx, uint8_t respondingSide);
	void RegisterEffectActivatedEvent(EffectActivatedEvent event);
	const std::vector<EffectActivatedEvent>& GetEffectActivatedEvents();

	// Battle
	using DamageCalculationEvent = void(*)();
	void RegisterAfterDamageCalculation(DamageCalculationEvent event);
	const std::vector<DamageCalculationEvent>& GetAfterDamageCalculationEvents();

	using LosingBattleEvent = void(__stdcall*)(uint32_t sideIdx, uint32_t zoneIdx, uint32_t* zone);
	void RegisterMonsterLosingBattle(LosingBattleEvent event);
	const std::vector<LosingBattleEvent>& GetMonsterLosingBattleEvents();

	using CanMonsterAttackCondition = bool(*)(YGO::Zone zone);
	void RegisterCanMonsterAttack(CanMonsterAttackCondition condition);
	void RegisterCanMonsterAttack(uint16_t cardID, CanMonsterAttackCondition condition);
	const std::vector<CanMonsterAttackCondition>& GetCanMonsterAttackConditions();
	const CanMonsterAttackCondition GetCanMonsterAttackConditions(uint16_t cardID);

	using ValidAttackTargetCondition = bool(*)(YGO::Zone attacker, YGO::Zone target);
	void RegisterValidAttackTarget(ValidAttackTargetCondition condition);
	const std::vector<ValidAttackTargetCondition>& GetValidAttackTargetConditions();

	// Stat changes. The functions modify the stats that are stored at statAddress.
	using StatChange = std::function<void(uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)>;
	// By monster
	void RegisterStatChange(uint16_t cardID, StatChange statChange);
	StatChange* GetStatChanges();
	// By effect
	void RegisterStatChangeEffect(uint16_t cardID, StatChange statChange);
	StatChange* GetStatChangeEffects();
	// By equip card
	void RegisterStatChangeEquip(uint16_t cardID, StatChange statChange);
	StatChange* GetStatChangeEquips();

	// A card is leaving the field. Return true from the callback to cancel the move.
	using LeavingFieldEvent = bool(*)(YGO::Zone zone, Shared::Types::Location& destination, bool& destroy, bool& banish, uint16_t sourceCardID);
	void RegisterCardLeavingField(LeavingFieldEvent event);
	const std::vector<LeavingFieldEvent>& GetCardLeavingFieldEvents();

	// A card was sent to the graveyard. A null event only marks the card as one that triggers an effect.
	using SentToGraveEvent = void(*)(YGO::Zone zone);
	struct SentToGraveTrigger
	{
		bool registered = false;
		SentToGraveEvent event = nullptr;
	};
	void RegisterSentToGraveTrigger(uint16_t cardID, SentToGraveEvent event);
	SentToGraveTrigger* GetSentToGraveTriggers();

	void RegisterDestroyedByBattleTrigger(uint16_t cardID, SentToGraveEvent event);
	SentToGraveTrigger* GetDestroyedByBattleTriggers();

	using AttackDeclaredEvent = void(*)(YGO::Zone attacker, YGO::Zone target, bool directAttack);
	void RegisterAttackDeclared(AttackDeclaredEvent event);
	const std::vector<AttackDeclaredEvent>& GetAttackDeclaredEvents();
}
