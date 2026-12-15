#include "Gods.h"

namespace
{
    uint16_t RA_SPHERE = 0;
	uint16_t RA_PHOENIX = 0;

	std::vector<ZoneEffect> savedBuffs;
    uint8_t sphereZone = 0;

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
        if (tZone.isEmpty() || !tZone.faceUp()) return true;

        switch (state)
        {
            case 0:
            {
                ZoneEffect effect = ZoneEffect::PermanentEffect(Cards::SLIFER_THE_SKY_DRAGON);
                tZone.AddEffect(effect);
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
			ZoneEffect effect = ZoneEffect::TemporaryEffect(Cards::OBELISK_THE_TORMENTOR);
			self->sourceZone().AddEffect(effect);
        }

        return true;
    }
    bool Condition_Obelisk(EffectContext* self, EffectContext* target)
    {
		return Duel::NumberOfCardsOnField([self](Zone zone)
			{
                return zone.CanBeTributed(self->sourcePlayer()) &&
                    zone.card().instance() != self->sourceCard().instance();
			}) >= 2;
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

				if (!zone.CanBeTributed(self->sourcePlayer()) || zone.card().instance() == self->sourceCard().instance()) return false;
                zone.MarkForTribute();

				obeliskTributes[0].side = zone.getSide();
				obeliskTributes[0].zone = zone.getIndex();
                state++;
            }break;
            case 2:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

                if (!zone.CanBeTributed(self->sourcePlayer()) || zone.card().instance() == self->sourceCard().instance()) return false;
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
            switch (state)
            {
                case 0:
                {
                    self->sourceZone().ToDeck(true);
                    state++;
                }break;
                case 1:
                {
					self->sourcePlayer().deck(0).ChangeID(RA_PHOENIX);
                    self->sourcePlayer().deck(0).SpecialSummon(self->sourcePlayer().playerIndex);
                    return true;
                }
            }
            return false;
        }
        else
        {
            uint16_t atkBuff = raLifePaid;
			auto zone = self->sourceZone();

			ZoneEffect a1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff & 0xff);
			ZoneEffect a2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff >> 8 & 0xff);
			ZoneEffect d1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, 0);
			ZoneEffect d2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, 0);

			zone.AddEffect(a1);
			zone.AddEffect(a2);
			zone.AddEffect(d1);
			zone.AddEffect(d2);
        }
        return true;
    }
    bool Cost_Ra(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                raEffectChoice = 0;

                if (self->sourcePlayer().LP() > 1 && Duel::turnPlayer().playerIndex == self->sourcePlayer().playerIndex)
                {
                    Duel::ShowDialog(
                        "Activate which effect?\n"
                        "\n"
                        "  Transform\n"
                        "  ATK boost (pay LP to 1)\n",
                        DialogMode::OPTION2
                    );
                    state++;
                }
                else
                {
                    state += 2;
                }
            }break;
            case 1:
            {
                raEffectChoice = Duel::DialogResult().OptionIndex;
                state++;
            }break;
            case 2:
            {
                if (raEffectChoice == 1)
                {
                    raLifePaid = self->sourcePlayer().LP() - 1;
                    self->sourcePlayer().PayLP(raLifePaid);
                }
                return true;
            }
        }

        return false;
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
    bool Effect_Ra_Sphere(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
				auto zone = self->sourceZone();
				for (int i = 0; i < zone.effectCount(); i++)
				{
					if (zone.effect(i).sourceID == Cards::THE_WINGED_DRAGON_OF_RA)
					{
						savedBuffs.push_back(zone.effect(i));
					}
				}
                state++;
            }break;
            case 1:
            {
                self->sourceZone().ToDeck(true);
                state++;
            }break;
            case 2:
            {
                sphereZone = self->sourcePlayer().GetFreeMonsterZoneIndex();
                self->sourcePlayer().deck(0).ChangeID(Cards::THE_WINGED_DRAGON_OF_RA);
                self->sourcePlayer().deck(0).SpecialSummon(self->sourcePlayer().playerIndex);
                state++;
            }break;
            case 3:
            {
				auto zone = Duel::getPlayer(self->sourcePlayer().playerIndex).zone(sphereZone);
                for (int i = 0; i < zone.effectCount(); i++)
                {
					if (zone.effect(i).sourceID == Cards::GLORY_OF_THE_KINGS_HAND)
					{
                        zone.RemoveEffect(zone.effect(i));
					}
                }
                for (int i = savedBuffs.size() - 1; i >= 0; i--)
                {
                    zone.AddEffect(savedBuffs[i]);
                }
                savedBuffs.clear();
                
				zone.AddEffect(ZoneEffect::PermanentEffect(Cards::CHANGE_OF_HEART));

                return true;
            }

        }
        return false;
    }
	bool Effect_Ra_Phoenix(int& state, EffectContext* self, EffectContext* target)
	{
        switch (state)
        {
            case 0:
            {
				Duel::ShowDialog("Select a monster to destroy.");
                state++;
            }break;
            case 1:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

                if (zone.isEmpty() || !zone.MonsterZone()) return false;
				zone.Destroy();

				return true;
            }
        }
        return false;
	}
    bool Condition_Ra_Phoenix(EffectContext* self, EffectContext* target)
    {
		return self->sourcePlayer().LP() > 1000;
    }
    bool Cost_Ra_Phoenix(int& state, EffectContext* self, EffectContext* target)
    {
		self->sourcePlayer().PayLP(1000);
        return true;
    }
    bool God_SummonCondition(uint8_t side)
    {
		auto player = Duel::getPlayer(side);
        auto opponent = player.opponent();
        
		if (!player.CanSummon()) return false;
        int pTributes = player.NumberOfCardsOnField([](Zone zone)
            {
                return zone.CanBeUsedForTributeSummon(Duel::turnPlayer());
            });
		int oTributes = opponent.NumberOfCardsOnField([](Zone zone)
			{
				return zone.CanBeUsedForTributeSummon(Duel::turnPlayer());
			});
		if (pTributes + oTributes < 3) return false;
        if (pTributes == 0 && !player.HasFreeMonsterZone()) return false;

        return true;
    }
    bool Sphere_SummonCondition(uint8_t side)
    {
		auto player = Duel::getPlayer(side);
        return 
            player.CanSummon() &&
			player.opponent().NumberOfCardsOnField([player](Zone zone)
                { 
                    return zone.MonsterZone() && !zone.isEmpty(); 
                }) >= 3;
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
                if (Duel::DialogResult().Answer == Answer::No) return true;
                state++;
            }break;
            case 2:
            case 3:
            case 4:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

				if (!zone.CanBeUsedForTributeSummon(Duel::turnPlayer())) return false;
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

					uint16_t atkBuff = (tributes[0].atk + tributes[1].atk + tributes[2].atk);
                    uint16_t defBuff = (tributes[0].def + tributes[1].def + tributes[2].def);

                    ZoneEffect a1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff & 0xff);
                    ZoneEffect a2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff >> 8 & 0xff);
                    ZoneEffect d1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff & 0xff);
                    ZoneEffect d2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff >> 8 & 0xff);

					zone.AddEffect(a1);
					zone.AddEffect(a2);
					zone.AddEffect(d1);
					zone.AddEffect(d2);
                }
                return true;
            }
        }
        return false;
    }
	bool Sphere_Summon(int& state)
	{
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("You must tribute @33@0 monsters on your opponent's field to summon this monster. Do you wish to @2Summon@0?", DialogMode::YESNO);
                state++;
            }break;
            case 1:
            {
                if (Duel::DialogResult().Answer == Answer::No) return true;
                state++;
            }break;
            case 2:
            case 3:
            case 4:
            {
                if (!Duel::FieldSelectionConfirmed()) return false;
                auto zone = Duel::SelectedZone();

                if (zone.getSide() == Duel::turnPlayer().playerIndex || !zone.MonsterZone() || zone.isEmpty()) return false;
                if (state == 3 && zone.getIndex() == tributes[0].zone && zone.getSide() == tributes[0].side) return false;
                if (state == 4 && ((zone.getIndex() == tributes[0].zone && zone.getSide() == tributes[0].side) || (zone.getIndex() == tributes[1].zone && zone.getSide() == tributes[1].side))) return false;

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
                Duel::turnPlayer().UsedHandCard().ChangeID(RA_SPHERE);
                Duel::turnPlayer().UsedHandCard().SpecialSummon(Duel::turnPlayer().playerIndex, Position::Defense);
                Duel::turnPlayer().SetNormalSummonedThisTurn(true);

                state++;
            }break;
            case 7:
            {
                auto zone = Duel::LastMonsterSummoned();

                uint16_t atkBuff = (tributes[0].atk + tributes[1].atk + tributes[2].atk);
                uint16_t defBuff = (tributes[0].def + tributes[1].def + tributes[2].def);

                ZoneEffect a1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff & 0xff);
                ZoneEffect a2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, atkBuff >> 8 & 0xff);
                ZoneEffect d1 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff & 0xff);
                ZoneEffect d2 = ZoneEffect::PermanentEffect(Cards::THE_WINGED_DRAGON_OF_RA, defBuff >> 8 & 0xff);

                zone.AddEffect(a1);
                zone.AddEffect(a2);
                zone.AddEffect(d1);
                zone.AddEffect(d2);

                return true;
            }

        }
        return false;
    }
    bool Protection(Zone zone, Location& location, bool& destroy, bool& banish, uint16_t sourceID)
    {
		uint16_t id = zone.card().id();
		if (id == Cards::SLIFER_THE_SKY_DRAGON || id == Cards::OBELISK_THE_TORMENTOR || id == Cards::THE_WINGED_DRAGON_OF_RA)
		{
			if (Card::cardType(sourceID) == CardType::Trap || Card::cardType(sourceID) == CardType::Spell)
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
					zone.card().id() == Cards::THE_WINGED_DRAGON_OF_RA ||
                    zone.card().id() == RA_PHOENIX ||
                    zone.card().id() == RA_SPHERE))
				{
					if (zone.card().id() == RA_PHOENIX)
					{
                        zone.card().FlashPortrait();
                        zone.ToGrave();
                        continue;
                    }
					if (zone.card().id() == RA_SPHERE)
					{
						for (int k = zone.effectCount() - 1; k >= 0; k--)
						{
							if (zone.effect(k).sourceID == Cards::CHANGE_OF_HEART)
							{
								zone.RemoveEffect(zone.effect(k));
							}
						}
						continue;
					}
                    for (int k = 0; k < zone.effectCount(); k++)
                    {
						auto effect = zone.effect(k);
                        if (effect.type == ZoneEffectType::Temporary)
                        {
							if (effect.sourceID == Cards::GLORY_OF_THE_KINGS_HAND)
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
    void OnSpecialSummon(Zone zone)
    {
		auto id = zone.card().id();
		if (id == Cards::SLIFER_THE_SKY_DRAGON || id == Cards::OBELISK_THE_TORMENTOR || id == Cards::THE_WINGED_DRAGON_OF_RA)
		{
			ZoneEffect effect = ZoneEffect::TemporaryEffect(Cards::GLORY_OF_THE_KINGS_HAND, 2);
			zone.AddEffect(effect);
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
			if (effect.type == ZoneEffectType::Temporary)
			{
				if (effect.sourceID == Cards::OBELISK_THE_TORMENTOR)
				{
					atk = 9999999 - 4000;
					return;
				}
			}
		}
    }
    void RaBuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
        std::vector<uint8_t> values;

        uint32_t atkTotal = 0, defTotal = 0;
        for (int i = 0; i < zone.effectCount(); i++)
        {
            auto effect = zone.effect(i);
            if (effect.type == ZoneEffectType::Permanent)
            {
                if (effect.sourceID == Cards::THE_WINGED_DRAGON_OF_RA)
                {
                    values.push_back(effect.param);
                }
            }
        }
        for (int i = 0; i < values.size(); i += 2)
        {
            if (i % 4 < 2)
            {
                atkTotal += uint16_t(values[i + 1] << 8 | values[i]);
            }
            else
            {
				defTotal += uint16_t(values[i + 1] << 8 | values[i]);
            }
        }
		atk += atkTotal;
		def += defTotal;
    }
    void BattlePhoneixSphere()
    {
		auto battleResult = Duel::BattleResult();
        for (int i = 0; i < 2; i++)
        {
            auto id = battleResult.side(i).zone().card().id();
            if (id == RA_PHOENIX || id == RA_SPHERE)
            {
                battleResult.side(i).setDamage(0);
				battleResult.side(i).setDestroyed(false);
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
    Event::OnCardLeavingField(Protection);
	Event::AfterDamageCalculation(BattlePhoneixSphere);

    CardBuilder slifer;
    slifer
        .ID(Cards::SLIFER_THE_SKY_DRAGON)
        .UnTargetable()
        .LimitStatus(CardLimit::Limited)
        .CustomNormalSummon(God_SummonCondition, TripleNormalSummon)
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
        .CustomNormalSummon(God_SummonCondition, TripleNormalSummon)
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
        .SpellSpeed(SpellSpeed::Quick)
        .CustomNormalSummon(God_SummonCondition, TripleNormalSummon)
		.CustomSpecialSummon(Sphere_SummonCondition, Sphere_Summon)
		.StatModifier(RaBuff)
		.CustomSpecialSummonTrigger(OnSpecialSummon)
        .Effect({
			.effect = Effect_Ra,
			.cost = Cost_Ra,
			.target = Target_Ra
            })
        .Build();

    CardBuilder raPhoenix("The Winged Dragon of Ra - Phoenix Mode", RA_PHOENIX);
    raPhoenix
        .UnTargetable()
        .LimitStatus(CardLimit::Forbidden)
        .Activatable()
		.SpellSpeed(SpellSpeed::Quick)
        .Effect({
			.effect = Effect_Ra_Phoenix,
			.condition = Condition_Ra_Phoenix,
			.cost = Cost_Ra_Phoenix
            })
        .Build();


	CardBuilder raSphere("The Winged Dragon of Ra - Sphere Mode", RA_SPHERE);
	raSphere
		.UnTargetable()
		.LimitStatus(CardLimit::Forbidden)
		.Activatable()
        .Effect({
			.effect = Effect_Ra_Sphere
            })
		.Build();
}