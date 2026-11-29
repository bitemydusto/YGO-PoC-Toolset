#pragma once

#include <cstdint>

namespace YGO
{
	enum class SummonRestriction : uint8_t
	{
		None = 0,
		SpecialFirst = 1,
		SpecialOnly = 2,
	};
	struct SummonDefinition
	{
		bool canNormalSummon = true;
		bool hasInherentSpecialSummon = false;
		SummonRestriction summonRestriction = SummonRestriction::None;
		bool hasExtraSummon = false;

		bool(*normalSummonCondition)(uint32_t playerIdx) = nullptr;
		bool (*specialSummonCondition)(uint32_t playerIdx) = nullptr;

		uint32_t(*summonState)() = nullptr;
	};
}