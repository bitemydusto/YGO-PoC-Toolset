#include "../Registry/Registry.h"
#include "../Registry/CardFlags.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Structures/EffectScript.h"
#include <vector>

namespace Runtime::Patch
{
	void LoadDefaultData()
	{
		using Engine::Functions::CardProperty::GetCardIntId;
		using namespace Engine::Addresses::Data::GameState;

		// Stock effect scripts: 443 entries of 6 dwords, sorted by card ID
		auto stock = reinterpret_cast<const Engine::Structures::EffectScript*>(EFFECT_SCRIPT_LIST);
		auto scripts = Runtime::Registry::GetEffectScripts();
		for (size_t i = 0; i < 443; i++)
		{
			if (stock[i].cardID == 0) continue;
			scripts[GetCardIntId(stock[i].cardID) & 0xfff] = stock[i];
		}

		// Stock fusions: 52 two-material recipes, then 3 three-material recipes
		auto fusions = reinterpret_cast<const uint16_t*>(FUSION2_LIST);
		for (size_t i = 0; i < 52; i++, fusions += 3)
		{
			Runtime::Registry::RegisterFusion(fusions[0], { fusions[1], fusions[2] });
		}
		for (size_t i = 0; i < 3; i++, fusions += 4)
		{
			Runtime::Registry::RegisterFusion(fusions[0], { fusions[1], fusions[2], fusions[3] });
		}
	}
}