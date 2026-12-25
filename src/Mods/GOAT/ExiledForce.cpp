#include "GOAT.h"

namespace
{
	bool Effect_ExiledForce(int& state, EffectContext* self, EffectContext* target)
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
	bool Condition_ExiledForce(EffectContext* self, EffectContext* target)
	{
		if (!self->sourceZone().CanBeTributed(self->sourcePlayer())) return false;

		return Duel::NumberOfCardsOnField([](Zone zone)
			{
				return (!zone.faceUp() || zone.CanBeTargeted()) && zone.MonsterZone();
			}) > 1;
	}
	bool Cost_ExiledForce(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourceZone().Tribute();

		return true;
	}
	bool Target_ExiledForce(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select a monster to destroy");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || !((!zone.faceUp() || zone.CanBeTargeted()) && zone.MonsterZone())) return false;
				zone.Target();

				return true;
			}
		}
		return false;
	}
}
void Install_ExiledForce()
{
	CardBuilder builder("Exiled Force");
	builder
		.Activatable()
		.Effect({
			.effect = Effect_ExiledForce,
			.condition = Condition_ExiledForce,
			.cost = Cost_ExiledForce,
			.target = Target_ExiledForce
			})
		.Build();
}