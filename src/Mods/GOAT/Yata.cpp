#include "GOAT.h"

namespace
{
	bool Effect_Yata(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().opponent().SkipNextDrawPhase();

		return true;
	}
}
void Install_Yata()
{
	CardBuilder builder("Yata-Garasu");
	builder
		.Spirit()
		.UnRevivable()
		.UnSummonableByEffect()
		.DamageInflictedTrigger()
		.Effect({
			.effect = Effect_Yata
			})
		.Build();
}