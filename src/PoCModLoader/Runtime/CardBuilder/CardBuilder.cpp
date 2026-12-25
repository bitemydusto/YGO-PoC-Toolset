#include <string>
#include "../../SDK/CardBuilder/CardBuilder.h"
#include "../../SDK/Effect/EffectContext.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Addresses/Data/Misc.h"
#include "../Registry/Registry.h"
#include "../Registry/CardFlags.h"
#include "../Registry/SummonRegistry.h"
#include "../Registry/EventRegistry.h"
#include "../../Engine/Structures/EffectScript.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Runtime/Operations/Actions.h"

namespace YGO
{
	CardBuilder::CardBuilder() {}
	CardBuilder::CardBuilder(uint16_t ID)
	{
		definition.cardID = ID;
	}
	CardBuilder::CardBuilder(const char* name)
	{
		int id = Runtime::Operations::Actions::GetCardIdByName(name);
		if (id >= 0)
		{
			definition.cardID = (uint16_t)id;
			return;
		}
		logger::Log("CardBuilder: Card name not found: " + std::string(name));
		hasErrors = true;
	}
	CardBuilder::CardBuilder(const char* name, uint16_t& ID)
	{
		int id = Runtime::Operations::Actions::GetCardIdByName(name);
		if (id >= 0)
		{
			definition.cardID = (uint16_t)id;
			ID = definition.cardID;
			return;
		}
		logger::Log("CardBuilder: Card name not found: " + std::string(name));
		hasErrors = true;
	}
	CardBuilder& CardBuilder::ID(uint16_t cardID)
	{
		definition.cardID = cardID;
		return *this;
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
	CardBuilder& CardBuilder::Synchro(SynchroRule rule)
	{
		definition.isSynchro = true;
		definition.summonDefinition.synchroRule = rule;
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
	CardBuilder& CardBuilder::CustomNormalSummonTrigger(void(*event)(Zone zone))
	{
		definition.customNormalSummonTrigger = event;
		return *this;
	}
	CardBuilder& CardBuilder::FlipSummonTrigger()
	{
		definition.hasFlipSummonTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::SpecialSummonTrigger()
	{
		definition.hasSpecialSummonTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::CustomSpecialSummonTrigger(void(*event)(Zone zone))
	{
		definition.customSpecialSummonTrigger = event;
		return *this;
	}
	CardBuilder& CardBuilder::SentToGraveTrigger()
	{
		definition.hasSentToGraveTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::CustomSentToGraveTrigger(void(*event)(Zone zone))
	{
		definition.customSentToGraveTrigger = event;
		return *this;
	}
	CardBuilder& CardBuilder::DestroyedByBattleTrigger()
	{
		definition.hasDestroyedByBattleTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::CustomDestroyedByBattleTrigger(void(*event)(Zone zone))
	{
		definition.customDestroyedByBattleTrigger = event;
		return *this;
	}
	CardBuilder& CardBuilder::DamageInflictedTrigger()
	{
		definition.hasDamageInflictedTrigger = true;
		return *this;
	}
	CardBuilder& CardBuilder::SynchroSummonTrigger()
	{
		definition.hasSynchroSummonTrigger = true;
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
	CardBuilder& CardBuilder::UnSummonableByEffect()
	{
		definition.unSummonableByEffect = true;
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
	CardBuilder& CardBuilder::InherentSpecialSummon(SummonRestriction restriction)
	{
		definition.summonDefinition.hasInherentSpecialSummon = true;
		definition.summonDefinition.summonRestriction = restriction;
		return *this;
	}
	CardBuilder& CardBuilder::CustomNormalSummon(std::function<bool(uint8_t side)> condition, SummonProcedure procedure)
	{
		definition.summonDefinition.normalSummonCondition = condition;
		definition.summonDefinition.normalProcedure = procedure;
		return *this;
	}
	CardBuilder& CardBuilder::CustomSpecialSummon(std::function<bool(uint8_t side)> condition, SummonProcedure procedure)
	{
		definition.summonDefinition.specialSummonCondition = condition;
		definition.summonDefinition.specialProcedure = procedure;
		return *this;
	}
	CardBuilder& CardBuilder::CanBeNormalSummoned(bool summonable)
	{
		definition.summonDefinition.canBeNormalSummoned = summonable;
		return *this;
	}
	CardBuilder& CardBuilder::CanBeNormalSet(bool settable)
	{
		definition.summonDefinition.canBeNormalSet = settable;
		return *this;
	}
	CardBuilder& CardBuilder::StatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def))
	{
		definition.statModifier = modifier;
		return *this;
	}
	CardBuilder& CardBuilder::EffectStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def))
	{
		definition.effectStatModifier = modifier;
		return *this;
	}
	CardBuilder& CardBuilder::EquipStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def))
	{
		definition.equipModifier = modifier;
		return *this;
	}
	CardBuilder& CardBuilder::AttackCondition(bool(*condition)(Zone zone))
	{
		definition.attackCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::Piercing(bool(*condition)(Zone zone))
	{
		definition.piercingCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::BattleProtection(bool(*condition)(Zone zone))
	{
		definition.battleProtectionCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::StayAfterResolution()
	{
		definition.staysAfterResolution = true;
		return *this;
	}

	bool CardBuilder::Build()
	{
		if (hasErrors) return false;

		EffectCallbacks callbacks;
		callbacks.effect = this->definition.effect.effect;
		callbacks.filter = this->definition.effect.filter;
		callbacks.condition = this->definition.effect.condition;
		callbacks.cost = this->definition.effect.cost;
		callbacks.target = this->definition.effect.target;
		Runtime::Registry::RegisterEffectCallbacks(definition.cardID, callbacks);

		for (const auto& tag : definition.tags)
		{
			Runtime::Registry::AddCardTag(definition.cardID, tag);
		}
		if (definition.isSpirit)
		{
			Runtime::Registry::RegisterSpiritMonster(definition.cardID);
			Runtime::Registry::RegisterCanBeSpecialSummonedByEffect(definition.cardID, false);
		}
		if (definition.isFlip) Runtime::Registry::RegisterFlipMonster(definition.cardID);
		if (definition.isTuner) Runtime::Registry::RegisterTunerMonster(definition.cardID);
		if (definition.isSynchro)
		{
			Runtime::Registry::RegisterSynchroMonster(definition.cardID);
			if (definition.summonDefinition.synchroRule)
			{
				Runtime::Registry::RegisterSynchroRule(definition.cardID, definition.summonDefinition.synchroRule);
			}
			if (definition.hasSynchroSummonTrigger)
			{
				Runtime::Registry::RegisterSynchroSummonTrigger(definition.cardID);
			}
		}
		if (definition.isActivatable) Runtime::Registry::RegisterActivatable(definition.cardID);
		if (definition.isActivatableGrave) Runtime::Registry::RegisterActivatableGrave(definition.cardID);
		if (definition.isActivatableSt) Runtime::Registry::RegisterActivatableSt(definition.cardID);
		if (definition.staysAfterResolution)
		{
			auto type = Card::cardType(definition.cardID);
			bool isSpellTrap = type == Shared::Types::CardType::Spell || type == Shared::Types::CardType::Trap;

			if (isSpellTrap && Card::spellTrapType(definition.cardID) == Shared::Types::CardSpellTrapType::NORMAL)
			{
				Runtime::Registry::RegisterStaysAfterResolution(definition.cardID);
			}
			else logger::Log("CardBuilder: StayAfterResolution only works for Normal Spells and Traps, card ID: " + std::to_string(definition.cardID));
		}
		if (definition.isActivatableHand)
		{
			Runtime::Registry::RegisterActivatableHand(definition.cardID);
			if (definition.spellSpeed > SpellSpeed::Normal) Runtime::Registry::RegisterResponseWindow(definition.cardID, 0x3f);
		}
		if (definition.hasNormalSummonTrigger) Runtime::Registry::RegisterNormalSummonTrigger(definition.cardID);
		if (definition.hasFlipSummonTrigger) Runtime::Registry::RegisterFlipSummonTrigger(definition.cardID);
		if (definition.hasSpecialSummonTrigger) Runtime::Registry::RegisterSpecialSummonTrigger(definition.cardID);
		if (definition.isUnrevivable) Runtime::Registry::RegisterUnRevivable(definition.cardID);
		if (definition.unSummonableByEffect) Runtime::Registry::RegisterCanBeSpecialSummonedByEffect(definition.cardID, false);
		if (definition.spellSpeed != Shared::Types::SpellSpeed::Normal) Runtime::Registry::RegisterSpellSpeed(definition.cardID, definition.spellSpeed);
		if (definition.limitStatus != CardLimit::Unlimited) Runtime::Registry::RegisterCardLimit(definition.cardID, definition.limitStatus);
		if (definition.untargetableCondition) Runtime::Registry::RegisterUnTargetable(definition.cardID, definition.untargetableCondition);
		if (definition.unaffectedBySpellsCondition) Runtime::Registry::RegisterUnAffectedBySpells(definition.cardID, definition.unaffectedBySpellsCondition);
		if (!definition.fusionMaterials.empty()) Runtime::Registry::RegisterFusion(definition.cardID, definition.fusionMaterials);
		
		const auto& summon = definition.summonDefinition;
		if (summon.hasInherentSpecialSummon)
		{
			if (summon.summonRestriction != SummonRestriction::None)
			{
				Runtime::Registry::RegisterInherentSpecialSummon(definition.cardID, summon.summonRestriction == SummonRestriction::SpecialFirst);
			}
		}
		if (summon.normalProcedure || summon.specialProcedure)
		{
			uint16_t intID = Engine::Functions::CardProperty::GetCardIntId(this->definition.cardID);
			bool extra = Engine::Functions::CardProperty::GetCardSubType(intID) == (uint8_t)Shared::Types::CardSubType::FUSION;

			Runtime::Registry::RegisterSummonConditions(definition.cardID, summon.normalSummonCondition, summon.specialSummonCondition);
			Runtime::Registry::RegisterSummonProcedures(definition.cardID, summon.normalProcedure, summon.specialProcedure, extra);
		}

		if (definition.statModifier || definition.effectStatModifier || definition.equipModifier)
		{

			if (definition.statModifier)
			{
				auto modifier = definition.statModifier;
				auto fun = [modifier](uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
					{
						// Modify stats
						// 0x20 = ATK, 0x24 = DEF
						uint32_t& refATK = *(uint32_t*)(statAddress + 0x20);
						uint32_t& refDEF = *(uint32_t*)(statAddress + 0x24);

						modifier(Duel::getPlayer(playerIdx).zone(zoneIdx), refATK, refDEF);

					};
				Runtime::Registry::RegisterStatChange(this->definition.cardID, fun);
			}
			if (definition.effectStatModifier)
			{
				auto modifier = definition.effectStatModifier;
				auto fun = [modifier](uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
					{
						// Modify stats
						// 0x20 = ATK, 0x24 = DEF
						uint32_t& refATK = *(uint32_t*)(statAddress + 0x20);
						uint32_t& refDEF = *(uint32_t*)(statAddress + 0x24);

						modifier(Duel::getPlayer(playerIdx).zone(zoneIdx), refATK, refDEF);

					};
				Runtime::Registry::RegisterStatChangeEffect(this->definition.cardID, fun);
			}
			if (definition.equipModifier)
			{
				auto modifier = definition.equipModifier;
				auto fun = [modifier](uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
					{
						// Modify stats
						// 0x20 = ATK, 0x24 = DEF
						uint32_t& refATK = *(uint32_t*)(statAddress + 0x20);
						uint32_t& refDEF = *(uint32_t*)(statAddress + 0x24);

						modifier(Duel::getPlayer(playerIdx).zone(zoneIdx), refATK, refDEF);

					};
				Runtime::Registry::RegisterStatChangeEquip(this->definition.cardID, fun);
			}
		}
		if (definition.attackCondition)
		{
			Runtime::Registry::RegisterCanMonsterAttack(this->definition.cardID, definition.attackCondition);
		}
		if (definition.customNormalSummonTrigger)
		{
			Runtime::Registry::RegisterNormalSummonCustomTrigger(this->definition.cardID, this->definition.customNormalSummonTrigger);
		}
		if (definition.customSpecialSummonTrigger)
		{
			Runtime::Registry::RegisterSpecialSummonCustomTrigger(this->definition.cardID, this->definition.customSpecialSummonTrigger);
		}
		if (definition.hasSentToGraveTrigger || definition.customSentToGraveTrigger)
		{
			Runtime::Registry::RegisterSentToGraveTrigger(this->definition.cardID, this->definition.customSentToGraveTrigger);
		}
		if (definition.hasDestroyedByBattleTrigger || definition.customDestroyedByBattleTrigger)
		{
			Runtime::Registry::RegisterDestroyedByBattleTrigger(this->definition.cardID, this->definition.customDestroyedByBattleTrigger);
		}
		if (definition.hasDamageInflictedTrigger)
		{
			Runtime::Registry::RegisterDamageInflictedTrigger(this->definition.cardID);
		}
		if (definition.piercingCondition)
		{
			Runtime::Registry::RegisterPiercing(this->definition.cardID, definition.piercingCondition);
		}
		if (definition.battleProtectionCondition)
		{
			Runtime::Registry::RegisterBattleProtection(this->definition.cardID, definition.battleProtectionCondition);
		}

		return true;
	}
}