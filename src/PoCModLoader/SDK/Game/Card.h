#pragma once

#include <cstdint>
#include <vector>
#include "../../Shared/Types/Types.h"
#include "../Export.h"

namespace YGO
{
	class MOD_API Card
	{
		using Location = Shared::Types::Location;
		using Attribute = Shared::Types::Attribute;
		using CardType = Shared::Types::CardType;
		using CardSubType = Shared::Types::CardSubType;
		using CardSpellTrapType = Shared::Types::CardSpellTrapType;
		using CardTag = Shared::Types::CardTag;
		using Position = Shared::Types::Position;
		using SpellSpeed = Shared::Types::SpellSpeed;

	public:
		Card(uint32_t* cardDWORD, uint8_t side, Location location, int zone = -1);

		uint32_t* dword();
		Location getLocation();
		uint8_t getSide();
		uint8_t zoneIndex();
		uint16_t intId();
		uint16_t id();
		static uint16_t id(uint16_t cardIntID);
		static uint16_t id(const char* cardName);
		uint8_t owner();
		uint32_t instance();
		const char* name();
		static const char* name(uint16_t cardID);
		const char* description();
		static const char* description(uint16_t cardID);
		uint8_t level();
		static uint8_t level(uint16_t cardID);
		Attribute attribute();
		static Attribute attribute(uint16_t cardID);
		CardSubType subType();
		static CardSubType subType(uint16_t cardID);
		CardType cardType();
		static CardType cardType(uint16_t cardID);
		CardSpellTrapType spellTrapType();
		static CardSpellTrapType spellTrapType(uint16_t cardID);
		SpellSpeed spellSpeed();
		static SpellSpeed spellSpeed(uint16_t cardID);

		uint32_t defaultATK();
		static uint32_t defaultATK(uint16_t cardID);
		uint32_t defaultDEF();
		static uint32_t defaultDEF(uint16_t cardID);

		bool NameIncludes(const char* string);

		std::vector<CardTag> tags();

		// Highlights and saves the card in the last used effect's EffectContext
		void Target();
		// Moves the card, that isn't on the field, to the specified location.
		void Move(Location destination);
		// Moves the card, that isn't on the field, to the specified side and zone.
		void Move(uint8_t side, uint8_t zone);
		// Moves the card from anywhere to either the top or bottom of the deck.
		void MoveToDeck(bool top);
		void Discard(bool byOpponent = false);
		void NormalSummon(bool set = false);
		void SpecialSummonFromHand(Position position, bool toOpponent = false);
		// Special summons the card using the specified position
		void SpecialSummon(uint8_t side, Position pos, bool set = false, bool properSummon = false);
		// Special summons the card using position selection
		void SpecialSummon(uint8_t side, bool set = false, bool properSummon = false);
		void ChangeID(uint16_t newID);
		// Reveals the card in the player's hand
		void Reveal();
		// Invokes the effect of the card, optionally using the specified event zone as the source of the effect
		// Use (void*)Zone for the eventZone
		void InvokeEffect(void* eventZone = nullptr);
		// Flashes the card's portrait on the screen
		void FlashPortrait();
		// Flashes the portrait of the specified card on the screen
		static void FlashPortrait(uint16_t cardID);
		void BanishFaceDown(bool byOpponent = false);
		bool IsBanishedFaceDown();
		// Removes the card from the duel completely, it won't be in any location afterwards.
		// Cards on the field are banished first, so effects that trigger on that still apply.
		void RemoveFromDuel();

		bool CanBeRevived();
		bool IsMonster();
		bool IsFlip();
		bool IsSpirit();
		bool IsTuner();
		bool IsSynchro();
		bool CanBeSummonedByEffect();
		bool HasInherentSummon();
		bool WasProperlySummoned();
	private:
		uint32_t* cardDWORD;
		uint8_t side;
		uint8_t zone;
		Location location;

		bool isNull();
	};
}