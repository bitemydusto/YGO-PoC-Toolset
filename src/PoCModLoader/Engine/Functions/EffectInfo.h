#pragma once

#include <cstdint>
#include "../../Engine/Structures/EffectBlock.h"

namespace Engine::Functions::Effect
{
	// Returns the spell speed of the card (1 = normal, 2 = quick, 3 = counter)
	uint32_t GetSpellSpeed(uint16_t intID);
	// Returns non-zero if the card described by "self" can respond to the effect described by "source"
	uint32_t CanCardRespond(Engine::Structures::EffectBlock* self, Engine::Structures::EffectBlock* source);
	uint32_t CanHandCardRespond(Engine::Structures::EffectBlock* target, uint32_t respondingSide, uint32_t handIdx);
	uint32_t IsCardProhibited(uint32_t cardIntID, uint32_t param2);
	// Returns the number of effect entities of the given type on the zone
	int HasEffectEntry(uint32_t side, uint32_t zone, uint32_t effectID);
	// Returns the index of the effect entity of the given type on the zone
	int IndexOfZoneEffect(uint32_t side, uint32_t zone, uint32_t effectID);
	bool ZoneTargetValid(Engine::Structures::EffectBlock* self, int index, uint32_t* targets);
}
