#include "GOAT.h"

namespace
{
    constexpr uint16_t BREAKER = Shared::Cards::RHAIMUNDOS_OF_THE_RED_SWORD;

    bool Effect_Breaker(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->responseWindow() != ResponseWindow::NORMAL_SUMMON)
        {
            if (self->targetZones().size() != 0)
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
			if (self->sourceZone().GetCustomCounter("spell") == 0) return false;
            int st = Duel::NumberOfCardsOnField([](Card card)
                {
					auto type = card.cardType();
					return type == CardType::Spell || type == CardType::Trap;
                });
            return st > 0;
		}

		return self->eventZone().card().instance() == self->sourceCard().instance();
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

                auto zone = Duel::SelectedZone();
                if (zone.card().cardType() != CardType::Spell && zone.card().cardType() != CardType::Trap) return false;
                zone.Target();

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
