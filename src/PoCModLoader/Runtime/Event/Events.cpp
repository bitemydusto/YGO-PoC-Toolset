#include "../../SDK/Event/Events.h"
#include "../../Runtime/Registry/EventRegistry.h"

namespace YGO::Event
{
	void OnPhase(Phase phase, void(*event)())
	{
		Runtime::Registry::RegisterPhaseEvent(phase, event);
	}
	void OnSummon(void(*event)(Zone zone))
	{
		Runtime::Registry::RegisterSummonEvent(event);
	}
	void OnEffectActivated(void(*event)(EffectContext* source, uint8_t respondingSide))
	{
		Runtime::Registry::RegisterEffectActivatedEvent(event);
	}
	void AfterDamageCalculation(void(*event)())
	{
		Runtime::Registry::RegisterAfterDamageCalculation(event);
	}
	void OnCardLeavingField(bool(*event)(Zone zone, Location& destination, bool& destroy, bool& banish, uint16_t sourceCardID))
	{
		Runtime::Registry::RegisterCardLeavingField(event);
	}
	void OnAttackDeclared(void(*event)(Zone attacker, Zone target, bool directAttack))
	{
		Runtime::Registry::RegisterAttackDeclared(event);
	}
}