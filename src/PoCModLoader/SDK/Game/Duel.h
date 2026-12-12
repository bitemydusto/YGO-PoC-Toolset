#pragma once

#include <functional>
#include "Player.h"
#include "Zone.h"
#include "Card.h"
#include "BattleResult.h"
#include "../../Shared/Types/Types.h"
#include "../../Shared/Structures/EffectBlock.h"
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

		static void ShowDialog(const char* dlgText, DialogMode mode = DialogMode::OK, uint16_t cardID = 0);
		static bool DialogConfirmed();
		static Shared::Structures::DialogResult DialogResult();
		static uint32_t IsCardFaceUpOnTheField(uint16_t cardID);
		static bool UsedCardEffectThisTurn(uint8_t player,uint16_t cardID);
		static void ClearHardOncePerTurnFlags();
		static void ClearTributeMarks();
		static void ClearFusionMarks();
		static void AddMarkedZone(Zone zone);
		static void SendMarkedZones(Location destination, bool destroy = false);
		static std::vector<Card> SelectedCards();
		static bool FieldSelectionConfirmed();
		static bool HandSelectionConfirmed();
		static Shared::Types::CursorPrompt CursorPrompt();
		static Zone SelectedZone();
		static Zone LastMonsterSummoned();
		// Returns the card that the player was hovering over
		static Card SelectedHandCard();
		static uint8_t NumberOfCardsOnField(bool(*filter)(Zone zone) = [](Zone zone) { return true; });
		static uint8_t NumberOfCardsInLocation(Location location, bool(*filter)(Card card) = [](Card card) { return true; });
		static BattleResult BattleResult();

	private:
		inline static std::vector<uint16_t> cardEffectsUsedThisTurn[2];
		inline static std::vector<Zone> markedZones;
	};
}