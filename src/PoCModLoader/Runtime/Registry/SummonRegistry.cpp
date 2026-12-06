#include "SummonRegistry.h"
#include "../../Engine/Functions/CardProperty.h"

namespace Runtime::Registry
{
	namespace
	{
		SummonCondition normalSummonConditions[4096] = {};
		SummonCondition specialSummonConditions[4096] = {};
		InitialSummonState initialSummonStates[4096] = {};
		SummonStateFunction summonStates[256] = {};
		CardSummonState cardSummonStates[4096] = {};
		std::vector<ExtraSummon> extraSummons;
		std::vector<SummonTriggerEvent> normalSummonCustomTriggers[4096] = {};
		std::vector<SummonTriggerEvent> specialSummonCustomTriggers[4096] = {};

		uint16_t IntID(uint16_t cardID)
		{
			return static_cast<uint16_t>(Engine::Functions::CardProperty::GetCardIntId(cardID));
		}
	}

	void RegisterNormalSummonCondition(uint16_t cardID, SummonCondition condition)
	{
		uint16_t idx = IntID(cardID);
		if (normalSummonConditions[idx]) return;

		normalSummonConditions[idx] = condition;
	}
	SummonCondition* GetNormalSummonConditions() { return normalSummonConditions; }

	void RegisterSpecialSummonCondition(uint16_t cardID, SummonCondition condition)
	{
		uint16_t idx = IntID(cardID);
		if (specialSummonConditions[idx]) return;

		specialSummonConditions[idx] = condition;
	}
	SummonCondition* GetSpecialSummonConditions() { return specialSummonConditions; }

	void RegisterInitialSummonState(uint16_t cardID, uint8_t stateCode, bool useDefaultNS)
	{
		auto& state = initialSummonStates[IntID(cardID)];
		if (state.registered) return;

		state.registered = true;
		state.stateCode = stateCode;
		state.useDefaultNS = useDefaultNS;
	}
	InitialSummonState* GetInitialSummonStates() { return initialSummonStates; }

	void RegisterSummonState(uint8_t stateCode, SummonStateFunction state)
	{
		if (summonStates[stateCode]) return;

		summonStates[stateCode] = state;
	}
	SummonStateFunction* GetSummonStates() { return summonStates; }

	void RegisterCardSummonState(uint16_t cardID, SummonStateFunction state, bool useDefaultNS)
	{
		auto& entry = cardSummonStates[IntID(cardID)];
		if (entry.state) return;

		entry.state = state;
		entry.useDefaultNS = useDefaultNS;
	}
	CardSummonState* GetCardSummonStates() { return cardSummonStates; }

	void RegisterExtraSummon(uint16_t cardID, SummonCondition condition, SummonStateFunction state)
	{
		uint16_t idx = IntID(cardID);
		for (const auto& item : extraSummons)
		{
			if (item.cardIntID == idx) return;
		}
		extraSummons.push_back({ idx, condition, state });
	}
	const std::vector<ExtraSummon>& GetExtraSummons() { return extraSummons; }

	void RegisterNormalSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event)
	{
		normalSummonCustomTriggers[IntID(cardID)].push_back(event);
	}
	const std::vector<SummonTriggerEvent>& GetNormalSummonCustomTriggers(uint16_t cardIntID)
	{
		return normalSummonCustomTriggers[cardIntID & 0xFFF];
	}

	void RegisterSpecialSummonCustomTrigger(uint16_t cardID, SummonTriggerEvent event)
	{
		specialSummonCustomTriggers[IntID(cardID)].push_back(event);
	}
	const std::vector<SummonTriggerEvent>& GetSpecialSummonCustomTriggers(uint16_t cardIntID)
	{
		return specialSummonCustomTriggers[cardIntID & 0xFFF];
	}
}
