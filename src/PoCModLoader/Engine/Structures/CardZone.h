#pragma once

#include <cstdint>
#include "Card.h"
#include "ZoneEffect.h"

namespace Engine::Structures
{
	struct CardZone
	{
		Card card;
		uint16_t unknown1;
		uint16_t status;
		uint16_t unknown2;
		uint16_t effectCount;
		uint16_t zoneEffectIDs[32];
		ZoneEffect zoneEffects[32];
		uint32_t stateFlags;

		bool IsFaceUp()
		{
			return (status & 2) != 0;
		}
		bool InAttackPosition()
		{
			return (status & 1) == 0;
		}
		bool WasNormalSummonedThisTurn()
		{
			return (stateFlags & 0x10000) != 0;
		}
		bool WasSpecialSummoned()
		{
			return (stateFlags & 0x8) != 0;
		}
		bool CanChangePosition()
		{
			return (stateFlags & 0x20000) == 0;
		}
		uint8_t GetTurnCounter()
		{
			return (status & 0x3C) >> 2;
		}
		uint8_t GetDeathCounter()
		{
			return (status & 0x1C0) >> 6;
		}
	};
}