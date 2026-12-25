#include "GOAT.h"

namespace
{
	bool Effect_GravekeeperSpy(int& state, EffectContext* self, EffectContext* target)
	{
		if (!self->sourcePlayer().CanSummon() || !self->sourcePlayer().HasFreeMonsterZone()) return true;

		switch (state)
		{
			case 0:
			{
				bool hasValidTargets = self->sourcePlayer().NumberOfCardsInLocation(Location::DECK, [](Card card)
					{
						return card.IsMonster() && card.defaultATK() <= 1500 && card.NameIncludes("Gravekeeper's");
					}) > 0;
				if (!hasValidTargets)
				{
					Duel::ShowDialog("No valid targets in deck");
					state = 3;
					return false;
				}
				Duel::ShowDialog("Special summon a @3Gravekeeper's@0 monster with @31500@0 or less ATK from your deck");
				state++;
			}break;
			case 1:
			{
				self->sourcePlayer().OpenSelectionMenu(1, Location::DECK, [self](std::vector<Card>& list)
					{
						auto player = self->sourcePlayer();
						for (int i = 0; i < player.cardsInDeck(); i++)
						{
							auto card = player.deck(i);
							if (card.IsMonster() && card.defaultATK() <= 1500 && card.NameIncludes("Gravekeeper's"))
							{
								list.push_back(card);
							}
						}
					});
				state++;
			}break;
			case 2:
			{
				if (Duel::SelectedCards().size() != 0)
				{
					Duel::SelectedCards()[0].SpecialSummon(self->sourcePlayer().playerIndex);
					self->sourcePlayer().ShuffleDeck();
				}
				return true;
			}
			case 3:
			{
				self->sourcePlayer().RevealDeck();
				state++;
			}break;
			case 4:
			{
				self->sourcePlayer().ShuffleDeck();
				return true;
			}
		}

		return false;
	}
}
void Install_GravekeeperSpy()
{
	CardBuilder builder("Gravekeeper's Spy");
	builder
		.Flip()
		.Effect({
			.effect = Effect_GravekeeperSpy,
			})
		.Build();
}