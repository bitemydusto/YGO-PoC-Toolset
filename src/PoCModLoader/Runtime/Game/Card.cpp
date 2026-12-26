#include "../../SDK/Game/Card.h"
#include "../../SDK/Game/Duel.h"
#include "../../SDK/Game/Zone.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Functions/EffectInfo.h"
#include  "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"
#include "../../Engine/Functions/Predicate.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Shared/Types/Types.h"
#include "../Operations/Actions.h"
#include "../../Runtime/Registry/Registry.h"

namespace YGO
{
	Card::Card(uint32_t* cardDWORD, uint8_t side, Location location, int zone)
	{
		this->cardDWORD = cardDWORD;
		this->side = side;
		this->location = location;
		zone < 0 ? this->zone = (uint8_t)location : this->zone = (uint8_t)zone;
	}

	bool Card::isNull()
	{
		return this->cardDWORD == nullptr;
	}
	uint32_t* Card::dword()
	{
		return this->cardDWORD;
	}
	uint8_t Card::getSide()
	{
		return this->side;
	}
	uint8_t Card::zoneIndex()
	{
		return this->zone;
	}
	Card::Location Card::getLocation()
	{
		return this->location;
	}
	uint16_t Card::intId()
	{
		if (this->isNull()) return 0;
		return *(uint16_t*)(this->cardDWORD) & 0xFFF;
	}
	uint16_t Card::id()
	{
		return Engine::Functions::CardProperty::GetCardId(this->intId());
	}
	uint16_t Card::id(uint16_t cardIntID)
	{
		return Engine::Functions::CardProperty::GetCardId(cardIntID);
	}
	uint16_t Card::id(const char* cardName)
	{
		return Runtime::Operations::Actions::GetCardIdByName(cardName);
	}
	uint8_t Card::owner()
	{
		if (this->isNull()) return 0;
		return (*(this->cardDWORD) >> 12) & 1;
	}
	uint32_t Card::instance()
	{
		if (this->isNull()) return 0;
		return (uint32_t)((*(this->cardDWORD) >> 24) & 0x7F) * 2 + ((*(this->cardDWORD) >> 12) & 1);
	}
	const char* Card::name()
	{
		return Engine::Functions::CardProperty::GetCardName(this->intId());
	}
	const char* Card::name(uint16_t cardID)
	{
		return Engine::Functions::CardProperty::GetCardName(Engine::Functions::CardProperty::GetCardIntId(cardID));
	}
	const char* Card::description()
	{
		return Engine::Functions::CardProperty::GetCardDescription(this->intId());
	}
	const char* Card::description(uint16_t cardID)
	{
		return Engine::Functions::CardProperty::GetCardDescription(Engine::Functions::CardProperty::GetCardIntId(cardID));
	}
	uint8_t Card::level()
	{
		return Engine::Functions::CardProperty::GetCardLevel(this->intId());
	}
	uint8_t Card::level(uint16_t cardID)
	{
		return Engine::Functions::CardProperty::GetCardLevel(Engine::Functions::CardProperty::GetCardIntId(cardID));
	}
	Card::Attribute Card::attribute()
	{
		return Card::Attribute(Engine::Functions::CardProperty::GetCardAttribute(this->intId()));
	}
	Card::Attribute Card::attribute(uint16_t cardID)
	{
		return Card::Attribute(Engine::Functions::CardProperty::GetCardAttribute(Engine::Functions::CardProperty::GetCardIntId(cardID)));
	}
	Card::CardSubType Card::subType()
	{
		return Card::CardSubType(Engine::Functions::CardProperty::GetCardSubType(this->intId()));
	}
	Card::CardSubType Card::subType(uint16_t cardID)
	{
		return Card::CardSubType(Engine::Functions::CardProperty::GetCardSubType(Engine::Functions::CardProperty::GetCardIntId(cardID)));
	}
	Card::CardType Card::cardType()
	{
		return Card::CardType(Engine::Functions::CardProperty::GetCardType(this->intId()));
	}
	Card::CardType Card::cardType(uint16_t cardID)
	{
		return Card::CardType(Engine::Functions::CardProperty::GetCardType(Engine::Functions::CardProperty::GetCardIntId(cardID)));
	}
	Card::CardSpellTrapType Card::spellTrapType()
	{
		return Card::CardSpellTrapType(Engine::Functions::CardProperty::GetCardStType(this->intId()));
	}
	Card::CardSpellTrapType Card::spellTrapType(uint16_t cardID)
	{
		return Card::CardSpellTrapType(Engine::Functions::CardProperty::GetCardStType(Engine::Functions::CardProperty::GetCardIntId(cardID)));
	}
	Card::SpellSpeed Card::spellSpeed()
	{
		return Card::SpellSpeed(Engine::Functions::Effect::GetSpellSpeed(this->intId()));
	}
	Card::SpellSpeed Card::spellSpeed(uint16_t cardID)
	{
		return Card::SpellSpeed(Engine::Functions::Effect::GetSpellSpeed(Engine::Functions::CardProperty::GetCardIntId(cardID)));
	}
	uint32_t Card::defaultATK()
	{
		return Engine::Functions::CardProperty::GetCardAtk(this->intId());
	}
	uint32_t Card::defaultATK(uint16_t cardID)
	{
		return Engine::Functions::CardProperty::GetCardAtk(Engine::Functions::CardProperty::GetCardIntId(cardID));
	}
	uint32_t Card::defaultDEF()
	{
		return Engine::Functions::CardProperty::GetCardDef(this->intId());
	}
	uint32_t Card::defaultDEF(uint16_t cardID)
	{
		return Engine::Functions::CardProperty::GetCardDef(Engine::Functions::CardProperty::GetCardIntId(cardID));
	}
	std::vector<Shared::Types::CardTag> Card::tags()
	{
		std::vector<Shared::Types::CardTag> tags;
		for (const auto& tag : *Runtime::Registry::GetCardTags(this->id()))
		{
			tags.push_back(tag);
		}
		return tags;
	}
	bool Card::NameIncludes(const char* string)
	{
		if (this->isNull()) return false;
		const char* cardName = this->name();
		if (cardName == nullptr) return false;
		std::string nameStr(cardName);
		std::string searchStr(string);
		return nameStr.find(searchStr) != std::string::npos;
	}
	void Card::Move(Location dest)
	{
		if (this->isNull() || this->location == Location::MONSTERZONE || this->location == Location::SPELLTRAPZONE || this->location == Location::FIELDZONE) return;
		if (this->location == dest) return;

		uint32_t srcPack = ((uint32_t)this->instance() << 8) | ((uint8_t)this->location << 1) | (this->owner());
		uint32_t destPack = ((uint8_t)dest << 1) | this->owner();

		Engine::Functions::Action::QueueCommand(0x8E, srcPack, destPack, 0);
		if (dest == Location::HAND)
		{
			if (this->location == Location::DECK)
			{
				uint32_t sideBit = this->owner() ? 0x8000u : 0u;
				uint8_t handIdx = Engine::Structures::Duel::getDuel()->players[this->owner()].cardsInHand;

				Engine::Functions::Action::QueueCommand(sideBit | 0x1F, this->id(), handIdx, 0);
			}
			Engine::Functions::Action::SetPlayerStateFlag(this->owner(), 4, 1);
		}
	}
	void Card::Move(uint8_t side, uint8_t zone)
	{
		if (this->isNull() || zone > 10 || this->location == Location::MONSTERZONE || this->location == Location::SPELLTRAPZONE || this->location == Location::FIELDZONE)
			return;

		uint8_t loc = this->location < Location::HAND ? this->zoneIndex() : (uint8_t)this->location;
		uint32_t src = ((uint32_t)this->instance() << 8) | (loc << 1) | (this->getSide() & 1);
		uint32_t dest = ((uint32_t)zone << 1) | (side & 1);

		Engine::Functions::Action::QueueCommand(0x90, src, dest, 1);
	}
	void Card::MoveToDeck(bool top)
	{
		if (this->isNull() || this->location == Location::DECK) return;

		uint8_t x = (uint8_t)(*(this->cardDWORD) >> 0xc);
		uint8_t src = this->location < Location::HAND ? this->zoneIndex() : (uint8_t)this->location;

		Engine::Functions::Action::QueueCommand(
			0x8e,
			((((uint16_t)(char)(*(this->cardDWORD) >> 0x18) * 2 + (x & 1)) << 8) | this->side) & 0xff01 | (src << 1),
			((((uint16_t)(top == 0)) << 8) | (uint8_t)x) & 0xff01 | 0x1a,
			0
		);
	}
	void Card::Discard(bool byOpponent)
	{
		if (this->isNull() || this->location != Location::HAND) return;

		int handIdx = Runtime::Operations::Actions::GetCardIndexFromLocation(this->side, *this->cardDWORD, Location::HAND);
		if (handIdx < 0) return;
		Duel::getPlayer(this->side).Discard(handIdx, byOpponent);
	}
	void Card::ChangeID(uint16_t newID)
	{
		if (this->isNull()) return;

		uint32_t newDWORD = *this->cardDWORD & 0xfffff000 | (Engine::Functions::CardProperty::GetCardIntId(newID) & 0xfff);
		*this->cardDWORD = newDWORD;
	}
	void Card::NormalSummon(bool set)
	{
		if (this->isNull() || this->location != Location::HAND) return;

		uint8_t zone = Engine::Functions::GameState::GetSummonZone(this->side);
		int handIdx = Runtime::Operations::Actions::GetCardIndexFromLocation(this->side, *this->cardDWORD, Location::HAND);
		if (handIdx < 0) return;

		Runtime::Operations::Actions::SummonFromHand(this->cardDWORD, this->owner(), this->side, zone, handIdx, set ? false : true, set, false);

		auto duel = Engine::Structures::Duel::getDuel();
		Engine::Functions::Action::SetPlayerStateFlag(this->side, 0x11, 1);
	}
	void Card::SpecialSummonFromHand(Position position, bool toOpponent)
	{
		if (this->isNull() || this->location != Location::HAND) return;

		uint8_t zone = Engine::Functions::GameState::GetSummonZone(this->side ^ (toOpponent ? 1 : 0));
		int handIdx = Runtime::Operations::Actions::GetCardIndexFromLocation(this->side, *this->cardDWORD, Location::HAND);
		if (handIdx < 0) return;

		Runtime::Operations::Actions::SummonFromHand(this->cardDWORD, this->owner(), this->side ^ (toOpponent ? 1 : 0), zone, handIdx, position == Position::Attack, false, true);
	}
	void Card::SpecialSummon(uint8_t side, Position pos, bool set, bool properSummon)
	{
		if (this->isNull() || this->location == Location::MONSTERZONE) return;
		if (!Duel::getPlayer(this->owner()).CanSetMonsters()) set = false;

		Engine::Functions::Action::SpecialSummonWithSpecifiedPosition(
			side, this->cardDWORD, set ? 0 : 1, pos == Position::Attack ? 0 : 1, properSummon ? 1 : 0, (uint8_t)this->location, this->owner());
	}
	void Card::SpecialSummon(uint8_t side, bool set, bool properSummon)
	{
		if (this->isNull() || this->location == Location::MONSTERZONE) return;
		if (!Duel::getPlayer(this->owner()).CanSetMonsters()) set = false;

		Engine::Functions::Action::SpecialSummonWithPositionSelection(
			(uint32_t)side, this->cardDWORD, set ? 0 : 1, properSummon ? 1 : 0, (uint32_t)this->location, (uint32_t)this->owner());
	}
	void Card::Reveal()
	{
		if (this->isNull() || this->location != Location::HAND) return;

		uint32_t sideBit = this->side ? 0x8000u : 0u;
		uint8_t handIdx = Runtime::Operations::Actions::GetCardIndexFromLocation(this->side, *this->cardDWORD, Location::HAND);

		Engine::Functions::Action::QueueCommand(sideBit | 0x1F, this->id(), handIdx, 0);
		Engine::Functions::Action::QueueCommand(sideBit | 0xF1, 0x1E, 0, 0);   // hold for ~30 frames
	}
	void Card::InvokeEffect(void* eventZone)
	{
		if (this->isNull()) return;

		uint32_t loc = this->location < Location::HAND ? (uint32_t)this->zone : (uint32_t)this->location;
		uint32_t pack = ((uint32_t)(loc & 0x1F) | ((uint32_t)this->side << 0xf) | 0x0A20u) << 16 | this->intId();

		uint32_t packZone = 0;
		if (eventZone != nullptr)
		{
			auto z = reinterpret_cast<Zone*>(eventZone);
			packZone = ((uint32_t)(z->getIndex()) << 9) | ((uint32_t)(z->getSide()) << 8);
		}

		Engine::Functions::Action::QueueEffect(pack, this->instance(), packZone);
	}
	void Card::FlashPortrait()
	{
		if (this->isNull()) return;
		Engine::Functions::Action::FlashCardPortrait(this->side, this->intId(), this->zone);
	}
	void Card::FlashPortrait(uint16_t cardID)
	{
		uint16_t cardIntID = Engine::Functions::CardProperty::GetCardIntId(cardID);
		Engine::Functions::Action::FlashCardPortrait(0, cardIntID, 0);
	}
	void Card::Target()
	{
		if (this->isNull()) return;

		uint32_t sideBit = this->owner() ? 0x8000u : 0;
		Engine::Functions::Action::QueueCommand(sideBit | 0xDF, this->id(), this->instance(), 0);
		Engine::Functions::Action::QueueCommand(sideBit | 0x08, owner(), (uint8_t)this->location, 0);

		Engine::Functions::Action::StoreTarget(Duel::currentEffectBlock, (uint16_t)*dword());
		Engine::Functions::Action::StoreTarget(Duel::currentEffectBlock, (uint16_t)(*dword() >> 16));
	}


	bool Card::CanBeRevived()
	{
		if (this->location != Location::GRAVE && this->location != Location::BANISHED) return false;
		return Engine::Functions::GameState::CanBeRevived(this->cardDWORD) != 0;
	}
	bool Card::IsMonster()
	{
		return this->cardType() != CardType::Spell && this->cardType() != CardType::Trap;
	}
	bool Card::IsFlip()
	{
		return Engine::Functions::Predicate::IsFlipMonster(this->intId());
	}
	bool Card::IsSpirit()
	{
		return Runtime::Registry::GetSpiritMonsters()[this->intId()];
	}
	bool Card::IsTuner()
	{
		return Runtime::Registry::GetTunerMonsters()[this->intId()];
	}
	bool Card::IsSynchro()
	{
		return Runtime::Registry::GetSynchroMonsters()[this->intId()];
	}
	bool Card::CanBeSummonedByEffect()
	{
		return Engine::Functions::Predicate::CanBeSummonedByEffect(this->side, this->intId());
	}
	bool Card::HasInherentSummon()
	{
		return Engine::Functions::Predicate::HasInherentSummon(this->intId());
	}
	bool Card::WasProperlySummoned()
	{
		if (this->isNull()) return false;

		auto card = Engine::Structures::Card();
		card.fullValue = *this->cardDWORD;
		return card.WasProperlySummoned();
	}
	void Card::BanishFaceDown(bool byOpponent)
	{
		// Hand, Deck, Extra Deck and GY only
		if (this->isNull() || this->location < Location::HAND || this->location == Location::BANISHED) return;

		uint32_t src = (this->instance() << 8) | ((uint32_t)this->location << 1) | (this->side & 1);
		uint32_t dest = 0x100 | ((uint32_t)Location::BANISHED << 1) | this->owner();
		Engine::Functions::Action::QueueCommand(0x8E, src, dest, 0x80 | (byOpponent ? 1 : 0));
	}
	bool Card::IsBanishedFaceDown()
	{
		if (this->isNull() || this->location != Location::BANISHED) return false;

		auto duel = Engine::Structures::Duel::getDuel();
		int index = Runtime::Operations::Actions::GetCardIndexFromLocation(this->side, *this->cardDWORD, Location::BANISHED);

		return index >= 0 && (duel->players[this->side].banishTags[index] & 0xff) == 0x80;
	}
	void Card::RemoveFromDuel()
	{
		if (this->isNull()) return;

		uint8_t side = this->side;
		uint8_t source = (uint8_t)this->location;
		uint32_t instance = this->instance();
		uint32_t owner = this->owner();

		if (this->location < Location::HAND)
		{
			// Banish it first, so the game handles equip cards and other leftovers
			Duel::getPlayer(side).zone(this->zoneIndex()).Banish();
			side = (uint8_t)owner;
			source = (uint8_t)Location::BANISHED;
		}

		uint32_t src = (instance << 8) | ((uint32_t)source << 1) | (side & 1);
		uint32_t dest = ((uint32_t)Location::BANISHED << 1) | owner;
		// 0x100 = don't add it to the new location (see AddMovedCard)
		Engine::Functions::Action::QueueCommand(0x8E, src, dest, 0x100);
	}
}