#include "../../SDK/Effect/EffectContext.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../../SDK/Game/Duel.h"
#include "../../Shared/Types/Types.h"
#include "../Operations/Actions.h"
#include "../../Engine/Structures/Card.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Functions/EffectInfo.h"

namespace YGO
{
	EffectContext::EffectContext(void* block)
	{
		_block = block;
	}
	
	Player EffectContext::sourcePlayer()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return Duel::getPlayer(effectBlock->GetSide());
	}
	Card EffectContext::sourceCard()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		Shared::Types::Location location = (Shared::Types::Location)effectBlock->GetLocation();
		if (location < Shared::Types::Location::HAND)
		{
			return sourcePlayer().zone(effectBlock->GetLocation()).card();
		}

		switch (location)
		{
			case Shared::Types::Location::HAND:
			{
				int idx = Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetInstance(), location);
				if (idx > -1) return sourcePlayer().hand(idx);
			}break;
			case Shared::Types::Location::DECK:
			{
				int idx = Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetInstance(), location);
				if (idx > -1) return sourcePlayer().deck(idx);
			}break;
			case Shared::Types::Location::GRAVE:
			{
				int idx = Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetInstance(), location);
				if (idx > -1) return sourcePlayer().grave(idx);
			}break;
			case Shared::Types::Location::EXTRA:
			{
				int idx = Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetInstance(), location);
				if (idx > -1) return sourcePlayer().extra(idx);
			}break;
			case Shared::Types::Location::BANISHED:
			{
				int idx = Runtime::Operations::Actions::GetCardIndexFromInstance(effectBlock->GetSide(), effectBlock->GetInstance(), location);
				if (idx > -1) return sourcePlayer().banish(idx);
			}break;
		}

		return Card(nullptr, 0, Shared::Types::Location(0), 0);
	}
	Zone EffectContext::sourceZone()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return sourcePlayer().zone(effectBlock->GetLocation());
	}
	bool EffectContext::leavesAfterResolving()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetLeavesAfter();
	}
	bool EffectContext::inOriginalLocation()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		auto location = (Shared::Types::Location)effectBlock->GetLocation();

		if (location <= Shared::Types::Location::FIELDZONE)
		{
			auto zone = this->sourceZone();
			return !zone.isEmpty() && zone.card().instance() == effectBlock->GetInstance();
		}
		return Runtime::Operations::Actions::GetCardIndexFromInstance(
			effectBlock->GetSide(), effectBlock->GetInstance(), location) > -1;
	}
	Shared::Types::ResponseWindow EffectContext::responseWindow()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return (Shared::Types::ResponseWindow)effectBlock->GetResponseWindow();
	}
	uint8_t EffectContext::activationType()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetActivationType();
	}
	uint8_t EffectContext::zoneTargetCount()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetTargetCount();
	}
	uint8_t EffectContext::cardTargetCount()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return effectBlock->GetTargetCount() / 2;
	}
	std::vector<Card> EffectContext::targets()
	{
		std::vector<Card> targetCards;
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);

		for (uint8_t i = 0; i < this->cardTargetCount(); i++)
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
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		for (uint8_t i = 0; i < this->zoneTargetCount(); i++)
		{
			uint16_t raw = effectBlock->GetInstanceTarget(i);
			uint8_t side = raw & 1;
			uint8_t zoneIdx = (raw & 0xff) >> 4;
			uint8_t instance = raw >> 8;
			if (zoneIdx > 10) continue;

			Zone zone = Duel::getPlayer(side).zone(zoneIdx);
			if (zone.isEmpty() || zone.card().instance() != instance) continue; // stale check
			targetZones.push_back(zone);
		}
		return targetZones;
	}
	Zone EffectContext::eventZone()
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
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
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		effectBlock->AddFullTarget(*card.dword());
	}
	void EffectContext::AddZoneTarget(Zone zone)
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);

		uint16_t inst = (zone.card().instance() & 0xff) << 8 | (uint8_t)zone.card().zoneIndex() << 4 | zone.getSide();
		effectBlock->AddInstanceTarget(inst);
	}
	void EffectContext::NegateActivation(bool destroy)
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);

		uint16_t locWord = effectBlock->properties;
		uint16_t opcode = (uint16_t)((locWord << 15) | 0xB1);

		Engine::Functions::Action::QueueCommand(opcode, effectBlock->GetLocation(), 1, 0);
		effectBlock->flags |= 4;

		if (destroy && sourceCard().getLocation() <= Shared::Types::Location::FIELDZONE)
		{
			this->sourceZone().Destroy();
		}
	}
	void EffectContext::Chain(Card chainCard)
	{
		if (!chainCard.dword()) return;

		uint32_t pack = ((uint32_t)(chainCard.zoneIndex() & 0x1F) | ((uint32_t)chainCard.getSide() << 0xf) | 0x0A20u) << 16 | chainCard.intId();
		Engine::Functions::Action::ChainEffect(pack, chainCard.instance(), (uint32_t*)this->_block, 1);
	}
	void EffectContext::Chain(Card chainCard, Player chainedBy)
	{
		if (!chainCard.dword()) return;
		uint32_t pack = ((uint32_t)(0xB & 0x1F) | ((uint32_t)chainedBy.playerIndex << 0xf) | 0x0A20u) << 16 | chainCard.intId();
		Engine::Functions::Action::ChainEffect(pack, chainCard.instance(), (uint32_t*)this->_block, 1);
	}
	bool EffectContext::zoneTargetStillValid(uint8_t index)
	{
		auto effectBlock = (Engine::Structures::EffectBlock*)(this->_block);
		return Engine::Functions::Effect::ZoneTargetValid(effectBlock, index, nullptr);	
	}
}