#include "GOAT.h"

namespace
{
	uint16_t DD_WARRIOR_LADY = 0xffff;

	bool Effect_DDWarriorLady(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->eventZone().isEmpty() || self->sourceZone().isEmpty()) return true;

		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Use the effect of D.D. Warrior Lady?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (Duel::DialogResult().Answer == Answer::No) return true;
				state++;
			}break;
			case 2:
			{
				self->eventZone().Banish();
				self->sourceZone().Banish();
				return true;
			}
		}

		return false;
	}

	void AfterDamageCalc()
	{
		auto battleResult = Duel::BattleResult();
		if (battleResult.isDirectAttack()) return;

		for (int i = 0; i < 2; i++)
		{
			auto zone = battleResult.side(i).zone();
			if (zone.card().id() == DD_WARRIOR_LADY)
			{
				if (!Duel::IsOnline() || Duel::getLocalPlayer().playerIndex == zone.getSide())
				{
					auto oppZone = battleResult.side(i ^ 1).zone();
					zone.card().InvokeEffect((void*)&oppZone);
				}
			}
		}
	}
}
void Install_DDWarriorLady()
{
	CardBuilder builder("D.D. Warrior Lady", DD_WARRIOR_LADY);
	if (!builder
		.Effect({
			.effect = Effect_DDWarriorLady,
			})
		.Build()) return;

	Event::AfterDamageCalculation(AfterDamageCalc);
}