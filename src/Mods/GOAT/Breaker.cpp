#include "GOAT.h"

namespace
{
    constexpr uint16_t BREAKER = Shared::Cards::RHAIMUNDOS_OF_THE_RED_SWORD;

    bool Effect_Breaker(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->responseWindow() != ResponseWindow::NORMAL_SUMMON)
        {
            if (self->targetCount() != 0)
            {
                self->targetZones()[0].Destroy();
            }
        }
        else
        {
            self->sourceZone().AddCustomCounter("spell");
        }
        return true;
    }

    bool Condition_Breaker(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->responseWindow() != ResponseWindow::NORMAL_SUMMON)
        {
			return self->sourceZone().GetCustomCounter("spell") > 0;
        }

        return self->sourceCard().instance() == self->eventZone().card().instance();
    }
    bool Cost_Breaker(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->responseWindow() != ResponseWindow::NORMAL_SUMMON)
        {
			self->sourceZone().RemoveCustomCounter("spell");
        }

        return true;
    }
    bool Target_Breaker(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->responseWindow() == ResponseWindow::NORMAL_SUMMON) return true;

        switch (state)
        {
            case 0:
            {
				Duel::ShowDialog("Select a Spell/Trap to destroy", DialogMode::OK);
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;

				Duel::SelectedZone().Target();

                state = 0;
				return true;
            }
        }
        return false;
    }
	void AttackBuff(Zone zone, uint32_t& atk, uint32_t& def)
	{
		int count = zone.GetCustomCounter("spell");
		atk += 300 * count;
	}
}

void Install_Breaker()
{
    CardBuilder builder;
    builder
		.ID(BREAKER)
        .Activatable()
        .NormalSummonTrigger()
		.StatModifier(AttackBuff)
        .Effect({
            .effect = Effect_Breaker,
            .condition = Condition_Breaker,
            .cost = Cost_Breaker,
            .target = Target_Breaker
            })
        .Build();
}
