#pragma once

#include <cstdint>
#include "../Addresses/Data/GameState.h"

namespace Engine::Structures
{
	struct BattleResultSide
	{
		uint16_t ResultFlags;
		uint16_t IntID;
		uint32_t ATK;
		uint32_t DEF;
		uint32_t DamageTaken;
	};
	struct BattleResult
	{
		uint32_t StateFlags;
		BattleResultSide sides[2];

		static BattleResult* getBattleResult()
		{
			return reinterpret_cast<BattleResult*>(Engine::Addresses::Data::GameState::BATTLE_RESULT);
		}
		uint8_t GetSide(uint8_t index)
		{
			// 0 = attacker, 1 = defender
			return StateFlags >> index & 1;
		}
		uint8_t GetZone(uint8_t index)
		{
			// 0 = attacker, 1 = defender
			return StateFlags >> (8 + index * 3) & 7;
		}
	};
}