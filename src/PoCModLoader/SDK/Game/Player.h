#pragma once

#include <cstdint>
#include "Card.h"
#include "Zone.h"
#include "../../Shared/Types/Types.h"

#ifdef MODLOADER_EXPORTS
#define MOD_API __declspec(dllexport)
#else
#define MOD_API __declspec(dllimport)
#endif

namespace YGO
{
	class MOD_API Player
	{
		using Location = Shared::Types::Location;

	public:
		uint8_t playerIndex;

		Player(uint8_t index);

		Player opponent();
		bool isAI();
		// Returns true if the player belongs to this client
		bool isLocal();
		// Returns true if it's this player's turn
		bool isTurnPlayer();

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
		// Make the player discard the given number of cards
		void ForceDiscard(uint8_t count = 1, bool byEffect = true);
		void MoveCardFromHandToDeck(uint8_t handIndex, bool top);
		// Plays random hand picker animation and returns a random card from the hand
		Card GetRandomCardInHand();
		void RevealTopCard();
		// Rolls a dice and returns the result (1-6)
		uint8_t RollDice();
		// Rolls a dice with a predetermined result (1-6)
		void RollRiggedDice(uint8_t roll);
		// Opens the card selection menu for the player. Add cards to the "list" vector inside the callback function to populate the selection menu.
		// The "selectionCount" parameter specifies how many cards the player can select.
		// The "location" parameter specifies where the cards are located, for the purpose of displaying the icons above the cards in the selection menu.
		void OpenSelectionMenu(uint8_t selectionCount, Location location, void(*)(std::vector<Card>& list));
		void ShuffleDeck();
		void ClearHardOncePerTurnFlags();
		
		bool CanSummon();
		bool UsedCardEffectThisTurn(uint16_t cardID);
		// Returns the number of face-up monsters on the field with the given cardID
		uint32_t IsCardFaceUpOnField(uint16_t cardID);	

	private:
		std::vector<uint16_t> cardEffectsUsedThisTurn;
	};
}