#include "../../SDK/Game/Player.h"
#include "../../SDK/Game/Duel.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Addresses/Data/Input.h"
#include "../../Engine/Addresses/Functions/Action.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"
#include "../Operations/Actions.h"
#include "../../Shared/Cards.h"

namespace YGO
{
	Player::Player(uint8_t index)
	{
		playerIndex = index;
	}
	Player Player::opponent()
	{
		return Duel::getPlayer(this->playerIndex ^ 1);
	}
	bool Player::isAI()
	{
		return ((*(uint8_t*)Engine::Addresses::Data::GameState::SIDE_INFO >> 1) >> (this->playerIndex) & 1) != 0;
	}
	bool Player::isLocal()
	{
		return (*(uint8_t*)Engine::Addresses::Data::GameState::SIDE_INFO & 1) == this->playerIndex;
	}
	bool Player::isTurnPlayer()
	{
		return Duel::turnPlayer().playerIndex == this->playerIndex;
	}
	uint16_t Player::LP()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].lifePoints;
	}
	uint8_t Player::cardsInHand()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].cardsInHand;
	}
	uint8_t Player::cardsInDeck()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].cardsInDeck;
	}
	uint8_t Player::cardsInGrave()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].cardsInGrave;
	}
	uint8_t Player::cardsInExtra()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].cardsInExtra;
	}
	uint8_t Player::cardsInBanish()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[playerIndex].cardsInBanish;
	}
	Zone Player::zone(uint8_t index)
	{
		if (index > 10) index = 10; // Needs better handling for this
		return Zone(this->playerIndex, index);
	}
	Zone Player::monsterZone(uint8_t index)
	{
		if (index > 4) index = 4; // Needs better handling for this
		return Zone(this->playerIndex, index);
	}
	Zone Player::spellTrapZone(uint8_t index)
	{
		if (index > 4) index = 4; // Needs better handling for this
		return Zone(this->playerIndex, index + 5);
	}
	Zone Player::fieldSpellZone()
	{
		return Zone(this->playerIndex, 10);
	}
	Zone Player::playerZone()
	{
		return Zone(this->playerIndex, 11);
	}
	Card Player::hand(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].hand[index].fullValue, this->playerIndex, Location::HAND);
	}
	Card Player::deck(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].deck[index].fullValue, this->playerIndex, Location::DECK);
	}
	Card Player::grave(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].grave[index].fullValue, this->playerIndex, Location::GRAVE);
	}
	Card Player::extra(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].extra[index].fullValue, this->playerIndex, Location::EXTRA);
	}
	Card Player::banish(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].banish[index].fullValue, this->playerIndex, Location::BANISHED);
	}

	void Player::Draw(uint8_t count)
	{
		Engine::Functions::Action::Draw(this->playerIndex, count);
	}
	void Player::DealDamage(uint16_t amount)
	{
		Engine::Functions::Action::DealEffectDamage(this->playerIndex, amount);
	}
	void Player::GainLP(uint16_t amount)
	{
		Engine::Functions::Action::GainLP(this->playerIndex, amount);
	}
	void Player::PayLP(uint16_t amount)
	{
		Engine::Functions::Action::PayLP(this->playerIndex, amount);
	}
	void Player::Mill(uint8_t count, bool banish)
	{
		if (count > this->cardsInDeck()) count = this->cardsInDeck();
		for (uint8_t i = 0; i < count; i++)
		{
			deck(i).Move(banish ? Location::BANISHED : Location::GRAVE);
		}
	}
	void Player::Discard(uint8_t handIndex, bool byOpponent)
	{
		if (handIndex >= this->cardsInHand()) return;
		Engine::Functions::Action::DiscardFromHand(this->playerIndex, handIndex, byOpponent ? 1 : 0);
	}
	void Player::DiscardRandom(uint8_t count, bool byOpponent)
	{
		if (count > this->cardsInHand()) count = this->cardsInHand();
		Engine::Functions::Action::DiscardRandomCard(this->playerIndex, byOpponent ? 1 : 0, count);
	}
	void Player::ForceDiscard(uint8_t count, bool byOpponent)
	{
		if (count > this->cardsInHand()) count = this->cardsInHand();
		Engine::Functions::Action::SelectCardsToDiscard(this->playerIndex, count, 0, byOpponent ? 1 : 0);
	}
	void Player::MoveCardFromHandToDeck(uint8_t handIndex, bool top)
	{
		hand(handIndex).MoveToDeck(top);
	}
	Card Player::GetRandomCardInHand()
	{
		uint8_t handIndex = Engine::Functions::Action::GetRandomNumber(this->cardsInHand());

		uint32_t flag = (this->playerIndex != 0) ? 0x8000 : 0;
		Engine::Functions::Action::QueueCommand(flag | 0x21, 0, 0, 0);
		Engine::Functions::Action::QueueCommand(flag | 8, this->playerIndex, (uint32_t)(handIndex) << 8 | 0xb, 0);

		return this->hand(handIndex);
	}
	void Player::RevealTopCard()
	{
		uint16_t cardID = this->deck(0).id();
		Engine::Functions::Action::QueueCommand((this->playerIndex ? 0x8000u : 0u) | 0x20, cardID, 0x0D, 0);
		Engine::Functions::Action::QueueCommand((this->playerIndex ? 0x8000u : 0u) | 0xf1, 0x1E, 0, 0);
	}
	void Player::RevealHand()
	{
		Engine::Functions::Action::SetPlayerStateFlag(this->playerIndex, 3, 1); // reveal hand
		Engine::Functions::Action::SetPlayerStateFlag(this->playerIndex, 4, 1); // shuffle hand
		Engine::Functions::Action::QueueCommand((this->playerIndex ? 0x8000u : 0u) | 0xf1, 0x1E, 0, 0); // hold
	}
	void Player::RevealDeck()
	{
		Engine::Functions::Action::InitiateInteraction(this->playerIndex ^ 1, 7, 0, 0);
	}
	void Player::SkipNextDrawPhase()
	{
		Engine::Functions::Action::SetPlayerStateFlag(this->playerIndex, 1, 1);
	}
	uint8_t Player::RollDice(Card* source)
	{
		uint8_t src = (uint8_t)Location::HAND;
		if (source)
		{
			auto loc = source->getLocation();
			if (loc == Location::MONSTERZONE || loc == Location::SPELLTRAPZONE || loc == Location::FIELDZONE)
			{
				int z = Runtime::Operations::Actions::GetZoneIndex(this->playerIndex, *source->dword());
				if (z >= 0) src = z;
			}
			else src = (uint8_t)loc;
		}

		int roll = Engine::Functions::Action::GetRandomNumber(6) + 1;
		Engine::Functions::Action::QueueCommand((this->playerIndex << 15) | 0xe2, roll, src, 0);

		return roll;
	}
	void Player::RollRiggedDice(uint8_t roll, Card* source)
	{
		uint8_t src = (uint8_t)Location::HAND;
		if (source)
		{
			auto loc = source->getLocation();
			if (loc == Location::MONSTERZONE || loc == Location::SPELLTRAPZONE || loc == Location::FIELDZONE)
			{
				int z = Runtime::Operations::Actions::GetZoneIndex(this->playerIndex, *source->dword());
				if (z >= 0) src = z;
			}
			else src = (uint8_t)loc;
		}

		Engine::Functions::Action::QueueCommand((this->playerIndex << 15) | 0xe2, roll, src, 0);
	}
	void Player::OpenSelectionMenu(uint8_t selectionCount, Location location, std::function<void(std::vector<Card>& list)> callback)
	{
		std::vector<Card> cardList;
		callback(cardList);
		if (cardList.empty()) return;
		if (selectionCount > cardList.size()) selectionCount = cardList.size();

		std::vector<uint32_t> dwordList;
		for (auto& card : cardList)
		{
			dwordList.push_back(*card.dword());
		}

		uint8_t flags;
		switch (location)
		{
			case Location::EXTRA:
				flags = 0x8;
				break;
			case Location::DECK:
				flags = 0x2;
				break;
			case Location::GRAVE:
				flags = 0x4;
				break;
			case Location::BANISHED:
				flags = 0x10;
				break;
			default:
				flags = 0;
				break;
		}
		// Uses the reusable population function registered for card id 0 (blue-eyes)
		Duel::selectionListPopulationFunction = [dwordList, flags]() { Runtime::Operations::Actions::ChangeSelectionList(dwordList, flags); };

		Engine::Functions::Action::InitiateSelectionList(this->playerIndex, selectionCount == 1 ? 6 : selectionCount + 6, 0, (uint8_t)location);
	}
	void Player::ShuffleDeck()
	{
		Engine::Functions::Action::QueueCommand((this->playerIndex << 15) | 0x60, 0, 0, 0);
	}
	void Player::SummonToken(uint16_t cardID, uint8_t side, Shared::Types::Position position, bool set)
	{
		int zone = Duel::getPlayer(side).GetFreeMonsterZoneIndex();
		if (zone == -1) return;

		uint16_t intID = Engine::Functions::CardProperty::GetCardIntId(cardID);
		uint32_t dword = ((uint32_t)this->playerIndex << 12) | (intID & 0xFFF);

		Engine::Functions::Action::SpecialSummonWithSpecifiedPosition(side, &dword, set ? 0 : 1, (uint8_t)position, 0, 0, 0);	
	}
	void Player::SetNormalSummonedThisTurn(bool summoned)
	{
		// flagIdx 0x11 -> |= 0x20000
		Engine::Functions::Action::SetPlayerStateFlag(this->playerIndex, 0x11, summoned);
	}
	bool Player::NormalSummonedThisTurn()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return (duel->players[this->playerIndex].playerZone.stateFlags & 0x20000) != 0;
	}
	bool Player::HasFreeMonsterZone()
	{
		return Engine::Functions::GameState::NumberOfEmptyValidSummonZones(this->playerIndex) != 0;
	}
	uint8_t Player::NumberOfFreeMonsterZones()
	{
		uint8_t count = 0;
		for (uint8_t i = 0; i < 5; i++)
		{
			if (this->zone(i).isEmpty()) count++;
		}
		return count;
	}
	bool Player::HasFreeSpellTrapZone()
	{
		for (uint8_t i = 5; i < 10; i++)
		{
			if (this->zone(i).isEmpty()) return true;
		}
		return false;
	}
	uint8_t Player::NumberOfFreeSpellTrapZones()
	{
		uint8_t count = 0;
		for (uint8_t i = 5; i < 10; i++)
		{
			if (this->zone(i).isEmpty()) count++;
		}
		return count;
	}
	int Player::GetFreeMonsterZoneIndex()
	{
		for (uint8_t i = 0; i < 5; i++)
		{
			if (this->zone(i).isEmpty()) return i;
		}
		return -1;
	}
	int Player::GetFreeSpellTrapZoneIndex()
	{
		for (uint8_t i = 5; i < 10; i++)
		{
			if (this->zone(i).isEmpty()) return i;
		}
		return -1;
	}
	bool Player::SelectCardInHand(bool(*filter)(Card card))
	{
		bool validFilter = false;
		for (uint8_t i = 0; i < this->cardsInHand(); i++)
		{
			if (filter(this->hand(i)))
			{
				validFilter = true;
				break;
			}
		}
		if (!validFilter)
		{
			if (this->isLocal() && !this->isAI()) Duel::ShowDialog("No valid cards in hand to select.", Shared::Types::DialogMode::OK);
			return false;
		}

		Duel::handCardSelectionFilter = filter;

		// arg0: reuseable filter function registered for card id 0 (blue-eyes)
		Engine::Functions::Action::InitiateInteraction(this->playerIndex, 6, Engine::Functions::CardProperty::GetCardIntId(0), 0);
		return true;
	}


	bool Player::CanSummon()
	{
		return Engine::Functions::GameState::CanPlayerSummon(this->playerIndex) != 0;
	}
	uint32_t Player::IsCardFaceUpOnField(uint16_t cardID)
	{
		return Engine::Functions::GameState::IsCardFaceUpOnSideOfField(this->playerIndex, cardID);
	}
	bool Player::CanSetMonsters()
	{
		if (Duel::IsCardFaceUpOnTheField(Shared::Cards::LIGHT_OF_INTERVENTION)) return false;

		return true;
	}
	Card Player::SelectedCardInHand()
	{
		return this->hand(Engine::Addresses::Data::Input::CONFIRMED_HAND_IDX);
	}
	Card Player::GetCardFromLocation(Location location, uint16_t cardID)
	{
		switch (location)
		{
		case Location::HAND:
			for (uint8_t i = 0; i < this->cardsInHand(); i++)
			{
				if (this->hand(i).id() == cardID) return this->hand(i);
			}
			break;
		case Location::DECK:
			for (uint8_t i = 0; i < this->cardsInDeck(); i++)
			{
				if (this->deck(i).id() == cardID) return this->deck(i);
			}
			break;
		case Location::GRAVE:
			for (uint8_t i = 0; i < this->cardsInGrave(); i++)
			{
				if (this->grave(i).id() == cardID) return this->grave(i);
			}
			break;
		case Location::EXTRA:
			for (uint8_t i = 0; i < this->cardsInExtra(); i++)
			{
				if (this->extra(i).id() == cardID) return this->extra(i);
			}
			break;
		case Location::BANISHED:
			for (uint8_t i = 0; i < this->cardsInBanish(); i++)
			{
				if (this->banish(i).id() == cardID) return this->banish(i);
			}
			break;
		default:
			break;
		}
		return Card(nullptr, 0, Location::MONSTERZONE, 0);
	}
	uint8_t Player::NumberOfCardsOnField(std::function<bool(Zone)> filter)
	{
		uint8_t n = 0;
		for (uint8_t i = 0; i < 11; i++)
		{
			if (!this->zone(i).isEmpty() && filter(this->zone(i))) n++;
		}
		return n;
	}
	uint8_t Player::NumberOfCardsInLocation(Location location, std::function<bool(Card)> filter)
	{
		uint8_t n = 0;
		switch (location)
		{
		case Location::HAND:
			for (uint8_t i = 0; i < this->cardsInHand(); i++)
			{
				if (filter(this->hand(i))) n++;
			}
			break;
		case Location::DECK:
			for (uint8_t i = 0; i < this->cardsInDeck(); i++)
			{
				if (filter(this->deck(i))) n++;
			}
			break;
		case Location::GRAVE:
			for (uint8_t i = 0; i < this->cardsInGrave(); i++)
			{
				if (filter(this->grave(i))) n++;
			}
			break;
		case Location::EXTRA:
			for (uint8_t i = 0; i < this->cardsInExtra(); i++)
			{
				if (filter(this->extra(i))) n++;
			}
			break;
		case Location::BANISHED:
			for (uint8_t i = 0; i < this->cardsInBanish(); i++)
			{
				if (filter(this->banish(i))) n++;
			}
			break;
		default:
			break;
		}
		return n;
	}
	Card Player::UsedHandCard()
	{
		uint8_t idx = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_CARD;
		if (idx >= this->cardsInHand()) return this->hand(this->cardsInHand() - 1);

		return this->hand(idx);
	}
	bool Player::Toss(Player::Coin call, int zoneIdx)
	{
		uint8_t toss = Engine::Functions::Action::GetRandomNumber(2);

		Engine::Functions::Action::QueueCommand((this->playerIndex << 15) | 0xE0, (uint8_t)call, toss, zoneIdx > -1 ? zoneIdx : 0xb);

		return (uint8_t)call == toss;
	}
	std::vector<Player::Coin> Player::TripleToss(int zoneIdx)
	{
		std::vector<Player::Coin> tossResults = {};
		uint8_t tosses = 0;
		for (int i = 0; i < 3; i++)
		{
			uint8_t toss = Engine::Functions::Action::GetRandomNumber(2);
			tossResults.push_back((Player::Coin)toss);
			tosses |= (toss << i);
		}

		Engine::Functions::Action::QueueCommand((this->playerIndex << 15) | 0xE1, 0, tosses, zoneIdx > -1 ? zoneIdx : 0xb);

		return tossResults;
	}
	void Player::DeclareCard(Shared::Types::DeclarationCategory category)
	{
		uint8_t type = 0;
		switch (category)
		{
		case Shared::Types::DeclarationCategory::Normal:
			type = 0x2a;
			break;
		case Shared::Types::DeclarationCategory::Effect:
			type = 0x2b;
			break;
		case Shared::Types::DeclarationCategory::ExtraRitual:
			type = 0x2c;
			break;
		case Shared::Types::DeclarationCategory::Spell:
			type = 0x2d;
			break;
		case Shared::Types::DeclarationCategory::Trap:
			type = 0x2e;
			break;
		default:
			type = 0x2a;
			break;
		}

		Engine::Functions::Action::InitiateSelectionList(this->playerIndex,type, 0x48a, 0);
	}
	uint16_t Player::DeclaredCard()
	{
		uint16_t cardIntID = *(uint16_t*)Engine::Addresses::Data::Input::DLG_RESULT & 0xfff;

		return Engine::Functions::CardProperty::GetCardId(cardIntID);
	}
}