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
	}
	void OnEffectActivated(void(*event)(EffectBlock* source, uint8_t respondingSide))
	{
	}
}