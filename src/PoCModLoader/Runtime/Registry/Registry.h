#pragma once

#include <vector>
#include <cstdint>
#include "../../Engine/Structures/EffectScript.h"
#include "../../SDK/Effects/EffectCallbacks.h"
#include "../../Shared/Types/Types.h"

namespace Runtime::Registry
{
	using namespace Engine::Structures;
	using namespace YGO;
	using namespace Shared::Types;

	void RegisterEffectCallbacks(uint16_t cardID, EffectCallbacks callbacks);
	EffectScript* GetEffectScripts();

	void RegisterUnRevivable(uint16_t cardID);
	bool* GetUnRevivableCards();

	void RegisterSpiritMonster(uint16_t cardID);
	bool* GetSpiritMonsters();

	void RegisterFlipMonster(uint16_t cardID);
	bool* GetFlipMonsters();

	void RegisterTunerMonster(uint16_t cardID);
	bool* GetTunerMonsters();

	void RegisterSynchroMonster(uint16_t cardID);
	bool* GetSynchroMonsters();

	void RegisterSynchroSummonTrigger(uint16_t cardID);
	bool* GetSynchroSummonTriggers();

	void AddCardTag(uint16_t cardID, CardTag tag);
	std::vector<CardTag>* GetCardTags(uint16_t cardID);

	void RegisterZoneNegated(bool(*isNegates)(Zone zone));
	std::vector<bool(*)(Zone zone)>* GetZoneNegatedCallbacks();
}