#pragma once

#include <cstdint>
#include <vector>

// Summon related data that the patches read. Tables are indexed by the card's int ID.
namespace Runtime::Registry
{
	using SummonCondition = bool(*)(uint8_t side);
	using SummonStateFunction = uint32_t(*)();
	// Called after a summon trigger with the side and the zone of the summoned monster
	using SummonTriggerEvent = void(__stdcall*)(uint32_t playerIdx, uint32_t zoneIdx);

	void RegisterNormalSummonCondition(uint16_t cardID, SummonCondition condition);
	SummonCondition* GetNormalSummonConditions();

	void RegisterSpecialSummonCondition(uint16_t cardID, SummonCondition condition);
	SummonCondition* GetSpecialSummonConditions();

	struct InitialSummonState
	{
		bool registered = false;
		uint8_t stateCode = 0;
		bool useDefaultNS = false;
	};
	void RegisterInitialSummonState(uint16_t cardID, uint8_t stateCode, bool useDefaultNS);
	InitialSummonState* GetInitialSummonStates();

	// Summon state machines by state code
	void RegisterSummonState(uint8_t stateCode, SummonStateFunction state);
	SummonStateFunction* GetSummonStates();

	// Summon state machines by card
	struct CardSummonState
	{
		SummonStateFunction state = nullptr;
		bool useDefaultNS = false;
	};
	void RegisterCardSummonState(uint16_t cardID, SummonStateFunction state, bool useDefaultNS);
	CardSummonState* GetCardSummonStates();

	// Monsters that are summoned from the extra deck with a custom procedure
	struct ExtraSummon
	{
		uint16_t cardIntID;
		SummonCondition condition;
		SummonStateFunction state;
	};
	void RegisterExtraSummon(uint16_t cardID, SummonCondition condition, SummonStateFunction state);
	const std::vector<ExtraSummon>& GetExtraSummons();

	void RegisterNormalSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event);
	const std::vector<SummonTriggerEvent>& GetNormalSummonCustomTriggers(uint16_t cardIntID);

	void RegisterSpecialSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event);
	const std::vector<SummonTriggerEvent>& GetSpecialSummonCustomTriggers(uint16_t cardIntID);
}
