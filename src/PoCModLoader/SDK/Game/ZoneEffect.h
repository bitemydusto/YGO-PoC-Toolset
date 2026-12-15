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
		ControlChange = 0xd,
		OncePerTurnFlag = 0xf
	};

	struct MOD_API ZoneEffect
	{
		ZoneEffectType type = (ZoneEffectType)0;
		uint16_t sourceID = 0;
		uint8_t param = 0;
		uint8_t duration = 0;

		static ZoneEffect PermanentEffect(uint16_t sourceID, uint8_t param = 0);
		static ZoneEffect TemporaryEffect(uint16_t sourceID, uint8_t duration = 1);
		static ZoneEffect ControlChangeEffect(uint16_t sourceID, uint8_t newOwner);
	};
}