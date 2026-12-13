#include "RandomCards.h"

namespace
{
	constexpr uint16_t DDCROW = 0x807;

	bool Effect_DDCrow(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targets().size() > 0 && self->targets()[0].getLocation() == Location::GRAVE)
		{
			self->targets()[0].Move(Location::BANISHED);
		}

		return true;
	}
	bool Condition_DDCrow(int& state, EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().opponent().NumberOfCardsInLocation(Location::GRAVE) > 0;
	}
	bool Cost_DDCrow(int& state, EffectContext* self, EffectContext* target)
	{
		auto inst = self->sourceCard().instance();

		for (int i = 0; i < self->sourcePlayer().cardsInHand(); i++)
		{
			auto card = self->sourcePlayer().hand(i);
			if (card.instance() == inst)
			{
				self->sourcePlayer().Discard(i);
				break;
			}
		}

		return true;
	}
	bool Target_DDCrow(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Target a card in your opponent's graveyard.");
				state++;
			}break;
			case 1:
			{
				self->sourcePlayer().OpenSelectionMenu(1, Location::GRAVE, [self](std::vector<Card>& list)
					{
						auto opponent = self->sourcePlayer().opponent();
						for (uint8_t i = 0; i < opponent.cardsInGrave(); i++)
						{
							list.push_back(opponent.grave(i));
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
}

void Install_DDCrow()
{
	CardBuilder builder;
	builder
		.ID(DDCROW)
		.SpellSpeed(SpellSpeed::Quick)
		.ActivatableHand()
		.Effect({
			.effect = Effect_DDCrow,
			.condition = Condition_DDCrow,
			.cost = Cost_DDCrow,
			.target = Target_DDCrow
			})
		.Build();
}