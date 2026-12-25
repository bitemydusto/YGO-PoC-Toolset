#pragma once

#include "../YGO.h"

namespace YGO::Effect
{
    inline bool Terget_Monster(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Target a @3Monster@0 on the field");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;

                auto zone = Duel::SelectedZone();
                if (zone.isEmpty() || !zone.MonsterZone() || !zone.CanBeTargeted()) return false;
                zone.Target();

                return true;
            }
        }
        return false;
    }
    inline bool Terget_SpellTrap(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Target a @3Spell/Trap@0 on the field");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;

                auto zone = Duel::SelectedZone();
                if (zone.isEmpty() || zone.MonsterZone() || !zone.CanBeTargeted()) return false;
                zone.Target();

                return true;
            }
        }
        return false;
    }
    inline bool Terget_Card(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Target a card on the field");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;

                auto zone = Duel::SelectedZone();
                if (zone.isEmpty() || !zone.CanBeTargeted()) return false;
                zone.Target();

                return true;
            }
        }
        return false;
    }
}