#pragma once

#include <cstdint>
#include "Card.h"

#ifdef MODLOADER_EXPORTS
	#define MOD_API __declspec(dllexport)
#else
	#define MOD_API __declspec(dllimport)
#endif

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
	};

	class PermanentEffect : public ZoneEffect
	{
	public:
		PermanentEffect(Card* source);
		Card* source;
	};
	class TemporaryEffect : public ZoneEffect
	{
	public:
		TemporaryEffect(Card* source, uint8_t duration = 0);
		Card* source;
		uint8_t duration;
	};
	class CounterEffect : public ZoneEffect
	{
	public:
		CounterEffect(Card* source, uint8_t count);
		Card* source;
		uint8_t count;
	};
}