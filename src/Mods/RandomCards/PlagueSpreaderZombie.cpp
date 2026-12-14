#include "RandomCards.h"

namespace
{
	constexpr uint16_t PLAGUESPREADER_ZOMBIE = Cards::ALINSECTION;

	uint8_t summonZone = 0;

	bool Effect_PZ(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();

		switch (state)
		{
			case 0:
			{
				if (!player.CanSummon()) return true;
				if (!player.HasFreeMonsterZone()) return true;
				if (self->sourceCard().getLocation() != Location::GRAVE) return true;

				summonZone = player.GetFreeMonsterZoneIndex();

				auto inst = self->sourceCard().instance();
				player.NumberOfCardsInLocation(Location::GRAVE, [inst, player](Card card)
					{
						if (card.instance() == inst) card.SpecialSummon(player.playerIndex);
						return true;
					});
				state++;
			}break;
			case 1:
			{
				ZoneEffect effect = ZoneEffect::PermanentEffect(PLAGUESPREADER_ZOMBIE);
				player.zone(summonZone).AddEffect(effect);

				return true;
			}
		}
		return false;
	}
	bool Condition_PZ(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();

		return
			player.CanSummon() &&
			player.HasFreeMonsterZone() &&
			player.cardsInHand() > 0;
	}
	bool Cost_PZ(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select @31@0 card from your hand to place on top of your Deck.");
				state++;
			}break;
			case 1:
			{
				if (!Duel::HandSelectionConfirmed()) return false;
				auto card = Duel::SelectedHandCard();

				card.MoveToDeck(true);
				return true;
			}
		}

		return false;
	}
	bool PZ_FieldLeave(Zone zone, Location& destination, bool& destroy, bool& banish, uint16_t sourceCardID)
	{
		if (!zone.isEmpty() && zone.card().id() == PLAGUESPREADER_ZOMBIE)
		{
			for (int i = 0; i < zone.effectCount(); i++)
			{
				auto effect = zone.effect(i);
				if (effect.type == ZoneEffectType::Permanent)
				{
					if (effect.sourceID == PLAGUESPREADER_ZOMBIE)
					{
						banish = true;
					}
				}
			}
		}
		return false;
	}
	void PZ_BanishOnDeath()
	{
		auto battleResult = Duel::BattleResult();
		for (size_t side = 0; side < 2; side++)
		{
			auto zone = battleResult.side(side).zone();
			if (battleResult.side(side).isDestroyed() && zone.card().id() == PLAGUESPREADER_ZOMBIE)
			{
				for (int i = 0; i < zone.effectCount(); i++)
				{
					auto effect = zone.effect(i);
					if (effect.type == ZoneEffectType::Permanent)
					{
						if (effect.sourceID == PLAGUESPREADER_ZOMBIE)
						{
							zone.Banish();
							return;
						}
					}
				}
			}
		}
	}
}

void Install_PlagueSpreaderZombie()
{
	Event::OnCardLeavingField(PZ_FieldLeave);
	Event::AfterDamageCalculation(PZ_BanishOnDeath);

	CardBuilder builder;
	builder
		.ID(PLAGUESPREADER_ZOMBIE)
		.ActivatableGrave()
		.Tuner()
		.Effect({
			.effect = Effect_PZ,
			.condition = Condition_PZ,
			.cost = Cost_PZ
			})
		.Build();
}