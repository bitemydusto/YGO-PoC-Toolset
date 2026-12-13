#pragma once

#include <cstdint>

namespace Engine::Functions::Fusion
{
	// The names below are provisional, they are based on how CanFuse uses them
	uint32_t FindMaterialSlot(uint32_t player, uint32_t materialID, uint32_t excludedSlot1, uint32_t excludedSlot2);
	uint32_t GetSlotCardId(uint32_t player, uint32_t slot);
	bool IsCardLocked(uint32_t cardId);
	bool IsFieldZoneUsable(uint32_t player, uint32_t zone);
	// Returns true if both fusion material slots are locked
	bool BothLocked(uint32_t player, uint16_t slotA, uint16_t slotB);
	// Returns true if using the material in the given slot would free up a monster zone
	bool FieldCanFreeZone(uint32_t player, uint16_t slot);
}
