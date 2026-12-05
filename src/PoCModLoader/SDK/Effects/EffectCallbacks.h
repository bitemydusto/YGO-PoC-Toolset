#pragma once

#include <cstdint>
#include "EffectContext.h"

namespace YGO
{
	// Returns true if the callback has finished
	// Modify the state variable for multiple-step callbacks (starts at 0)
	using EffectCallback = bool(*)(int& state, EffectContext* self, EffectContext* target);

	struct EffectCallbacks
	{
		EffectCallback effect = nullptr;
		EffectCallback filter = nullptr;
		EffectCallback condition = nullptr;
		EffectCallback cost = nullptr;
		EffectCallback target = nullptr;
	};
}
