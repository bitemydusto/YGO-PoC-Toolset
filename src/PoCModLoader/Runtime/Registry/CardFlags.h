#pragma once

#include <cstdint>
#include <vector>
#include "../../SDK/Game/Zone.h"
#include "../../Shared/Types/Types.h"
#include "Registry.h"
#include "../../SDK/Export.h"

// Per-card data that the patches read. Every table is indexed by the card's int ID.
// The Register functions take the real card ID, the same way the rest of the registry does.
namespace Runtime::Registry
{
	// The card has an effect that can be activated from the field (monster effects)
	void RegisterActivatable(uint16_t cardID);
	bool* GetActivatableCards();

	// The card has an effect that can be activated from the graveyard
	void RegisterActivatableGrave(uint16_t cardID);
	bool* GetActivatableGraveCards();

	// The card has an effect that can be activated from the spell/trap zone
	void RegisterActivatableSt(uint16_t cardID);
	bool* GetActivatableStCards();

	// The card has an effect that can be activated from the hand
	void RegisterActivatableHand(uint16_t cardID);
	bool* GetActivatableHandCards();

	// The Normal Spell or Trap stays on the field after it resolves
	void RegisterStaysAfterResolution(uint16_t cardID);
	bool* GetStaysAfterResolutionCards();

	// firstOnly = false also makes the card unrevivable
	void RegisterInherentSpecialSummon(uint16_t cardID, bool firstOnly);
	bool* GetInherentSpecialSummons();

	void RegisterBanishOnLeavingField(uint16_t cardID);
	bool* GetBanishOnLeavingFieldCards();

	void RegisterNormalSummonTrigger(uint16_t cardID);
	bool* GetNormalSummonTriggerCards();

	void RegisterFlipSummonTrigger(uint16_t cardID);
	bool* GetFlipSummonTriggerCards();

	void RegisterSpecialSummonTrigger(uint16_t cardID);
	bool* GetSpecialSummonTriggerCards();

	void RegisterDamageInflictedTrigger(uint16_t cardID);
	bool* GetDamageInflictedTriggersCards();

	// 0 = not registered (game default), 1 = can be special summoned by effects, 2 = cannot
	void RegisterCanBeSpecialSummonedByEffect(uint16_t cardID, bool canBeSpecialSummoned);
	uint8_t* GetCanBeSpecialSummonedByEffect();

	// 0 = not registered (game default)
	void RegisterSpellSpeed(uint16_t cardID, Shared::Types::SpellSpeed speed);
	uint8_t* GetSpellSpeeds();

	// Overrides the limit status of the card. Cards that are not overridden use the stock limits.
	MOD_API void RegisterCardLimit(uint16_t cardID, Shared::Types::CardLimit limit);
	MOD_API uint16_t* GetCardLimits();
	// Loads the stock limit list from the game's memory
	MOD_API void LoadStockCardLimits();

	using ZoneCondition = bool(*)(YGO::Zone zone);
	void RegisterUnTargetable(uint16_t cardID, ZoneCondition condition);
	ZoneCondition* GetUnTargetableConditions();
	void RegisterUnAffectedBySpells(uint16_t cardID, ZoneCondition condition);
	ZoneCondition* GetUnAffectedBySpellsConditions();

	struct FusionRecipe
	{
		uint16_t result = 0;
		// 0 = no recipe, otherwise 2 or 3
		uint8_t count = 0;
		// Real card IDs
		uint16_t materials[3] = {};
	};
	void RegisterFusion(uint16_t cardID, const std::vector<uint16_t>& materials);
	FusionRecipe* GetFusionRecipes();

	// A response window the card can respond in. 0x3f means every window.
	void RegisterResponseWindow(uint16_t cardID, uint8_t responseWindow);
	std::vector<uint8_t>* GetResponseWindows(uint16_t cardIntID);
}
