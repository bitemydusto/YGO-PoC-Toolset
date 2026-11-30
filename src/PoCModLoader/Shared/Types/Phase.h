#pragma once

#include  <cstdint>

namespace Shared::Types
{
	enum class Phase : uint8_t
	{
		DrawPhase = 0,
		StandbyPhase = 1,
		MainPhase = 2,
		BattlePhase = 3,
		MainPhase2 = 4,
		EndPhase = 5,
	};
}