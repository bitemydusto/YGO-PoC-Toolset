#include "EventRegistry.h"
#include "../../Engine/Functions/CardProperty.h"

namespace Runtime::Registry
{
	namespace
	{
		std::vector<PhaseHook> phaseHooks;
		std::vector<SummonEvent> summonEvents;
		std::vector<EffectActivatedEvent> effectActivatedEvents;
		std::vector<DamageCalculationEvent> afterDamageCalculationEvents;
		std::vector<LosingBattleEvent> monsterLosingBattleEvents;
		std::vector<CanMonsterAttackCondition> canMonsterAttackConditions;
		CanMonsterAttackCondition canMonsterAttackConditionsByCard[4096] = {};
		std::vector<ValidAttackTargetCondition> validAttackTargetConditions;
		StatChange statChanges[4096] = {};
		StatChange statChangeEffects[4096] = {};
		StatChange statChangeEquips[4096] = {};
		std::vector<LeavingFieldEvent> cardLeavingFieldEvents;
		SentToGraveTrigger sentToGraveTriggers[4096] = {};
		SentToGraveTrigger destroyedByBattleTriggers[4096] = {};
		std::vector<AttackDeclaredEvent> attackDeclaredEvents;


		uint16_t IntID(uint16_t cardID)
		{
			return static_cast<uint16_t>(Engine::Functions::CardProperty::GetCardIntId(cardID));
		}
	}

	void RegisterPhaseEvent(Shared::Types::Phase phase, PhaseEvent event, bool onBothComputers)
	{
		phaseHooks.push_back({ phase, event, false, onBothComputers });
	}
	std::vector<PhaseHook>& GetPhaseHooks() { return phaseHooks; }

	void RegisterSummonEvent(SummonEvent event) { summonEvents.push_back(event); }
	const std::vector<SummonEvent>& GetSummonEvents() { return summonEvents; }

	void RegisterEffectActivatedEvent(EffectActivatedEvent event) { effectActivatedEvents.push_back(event); }
	const std::vector<EffectActivatedEvent>& GetEffectActivatedEvents() { return effectActivatedEvents; }

	void RegisterAfterDamageCalculation(DamageCalculationEvent event) { afterDamageCalculationEvents.push_back(event); }
	const std::vector<DamageCalculationEvent>& GetAfterDamageCalculationEvents() { return afterDamageCalculationEvents; }

	void RegisterMonsterLosingBattle(LosingBattleEvent event) { monsterLosingBattleEvents.push_back(event); }
	const std::vector<LosingBattleEvent>& GetMonsterLosingBattleEvents() { return monsterLosingBattleEvents; }

	void RegisterCanMonsterAttack(CanMonsterAttackCondition condition) { canMonsterAttackConditions.push_back(condition); }
	void RegisterCanMonsterAttack(uint16_t cardID, CanMonsterAttackCondition condition)
	{
		uint16_t idx = IntID(cardID);
		canMonsterAttackConditionsByCard[idx] = condition;
	}
	const std::vector<CanMonsterAttackCondition>& GetCanMonsterAttackConditions() { return canMonsterAttackConditions; }
	const CanMonsterAttackCondition GetCanMonsterAttackConditions(uint16_t cardID)
	{
		return canMonsterAttackConditionsByCard[IntID(cardID)];
	}

	void RegisterValidAttackTarget(ValidAttackTargetCondition condition) { validAttackTargetConditions.push_back(condition); }
	const std::vector<ValidAttackTargetCondition>& GetValidAttackTargetConditions() { return validAttackTargetConditions; }

	void RegisterStatChange(uint16_t cardID, StatChange statChange)
	{
		uint16_t idx = IntID(cardID);
		if (statChanges[idx]) return;

		statChanges[idx] = statChange;
	}
	StatChange* GetStatChanges() { return statChanges; }

	void RegisterStatChangeEffect(uint16_t cardID, StatChange statChange)
	{
		uint16_t idx = IntID(cardID);
		if (statChangeEffects[idx]) return;

		statChangeEffects[idx] = statChange;
	}
	StatChange* GetStatChangeEffects() { return statChangeEffects; }

	void RegisterStatChangeEquip(uint16_t cardID, StatChange statChange)
	{
		uint16_t idx = IntID(cardID);
		if (statChangeEquips[idx]) return;

		statChangeEquips[idx] = statChange;
	}
	StatChange* GetStatChangeEquips() { return statChangeEquips; }

	void RegisterCardLeavingField(LeavingFieldEvent event) { cardLeavingFieldEvents.push_back(event); }
	const std::vector<LeavingFieldEvent>& GetCardLeavingFieldEvents() { return cardLeavingFieldEvents; }

	void RegisterSentToGraveTrigger(uint16_t cardID, SentToGraveEvent event)
	{
		auto& trigger = sentToGraveTriggers[IntID(cardID)];
		if (trigger.registered) return;

		trigger.registered = true;
		trigger.event = event;
	}
	SentToGraveTrigger* GetSentToGraveTriggers() { return sentToGraveTriggers; }

	void RegisterDestroyedByBattleTrigger(uint16_t cardID, SentToGraveEvent event)
	{
		auto& trigger = destroyedByBattleTriggers[IntID(cardID)];
		if (trigger.registered) return;
		trigger.registered = true;
		trigger.event = event;
	}
	SentToGraveTrigger* GetDestroyedByBattleTriggers() { return destroyedByBattleTriggers; }

	void RegisterAttackDeclared(AttackDeclaredEvent event) { attackDeclaredEvents.push_back(event); }
	const std::vector<AttackDeclaredEvent>& GetAttackDeclaredEvents() { return attackDeclaredEvents; }
}
