#include "../../SDK/Game/Duel.h"
#include "../../SDK/Game/Zone.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Functions/GameState.h"
#include "../Operations/Actions.h"
#include "../../Shared/Structures/FieldMaskGenerator.h"
#include "../../Shared/Types/Types.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Functions/Predicate.h"
#include "../../Shared/Logger/Logger.h"
#include <fstream>


namespace YGO
{
	using EffectBlock = Shared::Structures::EffectBlock;

	Zone::Zone(uint8_t side, uint8_t index)
	{
		this->side = side;
		this->index = index;
	}

	uint8_t  Zone::getSide()
	{
		return this->side;
	}
	uint8_t  Zone::getIndex()
	{
		return this->index;
	}
	bool Zone::isEmpty()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].card.fullValue == 0;
	}
	Card Zone::card()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return Card(&duel->players[this->side].cardZones[this->index].card.fullValue, this->side, Location(this->index < 5 ? 0 : (this->index < 10 ? 5 : 10)), this->index);
	}
	bool Zone::faceUp()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].IsFaceUp();
	}
	uint32_t Zone::currentATK()
	{
		return Engine::Functions::GameState::GetCurrentATK(this->side, this->index);
	}
	uint32_t Zone::currentDEF()
	{
		return Engine::Functions::GameState::GetCurrentDEF(this->side, this->index);
	}
	Zone::Position Zone::position()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].InAttackPosition() ? Zone::Position::Attack : Zone::Position::Defense;
	}
	uint8_t Zone::turnCounters()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].GetTurnCounter();
	}
	uint8_t Zone::deathCounters()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].GetDeathCounter();
	}
	uint16_t Zone::effectCount()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].effectCount;
	}
	std::vector<ZoneEffect> Zone::effects()
	{
		std::vector<ZoneEffect> effects;
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(duel->players[this->side].cardZones[this->index].zoneEffects[i].type & 0xf);
			switch (type)
			{
				case ZoneEffectType::Equip:
				{
					// Not implemented yet
				}break;
				case ZoneEffectType::Absorb:
				{
					// Not implemented yet
				}break;
				case ZoneEffectType::Permanent:
				{
					// Not implemented yet
				}break;
			}
		}

		return effects;
	}
	void Zone::AddEffect(ZoneEffect* effect)
	{
		if (auto e = dynamic_cast<PermanentEffect*>(effect))
		{
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, e->source->id(), (uint8_t)ZoneEffectType::Permanent);
			return;
		}
		if (auto e = dynamic_cast<TemporaryEffect*>(effect))
		{
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, e->source->id(), (e->duration << 4) | (uint8_t)ZoneEffectType::Temporary);
			return;
		}
		if (auto e = dynamic_cast<CounterEffect*>(effect))
		{
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, e->source->id(), (e->count << 8) | (uint8_t)ZoneEffectType::WithCounter);
			return;
		}
	}
	void Zone::Set()
	{
		if (!this->faceUp()) return;
		if (this->position() == Zone::Position::Attack)
		{
			Engine::Functions::Action::ToggleMonsterPosition(this->side, this->index, 1, 0, 0);
		}
		else
		{
			Engine::Functions::Action::ToggleFaceUp(this->side, this->index, 1, 0);
		}
	}
	void Zone::Flip(bool allowFlipTrigger)
	{
		if (this->faceUp()) return;
		Engine::Functions::Action::ToggleFaceUp(this->side, this->index, allowFlipTrigger ? 1 : 0, 0);
	}
	void Zone::ToggleFaceUp(bool allowFlipTrigger)
	{
		if (this->faceUp()) Set();
		else Flip(allowFlipTrigger);
	}
	void Zone::Destroy()
	{
		Shared::Structures::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), Location::GRAVE, 2);
	}
	void Zone::Banish()
	{
		Shared::Structures::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), Location::BANISHED, 0);
	}
	void Zone::Tribute()
	{
		Engine::Functions::Action::TributeZone(this->side, this->index);
	}
	void Zone::ToHand()
	{
		Shared::Structures::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;
		bool extra = this->card().subType() == Shared::Types::CardSubType::FUSION;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), extra ? Location::EXTRA : Location::HAND, 0);
	}
	void Zone::ToDeck(bool top)
	{
		this->card().MoveToDeck(top);
	}
	void Zone::ShuffleIntoDeck()
	{
		this->card().MoveToDeck(true);
		Duel::getPlayer(this->side).ShuffleDeck();
	}
	void Zone::AddOncePerTurnFlag()
	{
		Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, 0, 0xf);
	}

	bool Zone::MonsterZone()
	{
		return this->index < 5;
	}
	bool Zone::CanBeTributed(const Player& tributeBy)
	{
		return Engine::Functions::GameState::CanBeTributed(tributeBy.playerIndex, this->side, this->index) != 0;
	}
	bool Zone::CanBeTargeted()
	{
		return Engine::Functions::Predicate::CanBeTargeted(this->side, this->index);
	}
	bool Zone::UsedEffectThisTurn()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(duel->players[this->side].cardZones[this->index].zoneEffects[i].type & 0xf);
			if (type == ZoneEffectType::OncePerTurnFlag)
			{
				return true;
			}
		}

		return false;
	}
	void Zone::MarkForTribute()
	{
		Engine::Functions::Action::MarkZoneForTribute(this->side, this->index);
	}
	void Zone::MarkForFusion()
	{
		auto loc = this->index < 5 ? Location::MONSTERZONE : (this->index < 10 ? Location::SPELLTRAPZONE : Location::FIELDZONE);
		auto col = loc == Location::FIELDZONE ? 0 : this->index % 5;

		Engine::Functions::Action::MarkCardForFusion(this->side, loc, col);
	}
	void Zone::MarkForDestroy()
	{
		Duel::AddMarkedZone(*this);
	}
	void Zone::AddCustomCounter(const char* counterName)
	{
		int spriteIndex = Runtime::Operations::Actions::GetZoneSpriteIndex(std::string(counterName) + "_counter.bmp");

		if (spriteIndex > -1)
		{
			uint16_t effectPack = spriteIndex << 8 | 0xe;

			uint16_t id = Engine::Functions::CardProperty::GetCardId(((EffectBlock*)Duel::currentEffectBlock)->GetIntID());
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, id, effectPack);
			return;

		}

		Shared::Logger::Log("Failed to add counter, could not find \"" + std::string(counterName) + "_counter.bmp\" in data/j/duel/card/card.txt");
	}
	void Zone::RemoveCustomCounter(const char* counterName)
	{
		int spriteIndex = Runtime::Operations::Actions::GetZoneSpriteIndex(std::string(counterName) + "_counter.bmp");
		if (spriteIndex > -1)
		{
			auto duel = Engine::Structures::Duel::getDuel();
			for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
			{
				auto zoneEffect = duel->players[this->side].cardZones[this->index].zoneEffects[i];
				if ((zoneEffect.type & 0xf) == 0xe && zoneEffect.value == spriteIndex)
				{
					Engine::Functions::Action::RemoveEffectEntity(this->side, this->index, i);
					return;
				}
			}
			return;
		}
		Shared::Logger::Log("Failed to remove counter, could not find \"" + std::string(counterName) + "_counter.bmp\" in data/j/duel/card/card.txt");
	}
	uint8_t Zone::GetCustomCounter(const char* counterName)
	{
		int spriteIndex = Runtime::Operations::Actions::GetZoneSpriteIndex(std::string(counterName) + "_counter.bmp");

		if (spriteIndex > -1)
		{
			auto duel = Engine::Structures::Duel::getDuel();

			uint8_t n = 0;
			for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
			{
				auto zoneEffect = duel->players[this->side].cardZones[this->index].zoneEffects[i];
				if ((zoneEffect.type & 0xf) == 0xe && zoneEffect.value == spriteIndex)
				{
					n++;
				}
			}
			return n;
		}

		Shared::Logger::Log("Failed to get counter, could not find \"" + std::string(counterName) + "_counter.bmp\" in data/j/duel/card/card.txt");
		return 0;
	}
	void Zone::Target()
	{
		Engine::Functions::Action::TargetZone((uint32_t*)Duel::currentEffectBlock, this->side, this->index);
	}
}