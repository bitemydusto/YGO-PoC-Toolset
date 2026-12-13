#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::Selection
{
	inline constexpr uintptr_t GET_SELECTION_LIST_COUNT = 0x0040cb30;
	inline constexpr uintptr_t GET_SELECTED_ITEM = 0x0040cb00;
	inline constexpr uintptr_t SELECTION_CONFIRMED = 0x005aa450;
	inline constexpr uintptr_t DIALOG_CONFIRMED = 0x0040cac0;
}
