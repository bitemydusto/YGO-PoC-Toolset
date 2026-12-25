#pragma once

#include <vector>
#include <string>
#include "Card.h"
#include "ZoneEffect.h"
#include "../../Shared/Types/Types.h"
#include "../Export.h"
 
namespace YGO
{
	class MOD_API Player;

	class MOD_API Zone
	{
		using Position = Shared::Types::Position;
		using Location = Shared::Types::Location;

	public:
		Zone(uint8_t side, uint8_t index);

		uint8_t getSide();
		uint8_t getIndex();
		bool isEmpty();
		Card card();
		bool faceUp();
		Position position();
		uint32_t currentATK();
		uint32_t currentDEF();
		uint8_t turnCounters();
		uint8_t deathCounters();

		uint16_t effectCount();
		uint16_t effectCount(uint16_t sourceID);
		ZoneEffect effect(uint8_t index);
		// Returns the first effect with the given source ID, or a default ZoneEffect if none is found
		ZoneEffect effectFrom(uint16_t sourceID);
		void AddEffect(ZoneEffect effect);
		void RemoveEffect(ZoneEffect effect);
		std::vector<Zone> equippedCards();
		void Target();
		// Equips the given zone to this zone
		void Equip(Zone equipZone);
		// Equips the given card to this zone
		void Equip(Card equipCard, bool toZoneSide = true);
		int MoveToSpellTrapZone(bool toOpponent = false);
		void Set();
		void Flip(bool allowFlipTrigger = true);
		void ToggleFaceUp(bool allowFlipTrigger = true);
		void TogglePosition();
		void Destroy();
		void ToGrave();
		void Banish();
		void ToHand();
		void Tribute();
		void ToDeck(bool top);
		void ToDestination(Location destination, bool destroy = false);
		void ChangeControl();
		void ShuffleIntoDeck();
		void AddOncePerTurnFlag();
		void Negate(bool untilEndOfTurn = false);
		void AddCustomCounter(const char* counterName);
		void RemoveCustomCounter(const char* counterName);
		uint8_t GetCustomCounter(const char* counterName);
		void ResetAttackedThisTurn();

		bool MonsterZone();
		bool CanBeTributed(const Player& tributeBy);
		bool CanBeUsedForTributeSummon(const Player& tributeBy);
		bool CanBeTargeted();
		bool UsedEffectThisTurn();
		bool IsNegated();
		bool AttackedThisTurn();
		bool WasSummonedThisTurn();
		bool WasSpecialSummoned();
		bool CanChangePosition();

		void MarkForTribute();
		void MarkForFusion();
		// Marks zone for sending to the given location.
		// The zone will be sent when Duel::SendMarkedZones is called.
		void Mark();
	private:
		uint8_t side;
		uint8_t index;
	};
}
