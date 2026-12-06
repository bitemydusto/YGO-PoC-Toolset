#pragma once

#include <cstdint>
#include "../Export.h"

namespace YGO
{
	using SummonProcedure = bool(*)(int& state);
	enum class MOD_API SummonRestriction : uint8_t
	{
		None = 0,
		SpecialFirst = 1,
		SpecialOnly = 2,
	};
	struct MOD_API SummonDefinition
	{
		bool hasInherentSpecialSummon = false;
		SummonRestriction summonRestriction = SummonRestriction::None;
		bool hasExtraSummon = false;

		bool(*normalSummonCondition)(uint8_t side) = nullptr;
		bool (*specialSummonCondition)(uint8_t side) = nullptr;

		SummonProcedure normalProcedure = nullptr;
		SummonProcedure specialProcedure = nullptr;
	};
}