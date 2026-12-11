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
		using CardTag = Shared::Types::CardTag;
		using Position = Shared::Types::Position;

	public:
		Card(uint32_t* cardDWORD, uint8_t side, Location location, int zone = -1);

		uint32_t* dword();
		Location getLocation();
		uint8_t zoneIndex();
		uint16_t intId();
		uint16_t id();
		uint8_t owner();
		uint32_t instance();
		const char* name();
		const char* description();
		uint8_t level();
		Attribute attribute();
		CardSubType subType();
		CardType cardType();

		uint32_t defaultATK();
		uint32_t defaultDEF();

		std::vector<CardTag> tags();

		void Target();
		// Moves the card, that isn't on the field, to the specified location.
		void Move(Location destination);
		// Moves the card from anywhere to either the top or bottom of the deck.
		void MoveToDeck(bool top);
		void NormalSummon(bool set = false);
		void SpecialSummonFromHand(Position position, bool toOpponent = false);
		// Special summons the card using the specified position
		void SpecialSummon(uint8_t side, Position pos, bool set = false);
		// Special summons the card using position selection
		void SpecialSummon(uint8_t side, bool set = false);
		void ChangeID(uint16_t newID);
		// Reveals the card in the player's hand
		void Reveal();
		void InvokeEffect();

		bool CanBeRevived();
		bool IsMonster();
		bool IsFlip();
		bool IsSpirit();
		bool IsTuner();
		bool IsSynchro();
		bool CanBeSummonedByEffect();
		bool HasInherentSummon();
	private:
		uint32_t* cardDWORD;
		uint8_t side;
		uint8_t zone;
		Location location;

		bool isNull();
	};
}