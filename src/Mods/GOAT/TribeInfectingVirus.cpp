#include "GOAT.h"

namespace
{
	constexpr uint16_t TRIBE = 0x800;

	CardType declaredType;

	bool Effect_Tribe(int& state, EffectContext* self, EffectContext* target)
	{
		Duel::NumberOfCardsOnField([](Zone zone)
			{
				if (zone.faceUp() && zone.card().cardType() == declaredType)
				{
					zone.Mark();
				}
				return true;
			});
		Duel::SendMarkedZones(Location::GRAVE, true);

		return true;
	}
	bool Condition_Tribe(int& state, EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().cardsInHand() > 0;
	}
	bool Cost_Tribe(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				self->sourcePlayer().ForceDiscard(1, false);
				state++;
			}break;
			case 1:
			{
				Duel::ShowDialog("Select a @3Monster Type:@0", DialogMode::TYPE);
				state++;
			}break;
			case 2:
			{
				if (!Duel::DialogConfirmed()) return false;

				declaredType = Duel::DialogResult().Type;

				return true;
			}
		}

		return false;
	}
}

void Install_Tribe()
{
	CardBuilder builder;
	builder
		.ID(TRIBE)
		.Activatable()
		.Effect({
			.effect = Effect_Tribe,
			.condition = Condition_Tribe,
			.cost = Cost_Tribe
			})
		.Build();
}