#include "RandomCards.h"

namespace
{
	constexpr uint16_t STARDUST_DRAGON = 0x806;

	std::vector<uint32_t> tribtedInstances;

	bool Effect_StardustDragon(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceCard().getLocation() == Location::GRAVE)
		{
			switch (state)
			{
				case 0:
				{
					Duel::ShowDialog("Do you want to @2Summon@0 @3Stardust Dragon@0 from your Graveyard?", DialogMode::YESNO);
					state++;
				}break;
				case 1:
				{
					if (Duel::DialogResult().Answer == Answer::No) return true;
					state++;
				}break;
				case 2:
				{
					self->sourcePlayer().NumberOfCardsInLocation(Location::GRAVE, [self](Card card)
						{
							if (card.instance() == self->sourceCard().instance())
							{
								card.SpecialSummon(self->sourcePlayer().playerIndex);
							}
							return true;
						});

					return true;
				}
			}
			return false;
		}
		else
		{
			target->NegateActivation(true);
			return true;
		}
	}
	bool Condition_StardustDragon(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceCard().getLocation() == Location::GRAVE)
			return
			self->sourcePlayer().CanSummon() &&
			self->sourcePlayer().HasFreeMonsterZone() &&
			self->sourcePlayer().HasFreeMonsterZone();

		if (!target) return false;

		for (const auto& tag : target->sourceCard().tags())
		{
			if (tag == CardTag::DESTROY) return true;
		}

		return false;
	}
	bool Cost_StardustDragon(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceCard().getLocation() != Location::GRAVE)
		{
			tribtedInstances.push_back(self->sourceCard().instance());
			self->sourceZone().Tribute();
		}

		return true;
	}
	void EndPhase()
	{
		for (size_t i = 0; i < 2; i++)
		{
			auto player = Duel::getPlayer(i);
			for (size_t j = 0; j < player.cardsInGrave(); j++)
			{
				auto card = player.grave(j);
				if (card.id() == STARDUST_DRAGON && card.WasProperlySummoned())
				{
					for (auto inst : tribtedInstances)
					{
						if (card.instance() == inst)
						{
							card.InvokeEffect();
						}
					}
				}
			}
		}
		tribtedInstances.clear();
	}
}

void Install_StardustDragon()
{
	Event::OnPhase(Phase::EndPhase, EndPhase);

	CardBuilder builder;
	builder
		.ID(STARDUST_DRAGON)
		.Synchro()
		.Activatable()
		.SpellSpeed(SpellSpeed::Quick)
		.Effect({
			.effect = Effect_StardustDragon,
			.condition = Condition_StardustDragon,
			.cost = Cost_StardustDragon
			})
		.Build();
}