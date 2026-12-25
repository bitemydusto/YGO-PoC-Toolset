#include "GOAT.h"

namespace
{
	uint16_t DIMENSION_FUSION = 0xffff;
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
	bool AllowedToSummon(Player player)
	{
		return
			player.CanSummon() &&
			player.HasFreeMonsterZone() &&
			player.NumberOfCardsInLocation(Location::BANISHED, [](Card card)
				{
					return CanBeSummoned(card);
				}) > 0;
	}

	bool Effect_DimensionFusion(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		if (!AllowedToSummon(player)) return true;

		switch (state)
		{
			case 0:
			{
				selectedCards.clear();
				summonCount = min(player.NumberOfFreeMonsterZones(), player.NumberOfCardsInLocation(Location::BANISHED, [](Card card)
					{
						return CanBeSummoned(card);
					}));
				if (!player.isAI())
				{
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
				}
				state++;
			}break;
			case 1:
			{
				if (player.isAI())
				{
					for (int i = 0; i < player.cardsInBanish() && selectedCards.size() < summonCount; i++)
					{
						auto card = player.banish(i);
						if (CanBeSummoned(card)) selectedCards.push_back(card);
					}
				}
				else
				{
					if (Duel::SelectedCards().size() == 0) return true;
					for (auto card : Duel::SelectedCards())
					{
						selectedCards.push_back(card);
					}
				}
				state++;
			}break;
			case 2:
			{
				if (summonCount == 0) return true;

				selectedCards[summonCount - 1].SpecialSummon(player.playerIndex);
				summonCount--;
			}break;

		}
		return false;
	}
	bool Condition_DimensionFusion(EffectContext* self, EffectContext* target)
	{
		if (target) return true;
		auto player = self->sourcePlayer();

		return 
			player.LP() > 2000 &&
			(AllowedToSummon(player) || AllowedToSummon(player.opponent()));
	}
	bool Cost_DimensionFusion(int& state, EffectContext* self, EffectContext* target)
	{
		if (!target) self->sourcePlayer().PayLP(2000);

		return true;
	}
	void DF_Activated(EffectContext* ctx, uint8_t respondingSide)
	{
		auto card = ctx->sourceCard();
		if (Duel::ChainStackCount() == 1 && card.id() == DIMENSION_FUSION && ctx->sourcePlayer().playerIndex != respondingSide)
		{
			ctx->Chain(card, ctx->sourcePlayer().opponent());
		}

	}

}
void Install_DimensionFusion()
{
	CardBuilder builder("Dimension Fusion", DIMENSION_FUSION);
	builder
		.Effect({
			.effect = Effect_DimensionFusion,
			.condition = Condition_DimensionFusion,
			.cost = Cost_DimensionFusion
			});
	if (!builder.Build()) return;

	Event::OnEffectActivated(DF_Activated);
}