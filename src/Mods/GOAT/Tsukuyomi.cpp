#include "GOAT.h"

namespace
{
    uint16_t TSUKUYOMI = 0;

    bool Effect_TSUKUYOMI(int& state, EffectContext* self, EffectContext* target)
    {
        if (!self->sourcePlayer().CanSetMonsters()) return true;
        if (self->targetZones().size() > 0)
        {
            self->targetZones()[0].Set();
        }
        return true;
    }
    bool Target_TSUKUYOMI(int& state, EffectContext* self, EffectContext* target)
    {
		switch (state)
		{
		    case 0:
		    {
			    Duel::ShowDialog("Select a face-up monster on the field", DialogMode::OK);
			    state++;
		    }break;
		    case 1:
		    {
			    if (!Duel::FieldSelectionConfirmed()) return false;

                auto zone = Duel::SelectedZone();
                if (!zone.faceUp() || !zone.card().IsMonster() || !zone.CanBeTargeted()) return false;
                zone.Target();

                state = 0;
                return true;
		    }
		}
        return false;
    }

}
void Install_Tsukuyomi()
{
    CardBuilder builder("Tsukuyomi", TSUKUYOMI);
    builder
        .NormalSummonTrigger()
        .Flip()
        .UnRevivable()
        .Spirit()
		.Effect({
			.effect = Effect_TSUKUYOMI,
			.target = Target_TSUKUYOMI
			})
        .Build();
}