#include "GOAT.h"

namespace
{
	bool Effect_AbyssSoldier(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			if (self->zoneTargetStillValid(0))
			{
				self->targetZones()[0].ToHand();
			}
		}
		return true;
	}
	bool Condition_AbyssSoldier(EffectContext* self, EffectContext* target)
	{
		if (self->sourceZone().UsedEffectThisTurn()) return false;

		return self->sourcePlayer().NumberOfCardsInLocation(Location::HAND, [](Card card)
			{
				return card.IsMonster() && card.attribute() == Attribute::WATER;
			}) > 0;
	}
	bool Cost_AbyssSoldier(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				self->sourceZone().AddOncePerTurnFlag();
				Duel::ShowDialog("Discard a @2WATER@0 monster from your hand");
				state++;
			}break;
			case 1:
			{
				if (!Duel::HandSelectionConfirmed()) return false;
				auto card = Duel::SelectedHandCard();

				if (card.getSide() != self->sourcePlayer().playerIndex || !card.IsMonster() || card.attribute() != Attribute::WATER) return false;
				card.Discard();

				return true;
			}
		}

		return false;
	}
	bool Target_AbyssSoldier(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select a card on the field");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || (zone.faceUp() && !zone.CanBeTargeted())) return false;
				zone.Target();

				return true;
			}
		}

		return false;
	}
}
void Install_AbyssSoldier()
{
	CardBuilder builder("Abyss Soldier");
	builder
		.Activatable()
		.Effect({
			.effect = Effect_AbyssSoldier,
			.condition = Condition_AbyssSoldier,
			.cost = Cost_AbyssSoldier,
			.target = Target_AbyssSoldier
			})
		.Build();
}