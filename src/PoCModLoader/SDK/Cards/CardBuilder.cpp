#include "CardBuilder.h"

namespace YGO
{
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
	CardBuilder& CardBuilder::SpellSpeed(uint8_t speed)
	{
		definition.spellSpeed = speed;
		return *this;
	}
	CardBuilder& CardBuilder::LimitStatus(CardLimit limit)
	{
		definition.limitStatus = limit;
		return *this;
	}
	CardBuilder& CardBuilder::SummonProcedure(void* x)
	{
		definition.summonProcedure = x;
		return *this;
	}
	CardBuilder& CardBuilder::UnRevivable()
	{
		definition.isUnrevivable = true;
		return *this;
	}
	CardBuilder& CardBuilder::UnTargetable(bool(*condition)(Zone zone) = nullptr)
	{
		definition.untargetableCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::UnAffectedBySpells(bool(*condition)(Zone zone) = nullptr)
	{
		definition.unaffectedBySpellsCondition = condition;
		return *this;
	}
	CardBuilder& CardBuilder::FusionMaterials(std::vector<uint16_t> materials)
	{
		definition.fusionMaterials = materials;
		return *this;
	}

	bool CardBuilder::Build()
	{
		return false; // Not implemented yet
	}
}