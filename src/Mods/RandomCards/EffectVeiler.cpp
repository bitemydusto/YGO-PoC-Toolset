#include "RandomCards.h"

namespace
{
	bool Effect_EffectVeiler(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			self->targetZones()[0].Negate(true);
		}
		return true;
	}
	bool Condition_EffectVeiler(EffectContext* self, EffectContext* target)
	{
		return
			(Duel::currentPhase() == Phase::MainPhase ||
			Duel::currentPhase() == Phase::MainPhase2 ) &&
			self->sourcePlayer().playerIndex != Duel::turnPlayer().playerIndex &&
			Duel::turnPlayer().NumberOfCardsOnField([](Zone zone)
				{
					return zone.MonsterZone() && zone.faceUp() && zone.CanBeTargeted() && zone.card().subType() != CardSubType::NORMAL;
				}) > 0;
	}
	bool Cost_EffectVeiler(int& state, EffectContext* self, EffectContext* target)
	{
		auto inst = self->sourceCard().instance();

		for (int i = 0; i < self->sourcePlayer().cardsInHand(); i++)
		{
			auto card = self->sourcePlayer().hand(i);
			if (card.instance() == inst)
			{
				self->sourcePlayer().Discard(i);
				break;
			}
		}

		return true;
	}
	bool Target_EffectVeiler(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Target a monster on your opponent's field.");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;

				auto zone = Duel::SelectedZone();
				if (zone.isEmpty() || !zone.MonsterZone() || !zone.faceUp() || !zone.CanBeTargeted() || zone.card().subType() == CardSubType::NORMAL) return false;
				zone.Target();

				return true;
			}break;
		}
		return false;
	}
}
void Install_EffectVeiler()
{
	CardBuilder builder("Effect Veiler");
	builder
		.Tuner()
		.ActivatableHand()
		.SpellSpeed(SpellSpeed::Quick)
		.Effect({
			.effect = Effect_EffectVeiler,
			.condition = Condition_EffectVeiler,
			.cost = Cost_EffectVeiler,
			.target = Target_EffectVeiler
			})
		.Build();
}
