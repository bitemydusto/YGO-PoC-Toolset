#pragma once

#include <cstdint>
#include <functional>	
#include "../Export.h"
#include "../Game/Card.h"

namespace YGO
{
	// Returns true after the procedure has finished executing, and false if the procedure is still running
	using SummonProcedure = std::function<bool(int& state)>;
	using SummonCondition = std::function<bool(uint8_t side)>;
	// Returns true if the materials are valid for a synchro summon, and false otherwise
	using SynchroRule = std::function<bool(std::vector<Card> materials)>;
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

		SummonCondition normalSummonCondition = nullptr;
		SummonCondition specialSummonCondition = nullptr;

		SummonProcedure normalProcedure = nullptr;
		SummonProcedure specialProcedure = nullptr;

		SynchroRule synchroRule = nullptr;

		bool canBeNormalSummoned = true;
		bool canBeNormalSet = true;
	};
}