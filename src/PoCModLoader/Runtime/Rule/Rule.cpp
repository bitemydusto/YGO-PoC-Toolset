#include "../../SDK/Rule/Rule.h"
#include "../../Runtime/Registry/Registry.h"
#include "../../Runtime/Registry/EventRegistry.h"

namespace YGO::Rule
{
	void IsNegated(bool(*isNegates)(Zone zone))
	{
		Runtime::Registry::RegisterZoneNegated(isNegates);
	}

	void IsValidAttackTarget(bool(*isValid)(Zone attacker, Zone target))
	{
		Runtime::Registry::RegisterValidAttackTarget(isValid);
	}
}