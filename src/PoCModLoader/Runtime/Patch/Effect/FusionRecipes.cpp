#include "Effect.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Functions/EffectInfo.h"
#include "../../../Engine/Functions/Fusion.h"
#include "../../../Engine/Functions/GameState.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Effect
{
	using namespace Engine::Functions;
	using Runtime::Registry::FusionRecipe;

	namespace
	{
		// Returns the recipe of the fusion monster, or nullptr if it doesn't have one
		FusionRecipe* FindRecipe(uint16_t cardIntID)
		{
			uint16_t cardID = CardProperty::GetCardId(cardIntID);
			FusionRecipe& recipe = Runtime::Registry::GetFusionRecipes()[cardIntID];
			if (recipe.count != 0 && recipe.result == cardID) return &recipe;

			return nullptr;
		}
	}

	uint32_t __cdecl GetNumOfFusionReqs(uint32_t _cardIntID)
	{
		auto recipe = FindRecipe(_cardIntID & 0xFFF);
		return recipe ? recipe->count : 0;
	}
	int __cdecl GetFusionMaterial(uint32_t _cardIntID, uint32_t materialIndex)
	{
		auto recipe = FindRecipe(_cardIntID & 0xFFF);
		if (!recipe) return 0;

		return CardProperty::GetCardIntId(recipe->materials[materialIndex]);
	}
	int __cdecl CanFuse(uint32_t player, uint32_t _fusionIntId, uint16_t* out)
	{
		uint32_t fusionIntId = _fusionIntId & 0xFFF;
		player &= 1;

		if (CardProperty::GetCardType(fusionIntId) >= 0x15) return 0;
		if (CardProperty::GetCardSubType(fusionIntId) != static_cast<uint32_t>(Shared::Types::CardSubType::FUSION)) return 0;

		if (Engine::Functions::Effect::IsCardProhibited(fusionIntId, 0xFFFFFFFF)) return 0;

		const uint32_t numOfReqs = GetNumOfFusionReqs(fusionIntId);
		if (numOfReqs != 2 && numOfReqs != 3) return 0;

		FusionRecipe& recipe = Runtime::Registry::GetFusionRecipes()[fusionIntId];
		if (recipe.result == 0) return 0;

		uint16_t need[3] = {};
		for (uint32_t i = 0; i < numOfReqs; i++)
		{
			need[i] = recipe.materials[i];
		}

		uint16_t slot1, slot2, slot3;

		if (numOfReqs == 2)
		{
			slot1 = (uint16_t)Fusion::FindMaterialSlot(player, need[0], 0xFFFF, 0xFFFF);
			out[1] = slot1;
			slot2 = (uint16_t)Fusion::FindMaterialSlot(player, need[1], slot1, 0xFFFF);
			out[0] = slot2;

			if (slot1 == 0xFFFF || slot2 == 0xFFFF) return 0;

			if (Fusion::BothLocked(player, out[0], out[1])) return 0;
		}
		else
		{
			slot1 = (uint16_t)Fusion::FindMaterialSlot(player, need[0], 0xFFFF, 0xFFFF);
			out[2] = slot1;
			slot2 = (uint16_t)Fusion::FindMaterialSlot(player, need[1], slot1, 0xFFFF);
			out[1] = slot2;
			slot3 = (uint16_t)Fusion::FindMaterialSlot(player, need[2], slot1, slot2);
			out[0] = slot3;

			if (slot1 == 0xFFFF || slot2 == 0xFFFF || slot3 == 0xFFFF) return 0;

			// Stock checks several pairs; reject if any forbidden pair is both locked
			if (Fusion::BothLocked(player, out[0], out[1])) return 0;
			if (Fusion::BothLocked(player, out[0], out[2])) return 0;
			if (Fusion::BothLocked(player, out[1], out[2])) return 0;
		}

		if (static_cast<int>(GameState::GetSummonZone(player)) >= 0) return 1;

		// No free zone: at least one material on field must free a zone
		if (numOfReqs == 2)
		{
			if (Fusion::FieldCanFreeZone(player, out[0]) || Fusion::FieldCanFreeZone(player, out[1])) return 1;
		}
		else
		{
			if (Fusion::FieldCanFreeZone(player, out[0]) ||
				Fusion::FieldCanFreeZone(player, out[1]) ||
				Fusion::FieldCanFreeZone(player, out[2]))
				return 1;
		}

		return 0;
	}
}
