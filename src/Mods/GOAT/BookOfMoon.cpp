#include "GOAT.h"

namespace
{
	bool Effect_BookOfMoon(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			auto t = self->targetZones()[0];
			auto zone = Duel::getPlayer(t.getSide()).zone(t.getIndex());
			if (!zone.isEmpty() && zone.faceUp() && zone.card().instance() == t.card().instance())
			{
				zone.Set();
			}
		}

		return true;
	}
	bool Condition_BookOfMoon(EffectContext* self, EffectContext* target)
	{
		return Duel::NumberOfCardsOnField([](Zone zone)
			{
				return zone.MonsterZone() && zone.faceUp() && zone.CanBeTargeted();
			}) > 0;
	}
    inline bool Terget_BookOfMoon(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Target a face-up @3Monster@0 on the field");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;

                auto zone = Duel::SelectedZone();
                if (zone.isEmpty() || !zone.MonsterZone() || !zone.faceUp() || !zone.CanBeTargeted()) return false;
                zone.Target();

                return true;
            }
        }
        return false;
    }
}
void Install_BookOfMoon()
{
	CardBuilder builder("Book of Moon");
	builder
		.Effect({
			.effect = Effect_BookOfMoon,
			.condition = Condition_BookOfMoon,
			.target = Terget_BookOfMoon
			})
		.Build();
}