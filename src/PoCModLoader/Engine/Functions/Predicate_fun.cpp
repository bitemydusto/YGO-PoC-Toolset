#include "Predicate.h"
#include "../Addresses/Functions/Predicate.h"

namespace Engine::Functions::Predicate
{
	bool CanBeTargeted(uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<bool(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Predicate::CAN_BE_TARGETED)(side, zone);
	}
	bool IsFlipMonster(uint16_t cardIntID)
	{
		return reinterpret_cast<bool(__cdecl*)(uint32_t)>(Addresses::Functions::Predicate::IS_FLIP_MONSTER)(cardIntID);
	}
	bool CanBeSummonedByEffect(uint8_t side, uint16_t cardIntID)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Predicate::CAN_BE_SUMMONED_BY_EFFECT)(side, cardIntID) != 0;
	}
	bool HasInherentSummon(uint16_t cardIntID)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t)>(Addresses::Functions::Predicate::HAS_INHERENT_SUMMON)(cardIntID) != 0;
	}
}