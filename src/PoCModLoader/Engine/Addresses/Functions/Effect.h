#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::Effect
{
	inline constexpr uintptr_t GET_SPELL_SPEED = 0x0057e030;
	inline constexpr uintptr_t CAN_CARD_RESPOND = 0x0057e5c0;
	inline constexpr uintptr_t CAN_HAND_CARD_RESPOND = 0x0057e330;
	inline constexpr uintptr_t IS_CARD_PROHIBITED = 0x0056b440;
	inline constexpr uintptr_t HAS_EFFECT_ENTRY = 0x0056da20;
	inline constexpr uintptr_t INDEX_OF_ZONE_EFFECT = 0x0056d990;
	inline constexpr uintptr_t ZONE_TARGET_VALID = 0x005833e0;
}
