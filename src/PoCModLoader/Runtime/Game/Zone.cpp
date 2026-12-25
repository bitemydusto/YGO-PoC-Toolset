#include "../../SDK/Game/Duel.h"
#include "../../SDK/Game/Zone.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Functions/GameState.h"
#include "../Operations/Actions.h"
#include "../Operations/FieldMaskGenerator.h"
#include "../../Shared/Types/Types.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Functions/Predicate.h"
#include "../../Shared/Logger/Logger.h"
#include "../../Shared/Cards.h"
#include "../Registry/Registry.h"
#include <fstream>


namespace YGO
{
	using EffectBlock = Engine::Structures::EffectBlock;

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
		if (index > 10) return true;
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
		const auto& zone = Engine::Structures::Duel::getDuel()->players[this->side].cardZones[this->index];
		uint16_t n = 0;
		for (size_t i = 0; i < zone.effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(zone.zoneEffects[i].type & 0xf);
			if (type == ZoneEffectType::Permanent || type == ZoneEffectType::Temporary)
			{
				n++;
			}
		}
		return n;
	}
	uint16_t Zone::effectCount(uint16_t sourceID)
	{
		const auto& zone = Engine::Structures::Duel::getDuel()->players[this->side].cardZones[this->index];
		uint16_t n = 0;
		for (size_t i = 0; i < zone.effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(zone.zoneEffects[i].type & 0xf);
			if (type == ZoneEffectType::Permanent || type == ZoneEffectType::Temporary)
			{
				uint16_t id = Engine::Functions::CardProperty::GetCardId(zone.zoneEffectIDs[i]);
				if (id == sourceID)
				{
					n++;
				}
			}
		}
		return n;
	}
	ZoneEffect Zone::effect(uint8_t index)
	{
		const auto& zone = Engine::Structures::Duel::getDuel()->players[this->side].cardZones[this->index];
		uint8_t n = 0;
		for (size_t i = 0; i < zone.effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(zone.zoneEffects[i].type & 0xf);
			if (type != ZoneEffectType::Permanent && type != ZoneEffectType::Temporary) continue;
			if (n++ != index) continue;

			uint16_t id = Engine::Functions::CardProperty::GetCardId(zone.zoneEffectIDs[i]);
			switch (type)
			{
				case ZoneEffectType::Permanent:   return ZoneEffect::PermanentEffect(id, zone.zoneEffects[i].value);
				case ZoneEffectType::Temporary:   return ZoneEffect::TemporaryEffect(id, (zone.zoneEffects[i].type >> 4) + 1);
			}
		}
		return ZoneEffect{};
	}
	ZoneEffect Zone::effectFrom(uint16_t sourceID)
	{
		const auto& zone = Engine::Structures::Duel::getDuel()->players[this->side].cardZones[this->index];
		for (size_t i = 0; i < zone.effectCount; i++)
		{
			const auto type = static_cast<ZoneEffectType>(zone.zoneEffects[i].type & 0xf);
			if (type != ZoneEffectType::Permanent && type != ZoneEffectType::Temporary) continue;

			uint16_t id = Engine::Functions::CardProperty::GetCardId(zone.zoneEffectIDs[i]);
			if (id == sourceID)
			{
				switch (type)
				{
					case ZoneEffectType::Permanent:   return ZoneEffect::PermanentEffect(id, zone.zoneEffects[i].value);
					case ZoneEffectType::Temporary:   return ZoneEffect::TemporaryEffect(id, (zone.zoneEffects[i].type >> 4) + 1);
				}
			}
		}
		return ZoneEffect{};
	}
	std::vector<Zone> Zone::equippedCards()
	{
		std::vector<Zone> equipped;
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
		{
			const auto& zone = duel->players[this->side].cardZones[this->index];
			const auto type = static_cast<ZoneEffectType>(zone.zoneEffects[i].type & 0xf);
			if (type == ZoneEffectType::Equip)
			{
				uint16_t loc = zone.zoneEffectIDs[i];
				uint8_t equipSide = loc & 0x1;
				uint8_t equipZone = loc >> 8 & 0xff;
				equipped.push_back(Zone(equipSide, equipZone));
			}
		}
		return equipped;
	}
	void Zone::AddEffect(ZoneEffect effect)
	{
		if (effect.type == ZoneEffectType::Permanent)
		{
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, effect.sourceID, (effect.param << 8) | (uint8_t)ZoneEffectType::Permanent);
			return;
		}
		if (effect.type == ZoneEffectType::Temporary)
		{
			Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, effect.sourceID, ((effect.duration - 1) << 4) | (uint8_t)ZoneEffectType::Temporary);
			return;
		}
	}
	void Zone::RemoveEffect(ZoneEffect effect)
	{
		uint16_t sourceIntId = Engine::Functions::CardProperty::GetCardIntId(effect.sourceID);
		Engine::Functions::Action::QueueCommand((this->side << 15) | 0x87, sourceIntId, (this->index << 8) | this->side, 0x0100);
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
	void Zone::TogglePosition()
	{
		if (this->isEmpty() || this->index > 4) return;
		Engine::Functions::Action::ToggleMonsterPosition(this->side, this->index, 0, 0, 0);
	}
	void Zone::Destroy()
	{
		Runtime::Operations::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), Location::GRAVE, 2);
	}
	void Zone::ToGrave()
	{
		Runtime::Operations::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), Location::GRAVE, 0);
	}
	void Zone::Banish()
	{
		Runtime::Operations::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), Location::BANISHED, 0);
	}
	void Zone::ToHand()
	{
		Runtime::Operations::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;
		bool extra = this->card().subType() == Shared::Types::CardSubType::FUSION;

		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), extra ? Location::EXTRA : Location::HAND, 0);
	}
	void Zone::Tribute()
	{
		Engine::Functions::Action::TributeZone(this->side, this->index);
	}
	void Zone::ToDeck(bool top)
	{
		this->card().MoveToDeck(top);
	}
	void Zone::ToDestination(Location destination, bool destroy)
	{
		Runtime::Operations::FieldMaskGenerator maskGen;
		maskGen.zones[this->side][this->index] = true;
		auto block = Duel::currentEffectBlock;
		Engine::Functions::Action::SendCardFromField((EffectBlock*)block, maskGen.GenerateMask(), destination, destroy ? 2 : 0);
	}
	void Zone::ChangeControl()
	{
		if (this->isEmpty() || this->index > 4) return;
		auto duel = Engine::Structures::Duel::getDuel();
		auto& zone = duel->players[this->side].cardZones[this->index];
		bool inOwnersControl = this->card().owner() == this->side;

		Engine::Functions::Action::SetZoneStateFlag(this->side, this->index, 0, inOwnersControl ? 1u : 0u);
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
	void Zone::Negate(bool untilEndOfTurn)
	{
		if (this->IsNegated()) return;
		Runtime::Operations::Actions::AddZoneEffect(this->side, this->index, 0, (untilEndOfTurn ? 1 : 2) << 4 | 0xf);
		uint16_t opcode = (uint16_t)((this->side << 15) | 0xB1);

		Engine::Functions::Action::QueueCommand(opcode, this->index, 1, 0);
	}

	bool Zone::MonsterZone()
	{
		return this->index < 5;
	}
	bool Zone::CanBeTributed(const Player& tributeBy)
	{
		return Engine::Functions::GameState::CanBeTributed(tributeBy.playerIndex, this->side, this->index) != 0;
	}
	bool Zone::CanBeUsedForTributeSummon(const Player& tributeBy)
	{
		return Engine::Functions::GameState::CanBeUsedForTributeSummon(tributeBy.playerIndex, this->side, this->index) != 0;
	}
	bool Zone::CanBeTargeted()
	{
		if (this->isEmpty()) return false;
		if (!this->faceUp()) return true;
		return Engine::Functions::Predicate::CanBeTargeted(this->side, this->index);
	}
	bool Zone::UsedEffectThisTurn()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		for (size_t i = 0; i < duel->players[this->side].cardZones[this->index].effectCount; i++)
		{
			uint8_t type = duel->players[this->side].cardZones[this->index].zoneEffects[i].type;
			if (type == 0xf) return true;
		}

		return false;
	}
	bool Zone::IsNegated()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		auto& z = duel->players[this->side].cardZones[this->index];
		for (int i = 0; i < z.effectCount; i++)
		{
			uint8_t type = z.zoneEffects[i].type & 0xf;
			uint8_t subType = z.zoneEffects[i].type >> 4;
			if (type == 0xf && subType != 0)
			{
				return true;
			}
		}
		for (auto& callback : *Runtime::Registry::GetZoneNegatedCallbacks())
		{
			if (callback(*this))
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
	void Zone::Mark()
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
			const auto& zone = duel->players[this->side].cardZones[this->index];
			for (size_t i = 0; i < zone.effectCount; i++)
			{
				if ((zone.zoneEffects[i].type & 0xf) == 0xe && zone.zoneEffects[i].value == spriteIndex)
				{
					uint16_t sourceIntId = zone.zoneEffectIDs[i];
					Engine::Functions::Action::QueueCommand((this->side << 15) | 0x87, sourceIntId, (this->index << 8) | this->side, 0x0100);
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
	void Zone::Equip(Zone equipZone)
	{
		int destZone = equipZone.MoveToSpellTrapZone(equipZone.side != this->side);
		if (destZone < 0) return;

		Engine::Functions::Action::EquipCard(this->side, destZone << 8 | this->side, this->index << 8 | this->side, 1);
	}
	void Zone::Equip(Card equipCard, bool toZoneSide)
	{
		uint8_t equipSide = toZoneSide ? this->side : equipCard.getSide();

		int destZone = Runtime::Operations::Actions::GetEmptySpellTrapZone(equipSide);
		if (destZone < 0) return;

		equipCard.Move(equipSide, destZone);
		Engine::Functions::Action::EquipCard(equipSide, destZone << 8 | equipSide, this->index << 8 | this->side, 1);
	}
	int Zone::MoveToSpellTrapZone(bool toOpponent)
	{
		if (this->isEmpty() || this->index > 4) return -1;
		int idx = Runtime::Operations::Actions::GetEmptySpellTrapZone(this->side ^ (toOpponent ? 1 : 0));
		if (idx < 0) return -1;

		Engine::Functions::Action::MoveCardOnTheField((uint8_t*)Duel::currentEffectBlock, this->side, this->index, this->side ^ (toOpponent ? 1 : 0), idx);
		return idx;
	}
	bool Zone::AttackedThisTurn()
	{
		const auto& player = Engine::Structures::Duel::getDuel()->players[this->side];
		return
			((1 << this->index) & player.alreadyAttackedZones) != 0 &&
			Duel::currentPhase() >= Shared::Types::Phase::BattlePhase;
	}
	bool Zone::WasSummonedThisTurn()
	{
		for (int i = 0; i < this->effectCount(); i++)
		{
			auto effect = this->effect(i);
			if (effect.sourceID == Shared::Cards::EARTHBOUND_SPIRIT)
			{
				return true;
			}
		}
		return false;
	}
	bool Zone::WasSpecialSummoned()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].WasSpecialSummoned();
	}
	bool Zone::CanChangePosition()
	{
		auto duel = Engine::Structures::Duel::getDuel();
		return duel->players[this->side].cardZones[this->index].CanChangePosition();
	}
	void Zone::ResetAttackedThisTurn()
	{
		auto& player = Engine::Structures::Duel::getDuel()->players[this->side];
		player.alreadyAttackedZones &= ~(1 << this->index);
	}
}