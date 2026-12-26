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

	// Second half of the move command (0x8E): adds the card to its new location
	void __cdecl AddMovedCard(uint32_t side, uint32_t location, uint32_t flags, uint32_t* card);
	// Start of the card move animation, once the card is in view: a card removed from the duel vanishes instead
	void MoveAnimation();

	// Built in phase events
	void ReturnSpiritsToHand();
	void ResetSpecialFlags();
	void OnSummon(YGO::Zone zone);
	void AfterDamageCalculation();
}
