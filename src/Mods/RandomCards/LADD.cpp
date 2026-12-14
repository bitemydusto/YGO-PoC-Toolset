#include "RandomCards.h"

namespace
{
	constexpr uint16_t LADD = Cards::ARMA_KNIGHT;

    bool Effect_LADD(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->sourceCard().getLocation() == Location::GRAVE)
        {
            switch (state)
            {
                case 0:
                {
                    self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
                        {
                            zone.Mark();
                            return true;
                        });
					Duel::SendMarkedZones(Location::GRAVE, true);
                    state++;
                }break;
                case 1:
                {
                    if (self->targets().size() > 0 && self->targets()[0].getLocation() == Location::GRAVE)
                    {
						self->targets()[0].SpecialSummon(self->sourcePlayer().playerIndex);
                    }
                    return true;
                }
            }
        }
        else
        {
            target->NegateActivation(false);
            ZoneEffect effect = ZoneEffect::PermanentEffect(LADD);
			self->sourceZone().AddEffect(effect);
            return true;
        }
        return false;
    }
    bool Condition_LADD(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->sourceCard().getLocation() == Location::GRAVE)
        {
            if (!self->sourcePlayer().CanSummon() || !self->sourcePlayer().HasFreeMonsterZone()) return false;
			return self->sourcePlayer().NumberOfCardsInLocation(Location::GRAVE, [](Card card)
				{
					return card.IsMonster() && card.CanBeRevived() && card.CanBeSummonedByEffect();
				}) > 0;
        }
        if (!target) return false;

		auto tCard = target->sourceCard();

		if (!tCard.IsMonster() && target->activationType() != 0) return false;
        if (tCard.spellSpeed() > SpellSpeed::Quick) return false;
        if (tCard.id() == LADD || tCard.id() == Cards::SPIRITUALISM) return false;

		auto zone = self->sourceZone();

        if (zone.currentATK() < 500 || zone.currentDEF() < 500) return false;

		zone.card().FlashPortrait();
        return true;
    }
    bool Target_LADD(int& state, EffectContext* self, EffectContext* target)
    {
        if (self->sourceCard().getLocation() != Location::GRAVE) return true;

		auto player = self->sourcePlayer(); 
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Select a @2Monster@0 from your Graveyard to @3Special Summon@0.");
                state++;
            }break;
            case 1:
            {
                player.OpenSelectionMenu(1, Location::GRAVE, [self](std::vector<Card>& list)
                    {
                        auto player = self->sourcePlayer();
                        for (uint8_t i = 0; i < player.cardsInGrave(); i++)
                        {
                            auto card = player.grave(i);
                            if (card.IsMonster() && card.CanBeRevived() && card.CanBeSummonedByEffect()) list.push_back(card);
                        }
                    });
                state++;
            }break;
            case 2:
            {
                if (Duel::SelectedCards().empty()) return false;
                Duel::SelectedCards()[0].Target();
                return true;
            }
        }
        return false;
    }
	void Debuff(Zone zone, uint32_t& atk, uint32_t& def)
    {
		int n = 0;
		for (int i = 0; i < zone.effectCount(); i++)
		{
			auto effect = zone.effect(i);
			if (effect.type == ZoneEffectType::Permanent)
			{
				if (effect.sourceID == LADD)
				{
					n++;
				}
			}
		}
		atk -= 500 * n;
		def -= 500 * n;

    }
    void EffectActivated(EffectContext* target, uint8_t respondingSide)
    {
        for (uint8_t i = 0; i < 5; i++)
        {
			auto zone = Duel::getPlayer(respondingSide).zone(i);
            if (!zone.isEmpty() && zone.faceUp() && zone.card().id() == LADD)
            {
				target->Chain(zone.card());
            }
        }
    }
}

void Install_LADD()
{
	Event::OnEffectActivated(EffectActivated);

	CardBuilder builder;
    builder
		.ID(LADD)
		.UnRevivable()
		.UnSummonableByEffect()
		.StatModifier(Debuff)
        .SentToGraveTrigger()
		.SpellSpeed(SpellSpeed::Quick)
		.Effect({
			.effect = Effect_LADD,
			.condition = Condition_LADD,
			.target = Target_LADD
			})
		.Build();
}