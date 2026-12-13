#include "GOAT.h"

namespace
{
	constexpr uint16_t SAKURETSU_ARMOR = 0x803;

	bool Effect_Sakuretsu(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			self->targetZones()[0].Destroy();
		}

		return true;
	}
	bool Condition_Sakuretsu(int& state, EffectContext* self, EffectContext* target)
	{
		return self->responseWindow() == ResponseWindow::ATTACK_DECLARATION &&
			self->sourcePlayer().playerIndex != self->eventZone().getSide() &&
			self->eventZone().CanBeTargeted();
	}
	bool Target_Sakuretsu(int& state, EffectContext* self, EffectContext* target)
	{
		self->eventZone().Target();

		return true;
	}
}

void Install_SakuretsuArmor()
{
	CardBuilder builder;
	builder
		.ID(SAKURETSU_ARMOR)
		.Effect({
			.effect = Effect_Sakuretsu,
			.condition = Condition_Sakuretsu,
			.target = Target_Sakuretsu
			})
		.Build();
}