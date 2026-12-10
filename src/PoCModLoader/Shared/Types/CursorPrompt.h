#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class CursorPrompt : uint8_t
	{
		NormalSummon = 0,
		Activate = 3,
		Set = 4,
		SpecialSummon_ATK = 0xa,
		SpecialSummon_DEF = 0xb,
		ViewList = 0xc,
	};
}