#pragma once

#include <cstdint>

namespace Engine::Functions::Predicate
{
	bool CanBeTargeted(uint8_t side, uint8_t zone);
	bool IsFlipMonster(uint16_t cardIntID);
	bool CanBeSummonedByEffect(uint8_t side, uint16_t cardIntID);
	bool HasInherentSummon(uint16_t cardIntID);
}