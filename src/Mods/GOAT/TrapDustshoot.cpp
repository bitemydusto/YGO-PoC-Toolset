#include "GOAT.h"

namespace
{
	bool Effect_TrapDustshoot(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		switch (state)
		{
			case 0:
			{
				player.opponent().RevealHand();
				state++;
			}break;
			case 1:
			{
				bool hasMonsters = player.opponent().NumberOfCardsInLocation(Location::HAND, [](Card card) { return card.IsMonster(); }) > 0;
				if (!hasMonsters)
				{
					Duel::ShowDialog("No monsters in your opponent's hand");
					state = 3;
					return false;
				}
				Duel::ShowDialog("Select a monster in your opponent's hand");
				state++;
			}break;
			case 2:
			{
				if (!Duel::HandSelectionConfirmed()) return false;

				auto card = Duel::SelectedHandCard();
				if (!card.IsMonster() || card.getSide() == player.playerIndex) return false;

				auto owner = Duel::getPlayer(card.owner());
				card.MoveToDeck(true);
				owner.ShuffleDeck();
				state++;
			}break;
			case 3:
			{
				return true;
			}
		}

		return false;
	}
	bool Condition_TrapDustshoot(EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().opponent().cardsInHand() >= 4;
	}
}
void Install_TrapDustshoot()
{
	CardBuilder builder("Trap Dustshoot");
	builder
		.Effect({
			.effect = Effect_TrapDustshoot,
			.condition = Condition_TrapDustshoot
			})
		.Build();
}