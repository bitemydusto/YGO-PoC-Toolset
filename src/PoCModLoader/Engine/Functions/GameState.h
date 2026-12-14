#pragma once

#include <cstdint>

namespace Engine::Functions::GameState
{
	uint32_t GetCurrentATK(uint8_t side, uint8_t zone);
	uint32_t GetCurrentDEF(uint8_t side, uint8_t zone);
	// Returns the number of monsters on the field with the given cardID
	uint32_t IsCardFaceUpOnField(uint16_t cardID);
	// Returns the number of monsters on the field with the given cardID on the specified side
	uint32_t IsCardFaceUpOnSideOfField(uint8_t side, uint16_t cardID);
	uint32_t NumberOfEmptyValidSummonZones(uint8_t side);
	// excludedZonePack = (zone << 8) | side
	uint32_t NumberOfTributableMonsters(uint8_t playerIdx, int excludedZonePack = -1);
	uint32_t CanPlayerSummon(uint8_t playerIdx);
	uint32_t CanBeRevived(unsigned int* cardDWORD);
	uint32_t CanBeTributed(uint8_t playerIdx, uint8_t side, uint8_t zone);
	uint32_t CanBeUsedForTributeSummon(uint8_t playerIdx, uint8_t side, uint8_t zone);
	uint32_t GetSummonZone(uint8_t playerIdx);
}