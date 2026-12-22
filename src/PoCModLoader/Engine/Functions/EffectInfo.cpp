#include "EffectInfo.h"
#include "../Addresses/Functions/Effect.h"

namespace Engine::Functions::Effect
{
	uint32_t GetSpellSpeed(uint16_t intID)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint16_t)>(Addresses::Functions::Effect::GET_SPELL_SPEED)(intID);
	}
	uint32_t CanCardRespond(Engine::Structures::EffectBlock* self, Engine::Structures::EffectBlock* source)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(Engine::Structures::EffectBlock*, Engine::Structures::EffectBlock*)>(Addresses::Functions::Effect::CAN_CARD_RESPOND)(self, source);
	}
	uint32_t CanHandCardRespond(Engine::Structures::EffectBlock* target, uint32_t respondingSide, uint32_t handIdx)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(Engine::Structures::EffectBlock*, uint32_t, uint32_t)>(Addresses::Functions::Effect::CAN_HAND_CARD_RESPOND)(target, respondingSide, handIdx);
	}
	uint32_t IsCardProhibited(uint32_t cardIntID, uint32_t param2)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Effect::IS_CARD_PROHIBITED)(cardIntID, param2);
	}
	int HasEffectEntry(uint32_t side, uint32_t zone, uint32_t effectID)
	{
		return reinterpret_cast<int(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Effect::HAS_EFFECT_ENTRY)(side, zone, effectID);
	}
	int IndexOfZoneEffect(uint32_t side, uint32_t zone, uint32_t effectID)
	{
		return reinterpret_cast<int(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Effect::INDEX_OF_ZONE_EFFECT)(side, zone, effectID);
	}
	bool ZoneTargetValid(Engine::Structures::EffectBlock* self, int index, uint32_t* targets)
	{
		return reinterpret_cast<bool(__cdecl*)(Engine::Structures::EffectBlock*, int, uint32_t*)>(Addresses::Functions::Effect::ZONE_TARGET_VALID)(self, index, targets);
	}	
}
