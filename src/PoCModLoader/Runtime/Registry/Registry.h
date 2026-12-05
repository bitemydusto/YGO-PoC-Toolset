#pragma once

#include <vector>
#include <cstdint>
#include "../../Engine/Structures/EffectScript.h"
#include "../../SDK/Effects/EffectCallbacks.h"
#include "../../Shared/Types/Types.h"

namespace Runtime::Registry
{
	using namespace Engine::Structures;

	inline static EffectScript effectScripts[4096];
	inline static YGO::EffectCallbacks effectCallbacks[4096];
	inline static std::vector<Shared::Types::CardTag> cardTags[4096];

	inline static std::vector<uint16_t> unrevivableCards;
	inline static std::vector<uint16_t> spiritMonsters;
	inline static std::vector<uint16_t> flipMonsters;
	inline static std::vector<uint16_t> tunerMonsters;
	inline static std::vector<uint16_t> synchroMonsters;

	void RegisterEffectScript(uint16_t cardID, EffectScript script);
	void RegisterUnRevivable(uint16_t cardID);
	void RegisterSpiritMonster(uint16_t cardID);
	void RegisterFlipMonster(uint16_t cardID);
	void RegisterTunerMonster(uint16_t cardID);
	void RegisterSynchroMonster(uint16_t cardID);

	void AddCardTag(uint16_t cardID, Shared::Types::CardTag tag);
}