#pragma once

#include <cstdint>
#include "Card.h"
#include "../Export.h"

namespace YGO
{
	enum class MOD_API ZoneEffectType : uint8_t
	{
		Equip = 0x1,
		Absorb = 0x5,
		Permanent = 0xb,
		Temporary = 0xc,
		WithCounter = 0xd,
		OncePerTurnFlag = 0xf
	};

	struct MOD_API ZoneEffect
	{
		ZoneEffectType type;
		uint16_t sourceID;
		uint8_t param;
		uint8_t duration;

		static ZoneEffect PermanentEffect(uint16_t sourceID, uint8_t param = 0);
		static ZoneEffect TemporaryEffect(uint16_t sourceID, uint8_t duration = 1);
	};
}