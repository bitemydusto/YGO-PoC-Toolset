#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::Fusion
{
	// The names below are provisional, they are based on how the functions are used by CanFuse
	inline constexpr uintptr_t FIND_MATERIAL_SLOT = 0x00591a00;
	inline constexpr uintptr_t GET_SLOT_CARD_ID = 0x00591c90;
	inline constexpr uintptr_t IS_CARD_LOCKED = 0x00568580;
	inline constexpr uintptr_t IS_FIELD_ZONE_USABLE = 0x00569e10;
}
