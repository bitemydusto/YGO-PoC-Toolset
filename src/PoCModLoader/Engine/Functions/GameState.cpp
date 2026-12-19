#include "GameState.h"
#include "../Addresses/Functions/GameState.h"

namespace Engine::Functions::GameState
{
	uint32_t GetCurrentATK(uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::GameState::GET_CURRECT_ATK)(side, zone);
	}
	uint32_t GetCurrentDEF(uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::GameState::GET_CURRECT_DEF)(side, zone);
	}
	uint32_t IsCardFaceUpOnField(uint16_t cardID)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t)>(Addresses::Functions::GameState::IS_CARD_FACE_UP_ON_FIELD)(cardID);
	}
	uint32_t IsCardFaceUpOnSideOfField(uint8_t side, uint16_t cardID)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::GameState::IS_CARD_FACE_UP_ON_SIDE_OF_FIELD)(side, cardID);
	}
	uint32_t NumberOfEmptyValidSummonZones(uint8_t side)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t)>(Addresses::Functions::GameState::NUM_OF_EMPTY_VALID_SUMMON_ZONES)(side);
	}
	uint32_t NumberOfTributableMonsters(uint8_t playerIdx, int excludedZonePack)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, int)>(Addresses::Functions::GameState::NUM_OF_TRIBUTABLE_MONSTERS)(playerIdx, excludedZonePack);
	}
	uint32_t  CanPlayerSummon(uint8_t playerIdx)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint8_t)>(Addresses::Functions::GameState::CAN_PLAYER_SUMMON)(playerIdx);
	}
	uint32_t CanBeRevived(unsigned int* cardDWORD)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(unsigned int*)>(Addresses::Functions::GameState::CAN_BE_REVIVED)(cardDWORD);
	}
	uint32_t CanBeTributed(uint8_t playerIdx, uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::GameState::CAN_BE_TRIBUTED)(playerIdx, side, zone);
	}
	uint32_t CanBeUsedForTributeSummon(uint8_t playerIdx, uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t)>(Addresses::Functions::GameState::CAN_BE_USED_FOR_TRIBUTE_SUMMON)(playerIdx, side, zone);
	}
	uint32_t GetSummonZone(uint8_t playerIdx)
	{
		return reinterpret_cast<uint32_t(__cdecl*)(uint8_t)>(Addresses::Functions::GameState::GET_SUMMON_ZONE)(playerIdx);
	}
}