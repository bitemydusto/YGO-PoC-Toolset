#pragma once

#include <cstdint>
#include "../../Engine/Structures/EffectScript.h"

namespace Runtime::Registry
{
	// Defined in Registry.cpp
	extern Engine::Structures::EffectScript effectScripts[4096];

	// The effect script table the game reads through the pointer at EFFECT_SCRIPT_LIST, indexed by card int ID
	inline Engine::Structures::EffectScript* GetEffectScripts()
	{
		return effectScripts;
	}
}
