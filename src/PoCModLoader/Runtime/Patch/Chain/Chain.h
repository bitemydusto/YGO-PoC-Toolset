#pragma once

#include <cstdint>
#include "../../../Engine/Structures/EffectBlock.h"

namespace Runtime::Patch::Chain
{
	void Install();

	inline void* gSpellSpeedTrampoline = nullptr;
	void SpellSpeed();

	inline void* gCorrectResponseWindowTrampoline = nullptr;
	void CorrectResponseWindow();

	inline void* gCanSideStartChainTrampoline = nullptr;
	void CanSideStartChain();

	inline void* gChainCardFromHandTrampoline = nullptr;
	void ChainCardFromHand();

	inline void* gOnEffectActivatedTrampoline = nullptr;
	void OnEffectActivated();

	inline void* gLeavesAfterResolvingTrampoline = nullptr;
	int __cdecl LeavesAfterResolving(Engine::Structures::EffectBlock* block);
}
