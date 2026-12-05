#pragma once

#include <vector>
#include <cstdint>
#include "../../Engine/Structures/EffectScript.h"

namespace Runtime::Registry
{
	using namespace Engine::Structures;

	inline EffectScript effectScripts[4096];
	inline std::vector<uint16_t> unrevivableCards;

	void RegisterEffectScript(uint16_t cardID, EffectScript script);
	void RegisterUnRevivable(uint16_t cardID);
}