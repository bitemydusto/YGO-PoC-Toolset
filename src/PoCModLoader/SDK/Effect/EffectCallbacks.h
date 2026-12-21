#pragma once

#include <cstdint>
#include "EffectContext.h"
#include "../Export.h"

namespace YGO
{
	// Returns true if the callback has finished
	// Modify the state variable for multiple-step callbacks (starts at 0)
	using EffectCallback = bool(*)(int& state, EffectContext* self, EffectContext* target);
	using EffectCondition = bool(*)(EffectContext* self, EffectContext* target);
	// Legacy callback for target/effect reuse, not necessary
	using EffectFilter = bool(*)(EffectContext* self, Zone zone);

	struct EffectCallbacks
	{
		EffectCallback effect = nullptr;
		EffectFilter filter = nullptr;
		EffectCondition condition = nullptr;
		EffectCallback cost = nullptr;
		EffectCallback target = nullptr;
	};

	MOD_API EffectCallbacks* GetEffectCallbacks(uint16_t cardID);
}
