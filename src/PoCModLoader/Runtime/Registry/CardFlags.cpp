#include "CardFlags.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Addresses/Data/Misc.h"
#include <algorithm>

namespace Runtime::Registry
{
	namespace
	{
		bool activatableCards[4096] = {};
		bool activatableGraveCards[4096] = {};
		bool activatableStCards[4096] = {};
		bool activatableHandCards[4096] = {};
		bool staysAfterResolutionCards[4096] = {};
		bool inherentSpecialSummons[4096] = {};
		bool banishOnLeavingFieldCards[4096] = {};
		bool normalSummonTriggerCards[4096] = {};
		bool flipSummonTriggerCards[4096] = {};
		bool specialSummonTriggerCards[4096] = {};
		bool damageInflictedTriggerCards[4096] = {};
		uint8_t canBeSpecialSummonedByEffect[4096] = {};
		uint8_t spellSpeeds[4096] = {};
		uint16_t cardLimits[4096] = {};
		bool limitsInitialized = false;
		ZoneCondition unTargetableConditions[4096] = {};
		ZoneCondition unAffectedBySpellsConditions[4096] = {};
		FusionRecipe fusionRecipes[4096] = {};
		std::vector<uint8_t> responseWindows[4096] = {};

		uint16_t IntID(uint16_t cardID)
		{
			return static_cast<uint16_t>(Engine::Functions::CardProperty::GetCardIntId(cardID));
		}
		void EnsureLimits()
		{
			if (limitsInitialized) return;
			std::fill(cardLimits, cardLimits + 4096, static_cast<uint16_t>(3)); // Default limit is 3 for all cards
			limitsInitialized = true;
		}
	}

	void RegisterActivatable(uint16_t cardID) { activatableCards[IntID(cardID)] = true; }
	bool* GetActivatableCards() { return activatableCards; }

	void RegisterActivatableGrave(uint16_t cardID) { activatableGraveCards[IntID(cardID)] = true; }
	bool* GetActivatableGraveCards() { return activatableGraveCards; }

	void RegisterActivatableSt(uint16_t cardID) { activatableStCards[IntID(cardID)] = true; }
	bool* GetActivatableStCards() { return activatableStCards; }

	void RegisterActivatableHand(uint16_t cardID) { activatableHandCards[IntID(cardID)] = true; }
	bool* GetActivatableHandCards() { return activatableHandCards; }

	void RegisterStaysAfterResolution(uint16_t cardID) { staysAfterResolutionCards[IntID(cardID)] = true; }
	bool* GetStaysAfterResolutionCards() { return staysAfterResolutionCards; }

	void RegisterInherentSpecialSummon(uint16_t cardID, bool firstOnly)
	{
		uint16_t idx = IntID(cardID);
		if (inherentSpecialSummons[idx]) return;

		inherentSpecialSummons[idx] = true;
		if (!firstOnly) RegisterUnRevivable(cardID);
	}
	bool* GetInherentSpecialSummons() { return inherentSpecialSummons; }

	void RegisterBanishOnLeavingField(uint16_t cardID) { banishOnLeavingFieldCards[IntID(cardID)] = true; }
	bool* GetBanishOnLeavingFieldCards() { return banishOnLeavingFieldCards; }

	void RegisterNormalSummonTrigger(uint16_t cardID) { normalSummonTriggerCards[IntID(cardID)] = true; }
	bool* GetNormalSummonTriggerCards() { return normalSummonTriggerCards; }
	void RegisterFlipSummonTrigger(uint16_t cardID) { flipSummonTriggerCards[IntID(cardID)] = true; }
	bool* GetFlipSummonTriggerCards() { return flipSummonTriggerCards; }

	void RegisterSpecialSummonTrigger(uint16_t cardID) { specialSummonTriggerCards[IntID(cardID)] = true; }
	bool* GetSpecialSummonTriggerCards() { return specialSummonTriggerCards; }

	void RegisterCanBeSpecialSummonedByEffect(uint16_t cardID, bool canBeSpecialSummoned)
	{
		uint16_t idx = IntID(cardID);
		if (canBeSpecialSummonedByEffect[idx] != 0) return;

		canBeSpecialSummonedByEffect[idx] = canBeSpecialSummoned ? 1 : 2;
	}
	uint8_t* GetCanBeSpecialSummonedByEffect() { return canBeSpecialSummonedByEffect; }

	void RegisterSpellSpeed(uint16_t cardID, Shared::Types::SpellSpeed speed)
	{
		uint16_t idx = IntID(cardID);
		if (spellSpeeds[idx] != 0) return;

		spellSpeeds[idx] = static_cast<uint8_t>(speed);
	}
	uint8_t* GetSpellSpeeds() { return spellSpeeds; }

	void RegisterCardLimit(uint16_t cardID, Shared::Types::CardLimit limit)
	{
		EnsureLimits();
		cardLimits[IntID(cardID)] = static_cast<uint16_t>(limit);
	}
	uint16_t* GetCardLimits()
	{
		EnsureLimits();
		return cardLimits;
	}
	void LoadStockCardLimits()
	{
		EnsureLimits();
		using namespace Engine::Addresses::Data::Misc;

		auto limitArray = reinterpret_cast<uint32_t*>(STOCK_LIMIT_TABLE);
		for (uint32_t i = 0; i < STOCK_LIMIT_COUNT; i++)
		{
			uint32_t item = limitArray[i];
			uint16_t cardID = item & 0xFFF;
			uint16_t limit = (item >> 16) & 0xFFFF;
			cardLimits[IntID(cardID)] = limit;
		}
	}

	void RegisterUnTargetable(uint16_t cardID, ZoneCondition condition)
	{
		uint16_t idx = IntID(cardID);
		if (unTargetableConditions[idx]) return;

		unTargetableConditions[idx] = condition;
	}
	ZoneCondition* GetUnTargetableConditions() { return unTargetableConditions; }

	void RegisterUnAffectedBySpells(uint16_t cardID, ZoneCondition condition)
	{
		uint16_t idx = IntID(cardID);
		if (unAffectedBySpellsConditions[idx]) return;

		unAffectedBySpellsConditions[idx] = condition;
	}
	ZoneCondition* GetUnAffectedBySpellsConditions() { return unAffectedBySpellsConditions; }

	void RegisterFusion(uint16_t cardID, const std::vector<uint16_t>& materials)
	{
		if (materials.size() < 2 || materials.size() > 3) return;

		auto& recipe = fusionRecipes[IntID(cardID)];
		recipe.result = cardID;
		recipe.count = static_cast<uint8_t>(materials.size());
		for (size_t i = 0; i < materials.size(); i++)
		{
			recipe.materials[i] = materials[i];
		}
	}
	FusionRecipe* GetFusionRecipes() { return fusionRecipes; }

	void RegisterResponseWindow(uint16_t cardID, uint8_t responseWindow)
	{
		auto& windows = responseWindows[IntID(cardID)];
		if (std::find(windows.begin(), windows.end(), responseWindow) != windows.end()) return;

		windows.push_back(responseWindow);
	}
	std::vector<uint8_t>* GetResponseWindows(uint16_t cardIntID)
	{
		return &responseWindows[cardIntID & 0xFFF];
	}
	void RegisterDamageInflictedTrigger(uint16_t cardID) { damageInflictedTriggerCards[IntID(cardID)] = true; }
	bool* GetDamageInflictedTriggersCards() { return damageInflictedTriggerCards; }
}
