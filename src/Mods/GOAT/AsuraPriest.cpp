#include "GOAT.h"

namespace
{
	uint16_t ASURA_PRIEST = 0xffff;

	void AfterDamageCalc()
	{
		auto result = Duel::BattleResult();
		if (result.isDirectAttack()) return;

		auto attackerZone = result.attacker().zone();
		if (attackerZone.card().id() == ASURA_PRIEST && !attackerZone.IsNegated())
		{
			attackerZone.ResetAttackedThisTurn();

			if (Duel::getPlayer(attackerZone.getSide()).isLocal())
			{
				auto defenderZone = result.defender().zone();
				auto effect = ZoneEffect::PermanentEffect(ASURA_PRIEST, (uint8_t)attackerZone.card().instance());
				defenderZone.AddEffect(effect);

				attackerZone.AddOncePerTurnFlag();
			}
		}
	}
	void EndPhase()
	{
		for (int i = 0; i < 2; i++)
		{
			auto player = Duel::getPlayer(i);
			for (int j = 0; j < 5; j++)
			{
				auto zone = player.zone(j);
				for (int k = 0; k < zone.effectCount(); k++)
				{
					auto effect = zone.effect(k);
					if (effect.sourceID == ASURA_PRIEST)
					{
						zone.RemoveEffect(effect);
					}
				}
			}
		}
	}
	bool IsValidAttackTarget(Zone attacker, Zone target)
	{
		if (attacker.card().id() == ASURA_PRIEST)
		{
			for (int i = 0; i < target.effectCount(); i++)
			{
				auto effect = target.effect(i);
				if (effect.sourceID == ASURA_PRIEST && effect.param == attacker.card().instance())
				{
					return false;
				}
			}
		}
		return true;
	}
}
void Install_AsuraPriest()
{
	CardBuilder builder("Asura Priest", ASURA_PRIEST);
	builder
		.Spirit()
		.UnRevivable()
		.UnSummonableByEffect()
		.AttackCondition([](Zone zone)
			{
				return !zone.UsedEffectThisTurn() || Duel::getPlayer(zone.getSide()).opponent().NumberOfFreeMonsterZones() < 5;
			});

	if (!builder.Build()) return;

	Event::AfterDamageCalculation(AfterDamageCalc);
	Event::OnPhase(Phase::EndPhase, EndPhase);
	Rule::IsValidAttackTarget(IsValidAttackTarget);
}