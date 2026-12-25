#include "GOAT.h"

namespace
{
	uint16_t RETURN_FTDD = 0xffff;
	uint8_t summonCount = 0;
	std::vector<Card> selectedCards;

	bool CanBeSummoned(Card card)
	{
		if (!card.IsMonster()) return false;
		if (card.IsBanishedFaceDown()) return false;
		if (!card.CanBeSummonedByEffect()) return false;
		if (!card.CanBeRevived()) return false;
		if ((card.subType() == CardSubType::FUSION || card.subType() == CardSubType::RITUAL) && !card.WasProperlySummoned()) return false;

		return true;
	}

	bool Effect_ReturnFADD(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		switch (state)
		{
			case 0:
			{
				selectedCards.clear();
				summonCount = min(player.NumberOfFreeMonsterZones(), player.NumberOfCardsInLocation(Location::BANISHED, [](Card card)
					{
						return CanBeSummoned(card);
					}));
				player.OpenSelectionMenu(summonCount, Location::BANISHED, [self](std::vector<Card>& list)
					{
						for (int i = 0; i < self->sourcePlayer().cardsInBanish(); i++)
						{
							auto card = self->sourcePlayer().banish(i);
							if (CanBeSummoned(card))
							{
								list.push_back(card);
							}
						}
					});
				state++;
			}break;
			case 1:
			{
				if (Duel::SelectedCards().size() == 0) return true;
				for (auto card : Duel::SelectedCards())
				{
					selectedCards.push_back(card);
				}
				state++;
			}break;
			case 2:
			{
				if (summonCount == 0) return true;

				selectedCards[summonCount - 1].SpecialSummon(player.playerIndex);
				state++;
			}break;
			case 3:
			{
				auto effect = ZoneEffect::PermanentEffect(RETURN_FTDD);
				Duel::LastMonsterSummoned().AddEffect(effect);
				summonCount--;
				if (summonCount == 0) return true;
				state--;
			}break;
		}

		return false;
	}
	bool Condition_ReturnFADD(EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();

		return
			player.LP() > 1 &&
			player.CanSummon() &&
			player.HasFreeMonsterZone() && 
			player.NumberOfCardsInLocation(Location::BANISHED, [](Card card)
			{
				return CanBeSummoned(card);
			}) > 0;
	}
	bool Cost_ReturnFADD(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		player.PayLP(player.LP() / 2);

		return true;
	}

	void Return_EP()
	{
		for (int i = 0; i < 2; i++)
		{
			auto player = Duel::getPlayer(i);
			for (int j = 0; j < 5; j++)
			{
				auto zone = player.zone(j);
				for (int k = 0; k < zone.effectCount(); k++)
				{
					auto effect = zone.effect(k);
					if (effect.sourceID == RETURN_FTDD)
					{
						zone.Mark();
					}
				}
			}
		}
		Duel::SendMarkedZones(Location::BANISHED);
	}
}
void Install_ReturnFTDD()
{
	CardBuilder builder("Return from the Different Dimension", RETURN_FTDD);
	builder
		.Effect({
			.effect = Effect_ReturnFADD,
			.condition = Condition_ReturnFADD,
			.cost = Cost_ReturnFADD
			})
		.Build();

	Event::OnPhase(Phase::EndPhase, Return_EP);
}