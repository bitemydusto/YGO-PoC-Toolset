#include "Fusion.h"
#include "../Addresses/Functions/Fusion.h"

namespace Engine::Functions::Fusion
{
	uint32_t FindMaterialSlot(uint32_t player, uint32_t materialID, uint32_t excludedSlot1, uint32_t excludedSlot2)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t)>(Addresses::Functions::Fusion::FIND_MATERIAL_SLOT)(player, materialID, excludedSlot1, excludedSlot2);
	}
	uint32_t GetSlotCardId(uint32_t player, uint32_t slot)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Fusion::GET_SLOT_CARD_ID)(player, slot);
	}
	bool IsCardLocked(uint32_t cardId)
	{
		return reinterpret_cast<int(__cdecl*)(uint32_t)>(Addresses::Functions::Fusion::IS_CARD_LOCKED)(cardId) != 0;
	}
	bool IsFieldZoneUsable(uint32_t player, uint32_t zone)
	{
		return reinterpret_cast<int(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Fusion::IS_FIELD_ZONE_USABLE)(player, zone) != 0;
	}
	bool BothLocked(uint32_t player, uint16_t slotA, uint16_t slotB)
	{
		uint32_t idA = GetSlotCardId(player, slotA) & 0xFFFF;
		uint32_t idB = GetSlotCardId(player, slotB) & 0xFFFF;
		return IsCardLocked(idA) && IsCardLocked(idB);
	}
	bool FieldCanFreeZone(uint32_t player, uint16_t slot)
	{
		if ((slot & 0x4000) == 0) return false;
		return IsFieldZoneUsable(player, slot & 0xFFF);
	}
}
