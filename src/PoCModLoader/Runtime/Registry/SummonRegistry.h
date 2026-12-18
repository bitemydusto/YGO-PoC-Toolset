#pragma once

#include <cstdint>
#include <vector>
#include "../../SDK/CardBuilder/SummonDefinition.h"
#include "../../SDK/Game/Zone.h"

// Summon related data that the patches read. Tables are indexed by the card's int ID.
namespace Runtime::Registry
{
	struct NormalPromptRules
	{
		bool summon = true;
		bool set = true;
	};
	void RegisterNormalPromptRules(uint16_t cardID, bool summon, bool set);
	NormalPromptRules* GetNormalPromptRules(uint16_t cardIntID);
	struct SummonConditions
	{
		YGO::SummonCondition normal = nullptr;
		YGO::SummonCondition special = nullptr;
	};
	void RegisterSummonConditions(uint16_t cardID, YGO::SummonCondition normal, YGO::SummonCondition special);
	SummonConditions* GetSummonConditions();

	struct SummonProcedures
	{
		YGO::SummonProcedure normal = nullptr;
		YGO::SummonProcedure special = nullptr;
		bool extra = false;
	};
	void RegisterSummonProcedures(uint16_t cardID, YGO::SummonProcedure normal, YGO::SummonProcedure special, bool extra);
	SummonProcedures* GetSummonProcedures();


	// Called after a summon trigger with the side and the zone of the summoned monster
	using SummonTriggerEvent = void(*)(YGO::Zone zone);

	void RegisterNormalSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event);
	const std::vector<SummonTriggerEvent>& GetNormalSummonCustomTriggers(uint16_t cardIntID);

	void RegisterSpecialSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event);
	const std::vector<SummonTriggerEvent>& GetSpecialSummonCustomTriggers(uint16_t cardIntID);

	void RegisterSynchroRule(uint16_t cardID, YGO::SynchroRule rule);
	YGO::SynchroRule GetSynchroRule(uint16_t cardIntID);
}
