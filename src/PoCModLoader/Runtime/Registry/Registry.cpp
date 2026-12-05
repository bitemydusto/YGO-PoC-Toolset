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
}