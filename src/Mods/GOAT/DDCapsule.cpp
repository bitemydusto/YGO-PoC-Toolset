#include "GOAT.h"

namespace
{
	uint16_t DDCAPSULE = 0xffff;

	bool Effect_DDCapsule(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		if (player.cardsInDeck() == 0 || !self->inOriginalLocation()) return true;

		switch (state)
		{
			case 0:
			{
				player.OpenSelectionMenu(1, Location::DECK, [self](std::vector<Card>& list)
					{
						auto player = self->sourcePlayer();
						for (int i = 0; i < player.cardsInDeck(); i++)
						{
							list.push_back(player.deck(i));
						}
					});
				state++;
			}break;
			case 1:
			{
				if (Duel::SelectedCards().size() == 0) return true;
				auto card = Duel::SelectedCards()[0];

				auto effect = ZoneEffect::PermanentEffect(DDCAPSULE, (uint8_t)card.instance());
				self->sourceZone().AddEffect(effect);

				card.BanishFaceDown();
				self->sourcePlayer().ShuffleDeck();
				return true;
			}
		}

		return false;
	}
	bool Condition_DDCapsule(EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().cardsInDeck() > 0;
	}

	void StandBy()
	{
		if (!Duel::IsLocalAuthority()) return;
		for (int i = 0; i < 2; i++)
		{
			if (Duel::turnPlayer().playerIndex != i) continue;

			auto player = Duel::getPlayer(i);
			for (int j = 5; j < 10; j++)
			{
				auto zone = player.zone(j);
				if (!zone.isEmpty() && zone.card().id() == DDCAPSULE)
				{
					if (zone.effectCount(DDCAPSULE) < 2)
					{
						auto effect = zone.effectFrom(DDCAPSULE);
						zone.AddEffect(effect);
					}
					else
					{
						for (int k = 0; k < player.cardsInBanish(); k++)
						{
							auto card = player.banish(k);
							if (card.IsBanishedFaceDown() && card.instance() == zone.effectFrom(DDCAPSULE).param)
							{
								card.Move(Location::HAND);
								break;
							}
						}
						zone.Destroy();
					}
				}
			}
		}
	}
}
void Install_DDCapsule()
{
	CardBuilder builder("Different Dimension Capsule", DDCAPSULE);
	builder
		.StayAfterResolution()
		.Effect({
			.effect = Effect_DDCapsule,
			.condition = Condition_DDCapsule
			});

	if (!builder.Build()) return;

	Event::OnPhase(Phase::StandbyPhase, StandBy);
}
