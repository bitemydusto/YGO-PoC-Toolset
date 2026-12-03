#include "Registry.h"
#include <vector>

namespace Runtime::Registry
{
	void RegisterUnRevivable(uint16_t cardID)
	{
		for (const auto& id : unrevivableCards)
		{
			if (id == cardID) return;
		}
		unrevivableCards.push_back(cardID);
	}
}