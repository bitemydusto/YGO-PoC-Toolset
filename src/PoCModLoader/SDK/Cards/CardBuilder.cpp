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
	CardBuilder& CardBuilder::SpellSpeed(Shared::Types::SpellSpeed speed)
	{
		if (speed != Shared::Types::SpellSpeed::Normal &&
			speed != Shared::Types::SpellSpeed::Quick &&
			speed != Shared::Types::SpellSpeed::Counter)
		{
			// Log an error message here, as the spell speed is invalid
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
			// Log an error message here, as the limit status is invalid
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
			// Log an error message here, as fusion materials must be 2 or 3 cards
			hasErrors = true;
			return *this;
		}
		definition.fusionMaterials = materials;
		return *this;
	}

	bool CardBuilder::Build()
	{
		if (hasErrors)
		{
			return false;
		}
		return false; // Not implemented yet
	}
}