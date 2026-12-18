#include "../../SDK/Rule/Rule.h"
#include "../../Runtime/Registry/Registry.h"

namespace YGO::Rule
{
	void IsNegated(bool(*isNegates)(Zone zone))
	{
		Runtime::Registry::RegisterZoneNegated(isNegates);
	}
}