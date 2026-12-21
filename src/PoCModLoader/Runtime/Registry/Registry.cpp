#include "Registry.h"
#include <vector>
#include "../../Engine/Functions/CardProperty.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../../Engine/Structures/Duel.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../SDK/Game/Duel.h"

namespace Runtime::Registry
{
	EffectScript effectScripts[4096] = {};
	YGO::EffectCallbacks effectCallbacks[4096] = {};
	ZoneCondition battleProtectionConditions[4096] = {};	
	ZoneCondition piercingConditions[4096] = {};
	std::vector<CardTag> cardTags[4096] = {};
	std::vector<bool(*)(Zone zone)> zoneNegatedCallbacks = {};

	bool unrevivableCards[4096] = { false };
	bool spiritMonsters[4096] = { false };
	bool flipMonsters[4096] = { false };
	bool tunerMonsters[4096] = { false };
	bool synchroMonsters[4096] = { false };
	bool synchroSummonTriggers[4096] = { false };

	void RegisterUnRevivable(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		unrevivableCards[idx] = true;
	}
	EffectScript* GetEffectScripts()
	{
		return effectScripts;
	}
	bool* GetUnRevivableCards()
	{
		return unrevivableCards;
	}
	void AddCardTag(uint16_t cardID, CardTag tag)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		for (const auto& existingTag : cardTags[idx])
		{
			if (existingTag == tag) return;
		}

		cardTags[idx].push_back(tag);
	}
	std::vector<CardTag>* GetCardTags(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		return &cardTags[idx];
	}
	void RegisterSpiritMonster(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		spiritMonsters[idx] = true;
	}
	bool* GetSpiritMonsters()
	{
		return spiritMonsters;
	}
	void RegisterFlipMonster(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		flipMonsters[idx] = true;
	}
	bool* GetFlipMonsters()
	{
		return flipMonsters;
	}
	void RegisterTunerMonster(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		tunerMonsters[idx] = true;
	}
	bool* GetTunerMonsters()
	{
		return tunerMonsters;
	}
	void RegisterSynchroMonster(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		synchroMonsters[idx] = true;
	}
	bool* GetSynchroMonsters()
	{
		return synchroMonsters;
	}
	void RegisterSynchroSummonTrigger(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		synchroSummonTriggers[idx] = true;
	}
	bool* GetSynchroSummonTriggers()
	{
		return synchroSummonTriggers;
	}
	namespace
	{
		using EffectBlock = Engine::Structures::EffectBlock;

		uint32_t DispatchMainEffect(EffectCallback callback, EffectBlock* self, EffectBlock* target, int mode)
		{
			uint8_t effectState = *(uint8_t*)Engine::Addresses::Data::GameState::EFFECT_STATE;
			int state = 0x80 - effectState;

			auto selfCtx = EffectContext(self);
			auto targetCtx = EffectContext(target);

			if (callback(state, &selfCtx, target ? &targetCtx : nullptr)) return 0;
			else return (uint8_t)(0x80 - state);
		}
		uint32_t DispatchSubEffect(EffectCallback callback, EffectBlock* self, EffectBlock* target, int mode)
		{
			uint8_t& subState = *(uint8_t*)Engine::Addresses::Data::GameState::EFFECT_SUBSTATE;
			int state = subState;

			auto selfCtx = EffectContext(self);
			auto targetCtx = EffectContext(target);

			bool done = callback(state, &selfCtx, target ? &targetCtx : nullptr);
			if (done) subState = 0;
			else subState = (uint8_t)state;

			return done ? 1 : 0;
		}

		uint32_t __cdecl DispatchEffect(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].effect;
			if (!callback) return 0;

			if (self->GetFinishedResolving()) return 0;
			YGO::Duel::currentEffectBlock = self;
			return DispatchMainEffect(callback, self, target, mode);
		}
		bool __cdecl DispatchFilter(EffectBlock* self, uint16_t zoneSide)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].filter;
			if (!callback) return true;

			YGO::Duel::currentEffectBlock = self;
			auto ctx = EffectContext(self);
			return callback(&ctx, YGO::Duel::getPlayer(zoneSide & 1).zone(zoneSide >> 8));
		}
		uint32_t __cdecl DispatchCondition(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].condition;
			if (!callback) return 1;
			
			YGO::Duel::currentEffectBlock = self;
			auto selfCtx = EffectContext(self);
			auto targetCtx = EffectContext(target);
			return callback(&selfCtx, target ? &targetCtx : nullptr) ? 1 : 0;
		}
		uint32_t __cdecl DispatchCost(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].cost;
			if (!callback) return 1;

			YGO::Duel::currentEffectBlock = self;
			return DispatchSubEffect(callback, self, target, mode);
		}
		uint32_t __cdecl DispatchTarget(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].target;
			if (!callback) return 1;

			YGO::Duel::currentEffectBlock = self;

			uint8_t subState = *(uint8_t*)Engine::Addresses::Data::GameState::EFFECT_SUBSTATE;
			if (subState == 0) self->flags &= 0x1FFF;

			return DispatchSubEffect(callback, self, target, mode);
		}
	}
	void RegisterEffectCallbacks(uint16_t cardID, EffectCallbacks callbacks)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		effectCallbacks[idx] = callbacks;
		auto script = &effectScripts[idx];

		script->cardID = cardID;
		script->effect = callbacks.effect ? reinterpret_cast<uintptr_t>(&DispatchEffect) : 0;
		script->filter = callbacks.filter ? reinterpret_cast<uintptr_t>(&DispatchFilter) : 0;
		script->condition = callbacks.condition ? reinterpret_cast<uintptr_t>(&DispatchCondition) : 0;
		script->cost = callbacks.cost ? reinterpret_cast<uintptr_t>(&DispatchCost) : 0;
		script->target = callbacks.target ? reinterpret_cast<uintptr_t>(&DispatchTarget) : 0;
	}
	EffectCallbacks GetEffectCallbacks(uint16_t cardID)
	{
		if (cardID >= 4096) return {};
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		if (idx == 0 || idx >= 4096) return {};
		return effectCallbacks[idx];
	}
	void RegisterZoneNegated(bool(*isNegates)(Zone zone))
	{
		zoneNegatedCallbacks.push_back(isNegates);
	}
	std::vector<bool(*)(Zone zone)>* GetZoneNegatedCallbacks()
	{
		return &zoneNegatedCallbacks;
	}
	void RegisterPiercing(uint16_t cardID, ZoneCondition condition)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		piercingConditions[idx] = condition;
	}
	ZoneCondition GetPiercingCallbacks(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		return piercingConditions[idx];
	}
	void RegisterBattleProtection(uint16_t cardID, ZoneCondition condition)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		battleProtectionConditions[idx] = condition;
	}
	ZoneCondition GetBattleProtectionCallbacks(uint16_t cardID)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
		return battleProtectionConditions[idx];
	}
}