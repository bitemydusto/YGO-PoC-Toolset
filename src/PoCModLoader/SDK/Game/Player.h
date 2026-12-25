#pragma once

#include <cstdint>
#include <functional>
#include "Card.h"
#include "Zone.h"
#include "../../Shared/Types/Types.h"
#include "../Export.h"

namespace YGO
{
	class MOD_API Player
	{
		using Location = Shared::Types::Location;
		using Coin = Shared::Types::Coin;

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
		// Extra zone representing the player itself
		// Works like any other zone, used for tracking effects applied to the player, and other flags
		Zone playerZone();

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
		void Discard(uint8_t handIndex, bool byOpponent = false);
		void DiscardRandom(uint8_t count = 1, bool byOpponent = false);
		// Make the player discard the given number of cards
		void ForceDiscard(uint8_t count = 1, bool byOpponent = false);
		void MoveCardFromHandToDeck(uint8_t handIndex, bool top);
		// Plays random hand picker animation and returns a random card from the hand
		Card GetRandomCardInHand();
		void RevealTopCard();
		void RevealHand();
		void RevealDeck();
		void SkipNextDrawPhase();
		// Rolls a dice and returns the result (1-6)
		uint8_t RollDice(Card* source = nullptr);
		// Rolls a dice with a predetermined result (1-6)
		void RollRiggedDice(uint8_t roll, Card* source = nullptr);
		// Opens the card selection menu for the player. Add cards to the "list" vector inside the callback function to populate the selection menu.
		// The "selectionCount" parameter specifies how many cards the player can select.
		// The "location" parameter specifies where the cards are located, for the purpose of displaying the icons above the cards in the selection menu.
		void OpenSelectionMenu(uint8_t selectionCount, Location location, std::function<void(std::vector<Card>& list)> callback);
		void ShuffleDeck();
		void SummonToken(uint16_t cardID, uint8_t side, Shared::Types::Position position, bool set = false);
		void SetNormalSummonedThisTurn(bool summoned);
		// Makes the player select a card from their hand that satisfies the given filter function (optional)
		// Returns true only if there were valid cards to select
		bool SelectCardInHand(bool(*filter)(Card card) = [](Card card) { return true; });
		bool Toss(Coin call, int zoneId = -1);
		std::vector<Coin> TripleToss(int zoneIdx = -1);
		void DeclareCard(Shared::Types::DeclarationCategory category);
		uint16_t DeclaredCard();


		
		bool CanSummon();
		bool NormalSummonedThisTurn();
		bool HasFreeMonsterZone();
		uint8_t NumberOfFreeMonsterZones();
		bool HasFreeSpellTrapZone();
		uint8_t NumberOfFreeSpellTrapZones();
		// Return from 0 to 4 if there is a free monster zone, otherwise returns -1
		int GetFreeMonsterZoneIndex();
		// Return from 5 to 9 if there is a free spell/trap zone, otherwise returns -1
		int GetFreeSpellTrapZoneIndex();
		// Returns the number of face-up monsters on the field with the given cardID
		uint32_t IsCardFaceUpOnField(uint16_t cardID);
		// Iterates over all the cards on the player's field and returns the number of cards that match the filter function (no filter by default)
		uint8_t NumberOfCardsOnField(std::function<bool(Zone)> filter = [](Zone zone) { return true; });
		// Iterates over all the cards in the specified location, on the player's side, and returns the number of cards that match the filter function (no filter by default)
		uint8_t NumberOfCardsInLocation(Location location, std::function<bool(Card)> filter = [](Card card) { return true; });
		bool CanSetMonsters();
		Card SelectedCardInHand();
		Card GetCardFromLocation(Location location, uint16_t cardID);
		// Returns the last card that was used/summoned
		Card UsedHandCard();


	};
}