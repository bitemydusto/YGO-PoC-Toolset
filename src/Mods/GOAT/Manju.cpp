#include "GOAT.h"

namespace
{
	bool useEffect = false;

	bool Effect_Manju(int& state, EffectContext* self, EffectContext* target)
	{
		if (!useEffect) return true;

		switch (state)
		{
			case 0:
			{
				self->sourcePlayer().OpenSelectionMenu(1, Location::DECK, [self](std::vector<Card>& list)
					{
						auto player = self->sourcePlayer();
						for (int i = 0; i < player.cardsInDeck(); i++)
						{
							auto card = player.deck(i);
							if (card.subType() == CardSubType::RITUAL || (!card.IsMonster() && card.spellTrapType() == CardSpellTrapType::RITUAL))
							{
								list.push_back(card);
							}
						}
					});
				state++;
			}break;
			case 1:
			{
				if (Duel::SelectedCards().size() != 0)
				{
					Duel::SelectedCards()[0].Move(Location::HAND);
					self->sourcePlayer().ShuffleDeck();
				}
				return true;
			}
		}
		return false;
	}
	bool Condition_Manju(EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().NumberOfCardsInLocation(Location::DECK, [](Card card)
			{
				return card.subType() == CardSubType::RITUAL || (!card.IsMonster() && card.spellTrapType() == CardSpellTrapType::RITUAL);
			}) > 0;
	}
	bool Cost_Manju(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				std::string msg = "Use the effect of @3" + (std::string)self->sourceCard().name() + "@0?";
				Duel::ShowDialog(msg.c_str(), DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				useEffect = Duel::DialogResult().Answer == Answer::Yes;
				return true;
			}
		}
		return false;
	}
}
void Install_Manju()
{
	CardBuilder builder("Manju of the Ten Thousand Hands");
	builder
		.NormalSummonTrigger()
		.FlipSummonTrigger()
		.Effect({
			.effect = Effect_Manju,
			.condition = Condition_Manju,
			.cost = Cost_Manju
			})
		.Build();
}