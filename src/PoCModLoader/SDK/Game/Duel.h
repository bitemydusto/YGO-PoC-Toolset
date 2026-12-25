#pragma once

#include <functional>
#include "Player.h"
#include "Zone.h"
#include "Card.h"
#include "../Effect/EffectContext.h"
#include "BattleResult.h"
#include "../../Shared/Types/Types.h"
#include "../../Shared/Structures/DialogResult.h"
#include "../Export.h"

namespace YGO
{
	class MOD_API Duel
	{
		using DialogMode = Shared::Types::DialogMode;
		using Phase = Shared::Types::Phase;
		using Location = Shared::Types::Location;

	public:
		inline static void* currentEffectBlock = new uint8_t[32]();
		inline static std::function<void()> selectionListPopulationFunction = nullptr;
		inline static std::function<bool(Card)> handCardSelectionFilter = nullptr;

		Duel() = delete;

		static Player turnPlayer();
		static Phase currentPhase();
		static Player getPlayer(uint8_t index);
		static Player getLocalPlayer();
		static bool IsLocalAuthority();
		static bool IsOnline();

		// Displays a dialog box for the local player
		static void ShowDialog(const char* dlgText, DialogMode mode = DialogMode::OK, uint16_t cardID = 0);
		// Returns the result of the last dialog box
		static Shared::Structures::DialogResult DialogResult();
		static uint32_t IsCardFaceUpOnTheField(uint16_t cardID);
		// Returns true if the player has already used the effect of the specified card this turn
		static bool UsedCardEffectThisTurn(uint8_t player,uint16_t cardID);
		// Set the flag that the player has used the effect of the specified card this turn
		static void SetHardOncePerTurnFlag(uint8_t player, uint16_t cardID);
		// Clear the flag that the player has used the effect of the specified card this turn
		static void ClearHardOncePerTurnFlags();
		// Clears visual tribute marks
		static void ClearTributeMarks();
		// Clears visual fusion marks
		static void ClearFusionMarks();
		// Marks a zone on the field for custom use (no visual effect)
		static void AddMarkedZone(Zone zone);
		// Send the marked zones to the client and clear the list of marked zones
		static void SendMarkedZones(Location destination, bool destroy = false);
		// Returns the card(s) selected by the player using the selection menu
		static std::vector<Card> SelectedCards();
		// Returns the id of the declared card
		static uint16_t DeclaredCard();
		// Returns true if the player has clicked something on the field
		static bool FieldSelectionConfirmed();
		// Returns true if the player has clicked something in someone's hand
		static bool HandSelectionConfirmed();
		// Returns the last cursor prompt used by the local player
		static Shared::Types::CursorPrompt CursorPrompt();
		// Returns the zone that the local player has selected on the field
		static Zone SelectedZone();
		// Returns the zone of the last monster summoned
		static Zone LastMonsterSummoned();
		// Returns the card that the player was hovering over
		static Card SelectedHandCard();
		// Iterates over all the cards on the field and returns the number of cards that match the filter function (no filter by default)
		static uint8_t NumberOfCardsOnField(std::function<bool(Zone zone)> filter = [](Zone zone) { return true; });
		// Iterates over all the cards in the specified location, on both side, and returns the number of cards that match the filter function (no filter by default)
		static uint8_t NumberOfCardsInLocation(Location location, std::function<bool(Card card)> filter = [](Card card) { return true; });
		// Returns the result of the last battle
		static BattleResult BattleResult();
		static uint8_t ChainStackCount();
		// Indexed from 1 to ChainStackCount()
		static EffectContext ChainStack(uint8_t chainLink);
		// Indexed from 0 to EffectQueueCount() - 1
		static uint8_t EffectQueueCount();
		static EffectContext EffectQueue(uint8_t index);
	};
}