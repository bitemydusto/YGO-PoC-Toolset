#include "Gods.h"

namespace
{
    uint8_t raEffectChoice = 0;
    uint8_t obeliskEffectChoice = 0;
    uint32_t raLifePaid = 0;

    struct Tribute
    {
        uint8_t side;
        uint8_t zone;
        int atk;
        int def;
    };
    Tribute tributes[3];
	Tribute obeliskTributes[2];

    bool Effect_Slifer(int& state, EffectContext* self, EffectContext* target)
    {
        auto tZone = self->eventZone();
        if (!tZone.faceUp()) return true;

        switch (state)
        {
            case 0:
            {
                PermanentEffect effect(Cards::SLIFER_THE_SKY_DRAGON);
                tZone.AddEffect(&effect);
                state++;
            }break;
            case 1:
            {
                if (tZone.currentATK() == 0)
                {
                    tZone.Destroy();
                }
                return true;
            }
        }
        return false;
    }
    bool Effect_Obelisk(int& state, EffectContext* self, EffectContext* target)
    {
        if (obeliskEffectChoice == 0)
        {
			self->sourcePlayer().opponent().NumberOfCardsOnField([](Zone zone)
				{
                    if (zone.MonsterZone()) zone.Mark();
                    return true;
				});
			Duel::SendMarkedZones(Shared::Types::Location::GRAVE, true);
        }
        else
        {
			TemporaryEffect effect(Cards::OBELISK_THE_TORMENTOR);
			self->sourceZone().AddEffect(&effect);
        }

        return true;
    }
    bool Condition_Obelisk(int& state, EffectContext* self, EffectContext* target)
    {
		return self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
			{
                return zone.MonsterZone();
			}) >= 3;
    }
    bool Cost_Obelisk(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                obeliskEffectChoice = 1;
                Duel::ShowDialog("Select @32@0 monsters to Tribute.");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || !zone.MonsterZone() || zone.getSide() != self->sourceZone().getSide() || zone.getIndex() == self->sourceZone().getIndex()) return false;
                zone.MarkForTribute();

				obeliskTributes[0].side = zone.getSide();
				obeliskTributes[0].zone = zone.getIndex();
                state++;
            }break;
            case 2:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

                if (zone.isEmpty() || !zone.MonsterZone() || zone.getSide() != self->sourceZone().getSide() || zone.getIndex() == self->sourceZone().getIndex()) return false;
				if (zone.getIndex() == obeliskTributes[0].zone && zone.getSide() == obeliskTributes[0].side) return false;
                zone.MarkForTribute();

				obeliskTributes[1].side = zone.getSide();
				obeliskTributes[1].zone = zone.getIndex();
                state++;
            }break;
            case 3:
            {
				Duel::getPlayer(obeliskTributes[0].side).zone(obeliskTributes[0].zone).Tribute();
				Duel::getPlayer(obeliskTributes[1].side).zone(obeliskTributes[1].zone).Tribute();

                state++;
            }break;
            case 4:
            {
                if (self->sourcePlayer().opponent().NumberOfCardsOnField([](Zone zone) { return zone.MonsterZone(); }) > 0)
                {
                    Duel::ShowDialog(
                        "Activate which effect?\n"
                        "\n"
                        "  Destroy\n"
                        "  Gain ATK\n",
                        DialogMode::OPTION2
                    );
                    state++;
                }
                else return true;
            }break;
            case 5:
            {
                if (!Duel::DialogConfirmed()) return false;
                obeliskEffectChoice = Duel::DialogResult().OptionIndex;

                return true;
            }
        }

        return false;
    }
    bool Effect_Ra(int& state, EffectContext* self, EffectContext* target)
    {
        if (raEffectChoice == 0)
        {
			if (self->targetZones().size() != 0)
			{
				self->targetZones()[0].Destroy();
			}
        }
        else
        {
            uint32_t atkBuff = raLifePaid / 50;
			uint32_t remained = raLifePaid % 50;
			auto zone = self->sourceZone();

            // Pack buffs in pairs
            while (atkBuff >= 255)
            {
                if (atkBuff >= 255)
                {
                    atkBuff -= 255;
                    CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 255);
                    zone.AddEffect(&effect);
                }
                else
                {
                    CounterEffect effectDef(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff);
                    zone.AddEffect(&effectDef);
                    atkBuff = 0;
                }
                CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 0);
                zone.AddEffect(&effect);
            }
            if (atkBuff > 0)
            {
                CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff);
                zone.AddEffect(&effect);

                CounterEffect effectDef(Cards::THE_WINGED_DRAGON_OF_RA, 0);
                zone.AddEffect(&effectDef);
            }
			if (remained > 0)
			{
				CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, remained);
				zone.AddEffect(&effect);
				CounterEffect effectDef(Cards::THE_WINGED_DRAGON_OF_RA, 0);
				zone.AddEffect(&effectDef);
			}

        }
        return true;
    }
    bool Condition_Ra(int& state, EffectContext* self, EffectContext* target)
    {
		return 
            self->sourcePlayer().LP() > 1 || 
            (Duel::NumberOfCardsOnField([](Zone zone) { return zone.MonsterZone() && zone.CanBeTargeted(); }) > 0) && (self->sourcePlayer().LP() > 1000);
    }
    bool Target_Ra(int& state, EffectContext* self, EffectContext* target)
    {
        if (raEffectChoice == 0)
        {
            switch (state)
            {
                case 0:
                {
                    Duel::ShowDialog("Select a monster to destroy");
                    state++;
                }break;
                case 1:
                {
                    if (!Duel::FieldSelectionConfirmed()) return false;

                    auto zone = Duel::SelectedZone();
                    if (!zone.MonsterZone() || !zone.CanBeTargeted()) return false;
                    zone.Target();

                    return true;
                }
            }
            return false;

        }
        else
        {
            return true;
        }
    }
    bool Cost_Ra(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                raEffectChoice = 0;

                if (Duel::NumberOfCardsOnField([](Zone zone) { return zone.MonsterZone() && zone.CanBeTargeted(); }) > 0 && self->sourcePlayer().LP() > 1000)
                {
                    Duel::ShowDialog(
                        "Activate which effect?\n"
                        "\n"
                        "  Destroy (pay 1000 LP)\n"
                        "  ATK boost (pay LP to 1)\n",
                        DialogMode::OPTION2
                    );
                    state++;
                }
                else state += 2;
            }break;
            case 1:
            {
                if (!Duel::DialogConfirmed()) return false;
                raEffectChoice = Duel::DialogResult().OptionIndex;

                if (raEffectChoice == 0)
                {
					self->sourcePlayer().PayLP(1000);
                    return true;
                }
                else
                {
                cost_2:
                    raLifePaid = self->sourcePlayer().LP() - 1;
                    self->sourcePlayer().PayLP(raLifePaid);
                    return true;
                }
            }
            case 2:
            {
				goto cost_2;
            }
        }

        return false;
    }
    bool SummonCondition(uint8_t side)
    {
		auto player = Duel::getPlayer(side);
        auto opponent = player.opponent();
        
		if (!player.CanSummon()) return false;
        int pTributes = player.NumberOfCardsOnField([](Zone zone)
        {
            return zone.MonsterZone() && zone.CanBeTributed(Duel::turnPlayer());
        });
		int oTributes = opponent.NumberOfCardsOnField([](Zone zone)
			{
				return zone.MonsterZone() && zone.CanBeTributed(Duel::turnPlayer());
			});
		if (pTributes + oTributes < 3) return false;
        if (pTributes == 0 && !player.HasFreeMonsterZone()) return false;

        return true;
    }
    bool TripleNormalSummon(int& state)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("You must tribute @33@0 monsters to summon this monster. Do you wish to @2Summon@0?", DialogMode::YESNO);
                state++;
            }break;
			case 1:
            {
                if (!Duel::DialogConfirmed()) return false;
                if (Duel::DialogResult().Answer == Answer::No) return true;
                state++;
            }break;
            case 2:
            case 3:
            case 4:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || !zone.MonsterZone() || !zone.CanBeTributed(Duel::turnPlayer())) return false;
				if (state == 3 && zone.getIndex() == tributes[0].zone && zone.getSide() == tributes[0].side) return false;
				if (state == 4 && ((zone.getIndex() == tributes[0].zone && zone.getSide() == tributes[0].side) || (zone.getIndex() == tributes[1].zone && zone.getSide() == tributes[1].side))) return false;
				if (state == 4 && zone.getSide() != Duel::turnPlayer().playerIndex && !Duel::turnPlayer().HasFreeMonsterZone()) return false;

				tributes[state - 2].zone = zone.getIndex();
				tributes[state - 2].side = zone.getSide();
				tributes[state - 2].atk = zone.currentATK();
				tributes[state - 2].def = zone.currentDEF();

                zone.MarkForTribute();

				state++;
			}break;
			case 5:
			{
				for (int i = 0; i < 3; i++)
				{
					auto zone = Duel::getPlayer(tributes[i].side).zone(tributes[i].zone);
					zone.Tribute();
				}
                state++;
            }break;
            case 6:
            {
                Duel::turnPlayer().UsedHandCard().NormalSummon();
                state++;
            }break;
            case 7:
            {
                if (Duel::LastMonsterSummoned().card().id() == Cards::THE_WINGED_DRAGON_OF_RA)
                {
					auto zone = Duel::LastMonsterSummoned();

					uint32_t atkBuff = (tributes[0].atk + tributes[1].atk + tributes[2].atk) / 50;
					uint32_t defBuff = (tributes[0].def + tributes[1].def + tributes[2].def) / 50;

                    // Pack buffs in pairs
                    while (atkBuff >= 255 || defBuff >= 255)
                    {
                        if (atkBuff >= 255)
                        {
							atkBuff -= 255;
                            CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 255);
                            zone.AddEffect(&effect);
                        }
                        else
                        {
                            CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff);
                            zone.AddEffect(&effect);
							atkBuff = 0;
                        }
                        if (defBuff >= 255)
                        {
							defBuff -= 255;
							CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 255);
							zone.AddEffect(&effect);

						}
                        else
                        {
                            CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff);
                            zone.AddEffect(&effect);
							defBuff = 0;
                        }
                    }
					if (atkBuff > 0 || defBuff > 0)
					{
						if (atkBuff > 0)
						{
                            CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff);
                            zone.AddEffect(&effect);
                        }
                        else
                        {
							CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 0);
							zone.AddEffect(&effect);
                        }
						if (defBuff > 0)
						{
							CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff);
							zone.AddEffect(&effect);
						}
                        else
                        {
							CounterEffect effect(Cards::THE_WINGED_DRAGON_OF_RA, 0);
                            zone.AddEffect(&effect);
                        }
					}
                }
                return true;
            }
        }
        return false;
    }
    bool TrapProtection(Zone zone, Location& location, bool& destroy, uint16_t sourceID)
    {
		uint16_t id = zone.card().id();
		if (id == Cards::SLIFER_THE_SKY_DRAGON || id == Cards::OBELISK_THE_TORMENTOR || id == Cards::THE_WINGED_DRAGON_OF_RA)
		{
			if (Card::cardType(sourceID) == CardType::Trap)
            {
                return true;
            }
		}
        return false;
    }
    void EndPhase()
    {
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                auto zone = Duel::getPlayer(i).zone(j);
				if (!zone.isEmpty() && (
                    zone.card().id() == Cards::SLIFER_THE_SKY_DRAGON ||
					zone.card().id() == Cards::OBELISK_THE_TORMENTOR ||
					zone.card().id() == Cards::THE_WINGED_DRAGON_OF_RA))
				{
                    for (int k = 0; k < zone.effectCount(); k++)
                    {
						auto effect = zone.effect(k);
                        if (auto e = dynamic_cast<TemporaryEffect*>(effect.get()))
                        {
							if (e->sourceID() == Cards::GLORY_OF_THE_KINGS_HAND)
							{
								zone.card().FlashPortrait();
								zone.Destroy();
								break;
							}
                        }
                    }
				}
            }
        }
    }
    void OnSummon(Zone zone)
    {
        if (!zone.isEmpty() && zone.faceUp())
        {
			for (int i = 0; i < 2; i++)
			{
				for (int j = 0; j < 5; j++)
				{
					auto z = Duel::getPlayer(i).zone(j);
					if (!z.isEmpty() && z.faceUp() && z.getSide() != zone.getSide() && z.card().id() == Cards::SLIFER_THE_SKY_DRAGON)
					{
                        z.card().InvokeEffect(&zone);
					}
				}
			}
        }
    }
    void OnSpecialSummon(Zone zone)
    {
		auto id = zone.card().id();
		if (id == Cards::SLIFER_THE_SKY_DRAGON || id == Cards::OBELISK_THE_TORMENTOR || id == Cards::THE_WINGED_DRAGON_OF_RA)
		{
			TemporaryEffect effect(Cards::GLORY_OF_THE_KINGS_HAND, 2);
			zone.AddEffect(&effect);
		}
    }
    void SliferBuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
        int n = Duel::getPlayer(zone.getSide()).cardsInHand();

		atk = n * 1000;
		def = n * 1000;
    }
    void SliferDebuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
		atk -= 2000;
    }
    void ObeliskBuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
		for (int i = 0; i < zone.effectCount(); i++)
		{
			auto effect = zone.effect(i);
			if (auto e = dynamic_cast<TemporaryEffect*>(effect.get()))
			{
				if (e->sourceID() == Cards::OBELISK_THE_TORMENTOR)
				{
					atk = 9999999 - 4000;
					return;
				}
			}
		}
    }
    void RaBuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
		std::vector<CounterEffect*> buffs;
        for (int i = 0; i < zone.effectCount(); i++)
        {
            auto effect = zone.effect(i);
            if (auto e = dynamic_cast<CounterEffect*>(effect.get()))
            {
                if (e->sourceID() == Cards::THE_WINGED_DRAGON_OF_RA)
                {
                    buffs.push_back(e);
                }
            }
        }
		for (int i = 0; i < buffs.size(); i++)
		{
			if (i % 2 == 0)
			{
				atk += buffs[i]->count() * 50;
			}
			else
			{
				def += buffs[i]->count() * 50;
			}
		}
    }
}
void Start()
{
    // Ignore divine checks
    // ATK
    Patch::PatchBytes(0x004027D0, "\xEB\x0B", 2);
    // DEF
    Patch::PatchBytes(0x00402820, "\xEB\x0B", 2);
    // LVL
    Patch::PatchBytes(0x004026e0, "\xEB\x0B", 2);
    // SubType
    Patch::PatchBytes(0x00402758, "\x90\x90", 2);
    Patch::PatchBytes(0x0040275a, "\xEB\x0D", 2);

    Event::OnSummon(OnSummon);
	Event::OnPhase(Phase::EndPhase, EndPhase);
    Event::OnCardLeavingField(TrapProtection);

    CardBuilder slifer;
    slifer
        .ID(Cards::SLIFER_THE_SKY_DRAGON)
        .UnTargetable()
        .LimitStatus(CardLimit::Limited)
        .CustomNormalSummon(SummonCondition, TripleNormalSummon)
        .StatModifier(SliferBuff)
        .EffectStatModifier(SliferDebuff)
		.CustomSpecialSummonTrigger(OnSpecialSummon)
        .Effect({
			.effect = Effect_Slifer
            })
        .Build();

    CardBuilder obelisk;
    obelisk
        .ID(Cards::OBELISK_THE_TORMENTOR)
        .UnTargetable()
        .LimitStatus(CardLimit::Limited)
        .Activatable()
        .CustomNormalSummon(SummonCondition, TripleNormalSummon)
		.StatModifier(ObeliskBuff)
		.CustomSpecialSummonTrigger(OnSpecialSummon)
		.Effect({
			.effect = Effect_Obelisk,
			.condition = Condition_Obelisk,
			.cost = Cost_Obelisk
			})
        .Build();

    CardBuilder ra;
    ra
        .ID(Cards::THE_WINGED_DRAGON_OF_RA)
        .UnTargetable()
        .LimitStatus(CardLimit::Limited)
        .Activatable()
        .CustomNormalSummon(SummonCondition, TripleNormalSummon)
		.StatModifier(RaBuff)
		.CustomSpecialSummonTrigger(OnSpecialSummon)
        .Effect({
			.effect = Effect_Ra,
			.condition = Condition_Ra,
			.cost = Cost_Ra,
			.target = Target_Ra
            })
        .Build();
}