#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::Deck
{
	inline constexpr uintptr_t GET_THIS_PACK = 0x005beaa0;
	inline constexpr uintptr_t GET_VERSION_MASK = 0x005beac0;
	inline constexpr uintptr_t GET_LIMITED_STATUS = 0x005be200;
	inline constexpr uintptr_t CAN_ADD_TO_DECK = 0x005be260;
}
