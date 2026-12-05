#include "../../SDK/CardBuilder/CardBuilder.h"
#include "../../SDK/Effects/EffectContext.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../Registry/Registry.h"
#include "../../Engine/Structures/EffectScript.h"
#include "../../Shared/Structures/EffectBlock.h"
#include "../../Engine/Functions/CardProperty.h"

namespace YGO
{
	namespace
	{
		using EffectBlock = Shared::Structures::EffectBlock;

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

			return DispatchMainEffect(callback, self, target, mode);
		}
		bool __cdecl DispatchFilter(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].filter;
			if (!callback) return true;

			return DispatchSubEffect(callback, self, target, mode);
		}
		uint32_t __cdecl DispatchCondition(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].condition;
			if (!callback) return 1;

			return DispatchSubEffect(callback, self, target, mode);
		}
		uint32_t __cdecl DispatchCost(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].cost;
			if (!callback) return 1;

			return DispatchSubEffect(callback, self, target, mode);
		}
		uint32_t __cdecl DispatchTarget(EffectBlock* self, EffectBlock* target, int mode)
		{
			auto callback = Runtime::Registry::effectCallbacks[self->GetIntID()].target;
			if (!callback) return 1;

			return DispatchSubEffect(callback, self, target, mode);
		}
	}

	CardBuilder::CardBuilder(uint16_t cardID)
	{
		definition.cardID = cardID;
	}
	CardBuilder& CardBuilder::Effect(EffectCallbacks effect)
	{
		definition.effect = effect;
		return *this;
	}
	CardBuilder& CardBuilder::AddTag(CardTag tag)
	{
		definition.tags.push_back(tag);
		return *this;
	}
	CardBuilder& CardBuilder::Tuner()
	{
		definition.isTuner = true;
		return *this;
	}
	CardBuilder& CardBuilder::Synchro()
	{
		definition.isSynchro = true;
		return *this;
	}
	CardBuilder& CardBuilder::Spirit()
	{
		definition.isSpirit = true;
		return *this;
	}
	CardBuilder& CardBuilder::Flip()
	{
		definition.isFlip = true;
		return *this;
	}
	CardBuilder& CardBuilder::NormalSummonTrigger()
	{
		definition.hasNormalSummonTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::SpecialSummonTrigger()
	{
		definition.hasSpecialSummonTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::Activatable()
	{
		definition.isActivatable = true;
		return *this;
	}
	CardBuilder& CardBuilder::ActivatableGrave()
	{
		definition.isActivatableGrave = true;
		return *this;
	}
	CardBuilder& CardBuilder::ActivatableSt()
	{
		definition.isActivatableSt = true;
		return *this;
	}
	CardBuilder& CardBuilder::ActivatableHand()
	{
		definition.isActivatableHand = true;
		return *this;
	}
	CardBuilder& CardBuilder::SpellSpeed(Shared::Types::SpellSpeed speed)
	{
		if (speed != Shared::Types::SpellSpeed::Normal &&
			speed != Shared::Types::SpellSpeed::Quick &&
			speed != Shared::Types::SpellSpeed::Counter)
		{
			logger::Log("Invalid spell speed specified for card ID: " + std::to_string(definition.cardID));
			hasErrors = true;
			return *this;
		}

		definition.spellSpeed = speed;
		return *this;
	}
	CardBuilder& CardBuilder::LimitStatus(CardLimit limit)
	{
		if (limit != CardLimit::Forbidden && 
			limit != CardLimit::Limited && 
			limit != CardLimit::SemiLimited && 
			limit != CardLimit::Unlimited)
		{
			logger::Log("Invalid limit status specified for card ID: " + std::to_string(definition.cardID));
			hasErrors = true;
			return *this;
		}

		definition.limitStatus = limit;
		return *this;
	}
	CardBuilder& CardBuilder::UnRevivable()
	{
		definition.isUnrevivable = true;
		return *this;
	}
	CardBuilder& CardBuilder::UnTargetable(bool(*condition)(Zone zone))
	{
		definition.untargetableCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::UnAffectedBySpells(bool(*condition)(Zone zone))
	{
		definition.unaffectedBySpellsCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::FusionMaterials(const std::initializer_list<uint16_t>& materials)
	{
		if (materials.size() < 2 || materials.size() > 3)
		{
			logger::Log("Invalid number of fusion materials specified for card ID: " + std::to_string(definition.cardID) + ". Must be 2 or 3.");
			hasErrors = true;
			return *this;
		}
		definition.fusionMaterials = materials;
		return *this;
	}

	bool CardBuilder::Build()
	{
		if (hasErrors) return false;

		auto idx = Engine::Functions::CardProperty::GetCardIntId(definition.cardID);
		auto callbacks = &Runtime::Registry::effectCallbacks[idx];

		callbacks->effect = this->definition.effect.effect;
		callbacks->filter = this->definition.effect.filter;
		callbacks->condition = this->definition.effect.condition;
		callbacks->cost = this->definition.effect.cost;
		callbacks->target = this->definition.effect.target;

		Engine::Structures::EffectScript script;
		script.cardID = definition.cardID;
		script.effect = callbacks->effect ? reinterpret_cast<uintptr_t>(&DispatchEffect) : 0;
		script.filter = callbacks->filter ? reinterpret_cast<uintptr_t>(&DispatchFilter) : 0;
		script.condition = callbacks->condition ? reinterpret_cast<uintptr_t>(&DispatchCondition) : 0;
		script.cost = callbacks->cost ? reinterpret_cast<uintptr_t>(&DispatchCost) : 0;
		script.target = callbacks->target ? reinterpret_cast<uintptr_t>(&DispatchTarget) : 0;

		Runtime::Registry::RegisterEffectScript(definition.cardID, script);

		for (const auto& tag : definition.tags)
		{
			Runtime::Registry::AddCardTag(definition.cardID, tag);
		}
		if (definition.isSpirit) Runtime::Registry::RegisterSpiritMonster(definition.cardID);
		if (definition.isFlip) Runtime::Registry::RegisterFlipMonster(definition.cardID);
		if (definition.isTuner) Runtime::Registry::RegisterTunerMonster(definition.cardID);
		if (definition.isSynchro) Runtime::Registry::RegisterSynchroMonster(definition.cardID);

		return true;
	}
}