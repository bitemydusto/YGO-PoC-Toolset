#pragma once

#include <cstdint>
#include <vector>	
#include "CardDefinition.h"
#include "SummonDefinition.h"
#include "../Effects/EffectCallbacks.h"
#include "../../Shared/Types/Types.h"
#include "../Export.h"
#include "../../Shared/Logger/Logger.h"
#include "../Game/Card.h"

namespace YGO
{
	namespace logger = Shared::Logger;
	class MOD_API CardBuilder
	{
	public:
		CardBuilder& ID(uint16_t cardID);
		CardBuilder& Effect(EffectCallbacks effect);
		// Stat modifier the card applies to itself
		CardBuilder& StatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		// Stat modifier the card applies to other cards by its effect
		CardBuilder& EffectStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		// Stat modifier the card applies to other cards that it equips to
		CardBuilder& EquipStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		CardBuilder& AddTag(CardTag tag);
		CardBuilder& Tuner();
		CardBuilder& Synchro(SynchroRule rule = nullptr);
		CardBuilder& Spirit();
		CardBuilder& Flip();
		CardBuilder& NormalSummonTrigger();
		CardBuilder& CustomNormalSummonTrigger(void(*event)(Zone zone));
		CardBuilder& SpecialSummonTrigger();
		CardBuilder& CustomSpecialSummonTrigger(void(*event)(Zone zone));
		CardBuilder& SentToGraveTrigger();
		CardBuilder& CustomSentToGraveTrigger(void(*event)(Zone zone));
		CardBuilder& SynchroSummonTrigger();
		CardBuilder& Activatable();
		CardBuilder& ActivatableGrave();
		CardBuilder& ActivatableSt();
		CardBuilder& ActivatableHand();
		CardBuilder& SpellSpeed(SpellSpeed speed);
		CardBuilder& LimitStatus(CardLimit limit);
		CardBuilder& UnRevivable();
		CardBuilder& UnSummonableByEffect();
		CardBuilder& UnTargetable(bool(*condition)(Zone zone) = [](Zone zone) { return true; });
		CardBuilder& UnAffectedBySpells(bool(*condition)(Zone zone) = [](Zone zone) { return true; });
		CardBuilder& FusionMaterials(const std::initializer_list<uint16_t>& materials);
		CardBuilder& AttackCondition(bool(*condition)(Zone zone));

		CardBuilder& InherentSpecialSummon(SummonRestriction restriction);
		CardBuilder& CustomNormalSummon(SummonCondition condition, SummonProcedure procedure);
		CardBuilder& CustomSpecialSummon(SummonCondition condition, SummonProcedure procedure);

		bool Build();

	private:
		CardDefinition definition;

		bool hasErrors = false;
	};
}
