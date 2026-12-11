#pragma once

#include <cstdint>
#include "Zone.h"

namespace YGO
{
	struct BattleResultSide
	{
		Zone zone;
		bool attacker;
		bool destroyed;
	};
	struct BattleResult
	{
		BattleResultSide side[2];
		uint16_t damage;
	};
}
