#pragma once

#include <cstdint>

namespace Engine::Addresses::Functions::GameState
{
	inline constexpr uintptr_t GET_CURRECT_ATK = 0x0056f5e0;
	inline constexpr uintptr_t GET_CURRECT_DEF = 0x0056f600;
	inline constexpr uintptr_t IS_CARD_FACE_UP_ON_FIELD = 0x005699c0;
	inline constexpr uintptr_t IS_CARD_FACE_UP_ON_SIDE_OF_FIELD = 0x005699a0;
	inline constexpr uintptr_t NUM_OF_EMPTY_VALID_SUMMON_ZONES = 0x0056a000;
	inline constexpr uintptr_t NUM_OF_TRIBUTABLE_MONSTERS = 0x0056a200;
	inline constexpr uintptr_t CAN_PLAYER_SUMMON = 0x00570a90;
	inline constexpr uintptr_t CAN_BE_REVIVED = 0x00568bd0;
	inline constexpr uintptr_t CAN_BE_TRIBUTED = 0x0056a140;
	inline constexpr uintptr_t CAN_BE_USED_FOR_TRIBUTE_SUMMON = 0x0056a0d0;
	inline constexpr uintptr_t GET_SUMMON_ZONE = 0x0056a030;
}