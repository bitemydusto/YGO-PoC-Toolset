#include "GOAT.h"

namespace
{
	uint16_t AIRKNIGHT_PARSHATH = 0xffff;

	bool Effect_AirknightParshath(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().Draw();
		return true;
	}

	void DrawAfterDamageDealt()
	{
		if (!Duel::IsLocalAuthority()) return;
		auto battleResult = Duel::BattleResult();

		for (int i = 0; i < 2; i++)
		{
			auto side = battleResult.side(i);
			if (side.zone().card().id() == AIRKNIGHT_PARSHATH)
			{
				auto other = battleResult.side(i ^ 1);
				if (other.getDamage() > 0)
				{
					side.zone().card().InvokeEffect();
					return;
				}
			}
		}
	}
}
void Install_AirknightParshath()
{
	CardBuilder builder("Airknight Parshath", AIRKNIGHT_PARSHATH);
	bool success = builder
		.Piercing()
		.Effect({
			.effect = Effect_AirknightParshath,
			})
		.Build();

	if (!success) return;
	Event::AfterDamageCalculation(DrawAfterDamageDealt);
}