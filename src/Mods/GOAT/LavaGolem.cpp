#include "GOAT.h"

namespace
{
	constexpr uint16_t LAVA_GOLEM = Cards::DARK_TITAN_OF_TERROR;

	uint8_t tributeZones[2] = { 0, 0 };

	bool Effect_LG(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().DealDamage(1000);

		return true;
	}
	bool Cost_LG(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourceZone().AddOncePerTurnFlag();
		
		return true;
	}
	bool SummonCondition(uint8_t side)
	{
		auto player = Duel::getPlayer(side);
		return
			!player.NormalSummonedThisTurn() &&
			player.CanSummon() &&
			!Duel::IsCardFaceUpOnTheField(Cards::MASK_OF_RESTRICT) &&
			player.opponent().NumberOfCardsOnField([](Zone zone) { return zone.MonsterZone(); }) >= 2;
	}
	bool Summon(int& state)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("You must Tribute @32@0 monsters from your opponent's side of the field. Do you wish to @2Summon@0?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (!Duel::DialogConfirmed()) return false;
				if (Duel::DialogResult().Answer == Answer::No) return true;
				state++;
			}break;
			case 2:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || !zone.MonsterZone() || zone.getSide() == Duel::turnPlayer().playerIndex) return false;

				zone.MarkForTribute();
				tributeZones[0] = zone.getIndex();

				state++;
			}break;
			case 3:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.getIndex() == tributeZones[0]) return false;
				if (zone.isEmpty() || !zone.MonsterZone() || zone.getSide() == Duel::turnPlayer().playerIndex) return false;

				zone.MarkForTribute();
				tributeZones[1] = zone.getIndex();

				state++;
			}break;
			case 4:
			{
				auto opp = Duel::turnPlayer().opponent();

				opp.zone(tributeZones[0]).Tribute();
				opp.zone(tributeZones[1]).Tribute();
				state++;
			}break;
			case 5:
			{
				Position position = Duel::CursorPrompt() == CursorPrompt::SpecialSummon_ATK ? Position::Attack : Position::Defense;
				Duel::turnPlayer().UsedHandCard().SpecialSummonFromHand(position, true);
				Duel::turnPlayer().SetNormalSummonedThisTurn(true);

				return true;
			}
		}

		return false;
	}
	void StandbyPhase()
	{
		auto player = Duel::turnPlayer();
		for (size_t i = 0; i < 5; i++)
		{
			auto zone = player.zone(i);
			if (zone.card().id() == LAVA_GOLEM && !zone.UsedEffectThisTurn())
			{
				zone.card().InvokeEffect();
			}
		}
	}

}

void Install_LavaGolem()
{
	Event::OnPhase(Phase::StandbyPhase, StandbyPhase);

	CardBuilder builder;
	builder
		.ID(LAVA_GOLEM)
		.InherentSpecialSummon(SummonRestriction::SpecialFirst)
		.CustomSpecialSummon(SummonCondition, Summon)
		.Effect({
			.effect = Effect_LG,
			.cost = Cost_LG
			})
		.Build();
}
