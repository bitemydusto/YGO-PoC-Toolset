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

	class MOD_API ZoneEffect
	{
	public:
		virtual ~ZoneEffect() = default;
		uint16_t sourceID = 0;
	};

	class PermanentEffect : public ZoneEffect
	{
	public:
		PermanentEffect(uint16_t sourceID);
		uint16_t sourceID;
	};
	class TemporaryEffect : public ZoneEffect
	{
	public:
		TemporaryEffect(uint16_t sourceID, uint8_t duration = 1);
		uint16_t sourceID;
		uint8_t duration;
	};
	class CounterEffect : public ZoneEffect
	{
	public:
		CounterEffect(uint16_t sourceID, uint8_t count);
		uint16_t sourceID;
		uint8_t count;
	};
}