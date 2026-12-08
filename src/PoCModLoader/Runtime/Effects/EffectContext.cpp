#include "../../SDK/Effects/EffectContext.h"
#include "../../Shared/Structures/EffectBlock.h"
#include "../../SDK/Game/Duel.h"
#include "../../Shared/Types/Types.h"
#include "../Operations/Actions.h"
#include "../../Engine/Structures/Card.h"
#include "../../Engine/Structures/Duel.h"

namespace YGO
{
	EffectContext::EffectContext(void* block)
	{
		_block = block;
	}
	
	Player EffectContext::sourcePlayer()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		return Duel::getPlayer(effectBlock->GetSide());
	}
	Card EffectContext::sourceCard()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		Shared::Types::Location location = (Shared::Types::Location)effectBlock->GetLocation();
		if (location < Shared::Types::Location::HAND)
		{
			return sourcePlayer().zone(effectBlock->GetLocation()).card();
		}

		switch (location)
		{
		case Shared::Types::Location::HAND:
			return sourcePlayer().hand(Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetSide() << 8 | effectBlock->GetInstance(), location));
		case Shared::Types::Location::DECK:
			return sourcePlayer().deck(Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetSide() << 8 | effectBlock->GetInstance(), location));
		case Shared::Types::Location::GRAVE:
			return sourcePlayer().grave(Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetSide() << 8 | effectBlock->GetInstance(), location));
		case Shared::Types::Location::EXTRA:
			return sourcePlayer().extra(Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetSide() << 8 | effectBlock->GetInstance(), location));
		case Shared::Types::Location::BANISHED:
			return sourcePlayer().banish(Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetSide() << 8 | effectBlock->GetInstance(), location));
		default:
			return Card(nullptr, 0, Shared::Types::Location(0), 0);
		}
	}
	Zone EffectContext::sourceZone()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		return sourcePlayer().zone(effectBlock->GetLocation());
	}
	bool EffectContext::leavesAfterResolving()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetLeavesAfter();
	}
	Shared::Types::ResponseWindow EffectContext::responseWindow()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		return (Shared::Types::ResponseWindow)effectBlock->GetResponseWindow();
	}
	uint8_t EffectContext::targetCount()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetTargetCount();
	}
	std::vector<Card> EffectContext::targets()
	{
		std::vector<Card> targetCards;
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);

		for (uint8_t i = 0; i < effectBlock->GetTargetCount(); i++)
		{
			uint32_t dword = effectBlock->GetFullTarget(i);
			Shared::Types::Location location;
			int idx = Runtime::Operations::Actions::GetCardIndexFromContainer(Engine::Structures::Card(dword).GetOwner(), dword, location);
			if (idx > -1)
			{
				switch (location)
				{
					case Shared::Types::Location::HAND:
						targetCards.push_back(Duel::getPlayer(Engine::Structures::Card(dword).GetOwner()).hand(idx));
						break;
					case Shared::Types::Location::DECK:
						targetCards.push_back(Duel::getPlayer(Engine::Structures::Card(dword).GetOwner()).deck(idx));
						break;
					case Shared::Types::Location::GRAVE:
						targetCards.push_back(Duel::getPlayer(Engine::Structures::Card(dword).GetOwner()).grave(idx));
						break;
					case Shared::Types::Location::EXTRA:
						targetCards.push_back(Duel::getPlayer(Engine::Structures::Card(dword).GetOwner()).extra(idx));
						break;
					case Shared::Types::Location::BANISHED:
						targetCards.push_back(Duel::getPlayer(Engine::Structures::Card(dword).GetOwner()).banish(idx));
						break;
				}
			}
		}
		return targetCards;
	}
	std::vector<Zone> EffectContext::targetZones()
	{
		std::vector<Zone> targetZones;
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		for (uint8_t i = 0; i < effectBlock->GetTargetCount(); i++)
		{
			uint16_t inst = effectBlock->GetInstanceTarget(i);

			auto duel = Engine::Structures::Duel::getDuel();
			
			for (size_t i = 0; i < 11; i++)
			{
				if (inst == duel->players[inst >> 8].cardZones[i].card.GetInstance())
				{
					targetZones.push_back(Duel::getPlayer(inst >> 8).zone(i));
				}
			}
		}
		return targetZones;
	}
	Zone EffectContext::eventZone()
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		uint8_t side = effectBlock->GetEventSide();
		uint8_t loc = effectBlock->GetEventLocation();

		Shared::Types::Location location = (Shared::Types::Location)loc;

		if (location < Shared::Types::Location::HAND)
		{
			return Duel::getPlayer(side).zone(loc);
		}
		else
		{
			return Zone(side, 0);
		}
	}
	void EffectContext::AddTarget(Card card)
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		effectBlock->AddFullTarget(*card.dword());
	}
	void EffectContext::AddZoneTarget(Zone zone)
	{
		auto effectBlock = (Shared::Structures::EffectBlock*)(this->_block);
		effectBlock->AddInstanceTarget(zone.card().instance());
	}
}