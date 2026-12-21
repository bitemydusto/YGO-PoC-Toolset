#include "../../SDK/Effect/EffectCallbacks.h"
#include "../Registry/Registry.h"

namespace YGO
{
	EffectCallbacks* GetEffectCallbacks(uint16_t cardID)
	{
		return Runtime::Registry::GetEffectCallbacks(cardID);
	}
}