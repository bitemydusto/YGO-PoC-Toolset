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
		virtual uint16_t sourceID() const = 0;
	};

	class MOD_API PermanentEffect : public ZoneEffect
	{
	public:
		PermanentEffect(uint16_t sourceID);
		uint16_t sourceID() const override; 

	private:
		uint16_t _sourceID;
	};
	class MOD_API TemporaryEffect : public ZoneEffect
	{
	public:
		TemporaryEffect(uint16_t sourceID, uint8_t duration = 1);
		uint8_t duration() const;
		uint16_t sourceID() const override;

	private:
		uint16_t _sourceID;
		uint8_t _duration;
	};
	class MOD_API CounterEffect : public ZoneEffect
	{
	public:
		CounterEffect(uint16_t sourceID, uint8_t count);
		uint8_t count() const;
		uint16_t sourceID() const override;

	private:
		uint16_t _sourceID;
		uint8_t _count;
	};
}