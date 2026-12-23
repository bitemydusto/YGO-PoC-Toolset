#include "GOAT.h"

namespace
{
	bool Effect_AirknightParshath(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().Draw();
		return true;
	}
}
void Install_AirknightParshath()
{
	CardBuilder builder("Airknight Parshath");
	builder
		.Piercing()
		.DamageInflictedTrigger()
		.Effect({
			.effect = Effect_AirknightParshath,
			})
		.Build();
}