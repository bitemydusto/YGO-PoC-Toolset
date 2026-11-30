#include "../../SDK/Game/Player.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Addresses/Functions/Action.h"
#include "../../Engine/Functions/Action.h"

namespace YGO
{
	Player::Player(uint8_t index)
	{
		playerIndex = index;
	}
	Player Player::opponent()
	{
		return Player(playerIndex ^ 1);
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
	Card Player::hand(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].hand[index].fullValue);
	}
	Card Player::deck(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].deck[index].fullValue);
	}
	Card Player::grave(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].grave[index].fullValue);
	}
	Card Player::extra(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].extra[index].fullValue);
	}
	Card Player::banish(uint8_t index)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[playerIndex].banish[index].fullValue);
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
		if (banish) RevealTopCard();
		deck(0).Move(Location::DECK, banish ? Location::BANISHED : Location::GRAVE);
	}
	void Player::Discard(uint8_t handIndex, bool banish)
	{
		hand(handIndex).Move(Location::HAND, banish ? Location::BANISHED : Location::GRAVE);
	}
	void Player::DiscardRandom(uint8_t count, bool banish)
	{
		GetRandomCardInHand().Move(Location::HAND, banish ? Location::BANISHED : Location::GRAVE);
	}
	void Player::ForceDiscard(uint8_t count, bool banish)
	{

	}
	void Player::MoveCardFromHandToDeck(uint8_t handIndex, bool top)
	{
		hand(handIndex).MoveToDeck(this->playerIndex, top);
	}
	Card Player::GetRandomCardInHand()
	{
		uint8_t handIndex = Engine::Functions::Action::GetRandomNumber(this->cardsInHand());

		uint32_t flag = (this->playerIndex != 0) ? 0x8000 : 0;
		Engine::Functions::Action::QueueCommand(flag | 0x21, 0, 0, 0);
		Engine::Functions::Action::QueueCommand(flag | 8, this->playerIndex, (uint32_t)(handIndex) << 8 | 0xb, 0);

		return this->hand(handIndex);
	}
	void  Player::RevealTopCard()
	{
		uint16_t cardID = this->deck(0).id();
		Engine::Functions::Action::QueueCommand((this->playerIndex ? 0x8000u : 0u) | 0x20, cardID, 0x0D, 0);
		Engine::Functions::Action::QueueCommand((this->playerIndex ? 0x8000u : 0u) | 0xf1, 0x1E, 0, 0);
	}
}