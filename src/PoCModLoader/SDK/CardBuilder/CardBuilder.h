#pragma once

#include <cstdint>
#include <vector>	
#include "CardDefinition.h"
#include "SummonDefinition.h"
#include "../Effect/EffectCallbacks.h"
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
		CardBuilder();
		CardBuilder(uint16_t ID);
		CardBuilder(const char* name);
		CardBuilder(const char* name, uint16_t& ID);

		CardBuilder& ID(uint16_t cardID);
		CardBuilder& Effect(EffectCallbacks effect);
		// Stat modifier the card applies to itself
		CardBuilder& StatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		// Stat modifier the card applies to other cards by its effect
		CardBuilder& EffectStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		// Stat modifier the card applies to other cards that it equips to
		CardBuilder& EquipStatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
		CardBuilder& AddTag(CardTag tag);
		// Tags the monster as tuner monster
		CardBuilder& Tuner();
		// Tags the monster as a synchro monster, with an optional synchro rule for custom synchro summoning conditions
		// Does't require additional summon condition or procedure, it can be summoned by using the given synchro rule or the default one (1 tuner + 1+ non-tuner)
		CardBuilder& Synchro(SynchroRule rule = nullptr);
		// Tags the monster as a spirit monster
		CardBuilder& Spirit();
		// Tags the monster as a flip monster
		CardBuilder& Flip();
		// Makes the monster trigger its effect on normal summon
		CardBuilder& NormalSummonTrigger();
		// Runs custom event when the monster is normal summoned
		CardBuilder& CustomNormalSummonTrigger(void(*event)(Zone summonedZone));
		// Makes the monster trigger its effect on flip summon
		// Don't combine it with Flip(), which already triggers on flip summon
		CardBuilder& FlipSummonTrigger();
		// Makes the monster trigger its effect on special summon
		CardBuilder& SpecialSummonTrigger();
		// Runs custom event when the monster is special summoned
		CardBuilder& CustomSpecialSummonTrigger(void(*event)(Zone summonedZone));
		// Makes the monster trigger its effect when it is sent to the graveyard
		CardBuilder& SentToGraveTrigger();
		// Runs custom event when the monster is sent to the graveyard
		CardBuilder& CustomSentToGraveTrigger(void(*event)(Zone zone));
		// Makes the monster trigger its effect when it is destroyed by battle
		CardBuilder& DestroyedByBattleTrigger();
		// Runs custom event when the monster is destroyed by battle
		CardBuilder& CustomDestroyedByBattleTrigger(void(*event)(Zone zone));
		// Makes the monster trigger its effect when it inflicts battle damage to the opponent
		CardBuilder& DamageInflictedTrigger();
		// Makes the monster trigger its effect when it is synchro summoned
		CardBuilder& SynchroSummonTrigger();
		// Makes the monster's effectivatable on the field
		CardBuilder& Activatable();
		// Makes the monster's effectivatable in the graveyard
		CardBuilder& ActivatableGrave();
		// Makes the monster's effectivatable in ST zone
		CardBuilder& ActivatableSt();
		// Makes the monster's effectivatable in the hand
		CardBuilder& ActivatableHand();
		CardBuilder& SpellSpeed(SpellSpeed speed);
		// Keeps the Normal Spell or Normal Trap on the field after it resolves, unless it was negated
		// The card has to be sent to the graveyard manually when it should leave
		CardBuilder& StayAfterResolution();
		// Sets the card's limit status
		CardBuilder& LimitStatus(CardLimit limit);
		CardBuilder& UnRevivable();
		CardBuilder& UnSummonableByEffect();
		// Makes the card un-targetable by effects, with an optional condition for when it is un-targetable
		CardBuilder& UnTargetable(bool(*condition)(Zone zone) = [](Zone zone) { return true; });
		// Makes the card un-affectable by effects, with an optional condition for when it is un-affectable
		CardBuilder& UnAffectedBySpells(bool(*condition)(Zone zone) = [](Zone zone) { return true; });
		// Sets the fusion materials for the monster
		CardBuilder& FusionMaterials(const std::initializer_list<uint16_t>& materials);
		// Ties the monster's attack condition to a custom function, which returns true if the monster can attack
		CardBuilder& AttackCondition(bool(*condition)(Zone zone));
		CardBuilder& Piercing(bool(*condition)(Zone zone) = [](Zone zone) { return true; });
		CardBuilder& BattleProtection(bool(*condition)(Zone zone) = [](Zone zone) { return true; });


		// Gives the monster an inherent summon from the hand, use SpecialOnly for Nomi and SpecialFirst for semi-Nomi monsters
		CardBuilder& InherentSpecialSummon(SummonRestriction restriction);
		// Gives the monster a custom normal summon procedure
		CardBuilder& CustomNormalSummon(SummonCondition condition, SummonProcedure procedure);
		// Gives the monster a custom special summon procedure
		CardBuilder& CustomSpecialSummon(SummonCondition condition, SummonProcedure procedure);
		CardBuilder& CanBeNormalSummoned(bool summonable);
		CardBuilder& CanBeNormalSet(bool settable);



		bool Build();

	private:
		CardDefinition definition;

		bool hasErrors = false;
	};
}
