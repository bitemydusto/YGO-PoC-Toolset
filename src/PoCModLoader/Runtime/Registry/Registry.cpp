#include "Registry.h"
#include <vector>
#include "../../Engine/Functions/CardProperty.h"

namespace Runtime::Registry
{
	void RegisterEffectScript(uint16_t cardID, EffectScript script)
	{
		uint16_t index = Engine::Functions::CardProperty::GetCardIntId(cardID);
		effectScripts[index].cardID = script.cardID;
		effectScripts[index].effect = script.effect;
		effectScripts[index].filter = script.filter;
		effectScripts[index].condition = script.condition;
		effectScripts[index].cost = script.cost;
		effectScripts[index].target = script.target;
	}
	void RegisterUnRevivable(uint16_t cardID)
	{
		for (const auto& id : unrevivableCards)
		{
			if (id == cardID) return;
		}
		unrevivableCards.push_back(cardID);
	}
	void AddCardTag(uint16_t cardID, Shared::Types::CardTag tag)
	{
		uint16_t index = Engine::Functions::CardProperty::GetCardIntId(cardID);
		for (const auto& existingTag : cardTags[index])
		{
			if (existingTag == tag) return;
		}

		cardTags[index].push_back(tag);
	}
	void RegisterSpiritMonster(uint16_t cardID)
	{
		for (const auto& id : spiritMonsters)
		{
			if (id == cardID) return;
		}
		spiritMonsters.push_back(cardID);
	}
	void RegisterFlipMonster(uint16_t cardID)
	{
		for (const auto& id : flipMonsters)
		{
			if (id == cardID) return;
		}
		flipMonsters.push_back(cardID);
	}
	void RegisterTunerMonster(uint16_t cardID)
	{
		for (const auto& id : tunerMonsters)
		{
			if (id == cardID) return;
		}
		tunerMonsters.push_back(cardID);
	}
	void RegisterSynchroMonster(uint16_t cardID)
	{
		for (const auto& id : synchroMonsters)
		{
			if (id == cardID) return;
		}
		synchroMonsters.push_back(cardID);
	}
}