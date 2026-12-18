#include "GOAT.h"

namespace
{
	uint16_t SAKURETSU_ARMOR = 0;

	bool Effect_Sakuretsu(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			self->targetZones()[0].Destroy();
		}

		return true;
	}
	bool Condition_Sakuretsu(EffectContext* self, EffectContext* target)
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
	CardBuilder builder("Sakuretsu Armor", SAKURETSU_ARMOR);
	builder
		.AddTag(CardTag::DESTROY)
		.Effect({
			.effect = Effect_Sakuretsu,
			.condition = Condition_Sakuretsu,
			.target = Target_Sakuretsu
			})
		.Build();
}