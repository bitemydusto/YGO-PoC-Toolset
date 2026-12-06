#pragma once

#include <cstdint>

namespace Engine::Addresses::Data::Misc
{
	// Bit 1 is cleared when a custom summon state machine finishes
	inline constexpr uintptr_t SUMMON_RUNNING_FLAGS = 0x00a57804;
	// 0 = banned cards are allowed in decks
	inline constexpr uintptr_t DISALLOW_BANNED = 0x00a54dae;

	// Pointers to the card ID <-> card int ID lookup tables
	inline constexpr uintptr_t INT_ID_LIST_PTR = 0x005f2418;
	inline constexpr uintptr_t CARD_ID_LIST_PTR = 0x005f2450;

	// Stock limit table (dword per entry: low 12 bits = card ID, high 16 bits = limit)
	inline constexpr uintptr_t STOCK_LIMIT_TABLE = 0x005efbcc;
	inline constexpr uint32_t STOCK_LIMIT_COUNT = 38;

	inline constexpr uintptr_t STOCK_COLLECTION_START = 0x00a53ccc;
	inline constexpr uintptr_t STOCK_COLLECTION_END = 0x00a54582;
	inline constexpr uint32_t STOCK_COLLECTION_SIZE = 1115;

	inline constexpr uintptr_t MAIN_DECK = 0x00a54e60;
	inline constexpr uintptr_t SIDE_DECK = 0x00a54f00;
	inline constexpr uintptr_t EXTRA_DECK = 0x00a54f1e;
	inline constexpr uintptr_t MAIN_DECK_SIZE = 0x00a54f3c;
	inline constexpr uintptr_t SIDE_DECK_SIZE = 0x00a54f3e;
	inline constexpr uintptr_t EXTRA_DECK_SIZE = 0x00a54f40;
}
