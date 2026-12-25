#include "GOAT.h"

namespace
{
	bool Effect_RaigekiBreak(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			if (self->zoneTargetStillValid(0))
			{
				self->targetZones()[0].Destroy();
			}
		}
		return true;
	}
	bool Condition_RaigekiBreak(EffectContext* self, EffectContext* target)
	{
		return
			self->sourcePlayer().cardsInHand() > 0 &&
			Duel::NumberOfCardsOnField([](Zone zone)
				{
					return zone.CanBeTargeted();
				}) > 1;
	}
	bool Cost_RaigekiBreak(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().ForceDiscard();

		return true;
	}
	bool Target_RaigekiBreak(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select a card to destroy");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || !zone.CanBeTargeted() || (zone.getSide() == self->sourceZone().getSide() && zone.getIndex() == self->sourceZone().getIndex())) return false;
				zone.Target();

				return true;
			}
		}

		return false;
	}
}
void Install_RaigekiBreak()
{
	CardBuilder builder("Raigeki Break");
	builder
		.Effect({
			.effect = Effect_RaigekiBreak,
			.condition = Condition_RaigekiBreak,
			.cost = Cost_RaigekiBreak,
			.target = Target_RaigekiBreak
			})
		.Build();
}