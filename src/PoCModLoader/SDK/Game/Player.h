#pragma once

#include <cstdint>
#include "Card.h"
#include "Zone.h"
#include "../../Shared/Types/Types.h"

namespace YGO
{
	class Player
	{
		using Location = Shared::Types::Location;

	public:
		Player(uint8_t index);

		Player opponent();

		uint16_t LP();
		uint8_t cardsInHand();
		uint8_t cardsInDeck();
		uint8_t cardsInGrave();
		uint8_t cardsInExtra();
		uint8_t cardsInBanish();

		Zone zone(uint8_t index);
		Zone monsterZone(uint8_t index);
		Zone spellTrapZone(uint8_t index);
		Zone fieldSpellZone();

		Card hand(uint8_t index);
		Card deck(uint8_t index);
		Card grave(uint8_t index);
		Card extra(uint8_t index);
		Card banish(uint8_t index);

		void Draw(uint8_t count = 1);
		void DealDamage(uint16_t amount);
		void GainLP(uint16_t amount);
		void PayLP(uint16_t amount);
		void Mill(uint8_t count = 1, bool banish = false);
		void Discard(uint8_t handIndex, bool banish = false);
		void DiscardRandom(uint8_t count = 1, bool banish = false);
		void ForceDiscard(uint8_t count = 1, bool banish = false);
		void MoveCardFromHandToDeck(uint8_t handIndex, bool top);
		Card GetRandomCardInHand();
		void RevealTopCard();
	private:
		uint8_t playerIndex;
	};
}