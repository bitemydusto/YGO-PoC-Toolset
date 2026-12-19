#pragma once

#include <cstdint>
#include "../../../SDK/Game/Zone.h"

namespace Runtime::Patch::Event
{
	void Install();

	inline void* gPhaseTrampoline = nullptr;
	void Phase();

	inline void* gSentToGraveTrampoline = nullptr;
	void SentToGrave();

	inline void* gSentToGraveTrampoline2 = nullptr;
	void SentToGrave2();

	inline void* gBanishOnLeavingFieldTrampoline = nullptr;
	void BanishOnLeavingField();

	inline void* gCardLeavingFieldTrampoline = nullptr;
	void CardLeavingField();

	inline void* gOnCardSetTrampoline = nullptr;
	void OnCardSet();

	inline void* gEffectResolveTrampoline = nullptr;
	void OnEffectResolve();

	// Built in phase events
	void ReturnSpiritsToHand();
	void ResetSpecialFlags();
	void OnSummon(YGO::Zone zone);
	void AfterDamageCalculation();
}
