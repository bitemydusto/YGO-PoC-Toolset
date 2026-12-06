#pragma once

#include <cstdint>
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Predicate
{
	void Install();

	inline void* gCanBeRevivedTrampoline = nullptr;
	void CanBeRevived();

	inline void* gIsFlipMonsterTrampoline = nullptr;
	void IsFlipMonster();

	inline void* gIsActivatableTrampoline = nullptr;
	void IsActivatable();

	inline void* gIsActivatableStTrampoline = nullptr;
	void IsActivatableSt();

	inline void* gHasInherentSpecialSummonTrampoline = nullptr;
	void HasInherentSpecialSummon();

	inline void* gHasEffectInHandTrampoline = nullptr;
	void HasEffectInHand();

	inline void* gHasEffectInHandTrampoline2 = nullptr;
	void HasEffectInHand2();

	inline void* gCanBeTargetedTrampoline = nullptr;
	void CanBeTargeted();

	inline void* gIsUnaffectedBySpellsTrampoline = nullptr;
	void IsUnaffectedBySpells();

	inline void* gCanBeSpecialSummonedByEffectTrampoline = nullptr;
	void CanBeSpecialSummonedByEffect();
}