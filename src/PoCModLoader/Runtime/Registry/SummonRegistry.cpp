#include "SummonRegistry.h"
#include "../../Engine/Functions/CardProperty.h"

namespace Runtime::Registry
{
	namespace
	{
		NormalPromptRules normalPromptRules[4096] = {};
		SummonConditions summonConditions[4096] = {};
		SummonProcedures summonProcedures[4096] = {};
		YGO::SynchroRule synchroRules[4096] = {};
		std::vector<SummonTriggerEvent> normalSummonCustomTriggers[4096] = {};
		std::vector<SummonTriggerEvent> specialSummonCustomTriggers[4096] = {};

		uint16_t IntID(uint16_t cardID)
		{
			return static_cast<uint16_t>(Engine::Functions::CardProperty::GetCardIntId(cardID));
		}
	}
	void RegisterNormalPromptRules(uint16_t cardID, bool summon, bool set)
	{
		normalPromptRules[IntID(cardID)] = { summon, set };
	}
	NormalPromptRules* GetNormalPromptRules(uint16_t cardIntID)
	{
		return &normalPromptRules[cardIntID & 0xFFF];
	}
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

	void RegisterSummonConditions(uint16_t cardID, YGO::SummonCondition normal, YGO::SummonCondition special)
	{
		auto& c = summonConditions[IntID(cardID)];
		if (c.normal || c.special) return;
		c = { normal, special };
	}
	SummonConditions* GetSummonConditions() { return summonConditions; }

	void RegisterSummonProcedures(uint16_t cardID, YGO::SummonProcedure normal, YGO::SummonProcedure special, bool extra)
	{
		auto& p = summonProcedures[IntID(cardID)];
		if (p.normal || p.special) return;
		p = { normal, special, extra };
	}
	SummonProcedures* GetSummonProcedures() { return summonProcedures; }

	void RegisterSynchroRule(uint16_t cardID, YGO::SynchroRule rule)
	{
		synchroRules[IntID(cardID)] = rule;
	}
	YGO::SynchroRule GetSynchroRule(uint16_t cardIntID)
	{
		return synchroRules[cardIntID & 0xFFF];
	}
}
