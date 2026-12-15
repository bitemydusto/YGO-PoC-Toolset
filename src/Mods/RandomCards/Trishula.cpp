#include "RandomCards.h"

namespace
{
	uint16_t TRISHULA = 0;

	bool Effect_Trishula(int& state, EffectContext* self, EffectContext* target)
	{
		auto opp = self->sourcePlayer().opponent();
		switch (state)
		{
			case 0: // Hand
			{
				if (opp.cardsInHand() == 0) { state += 2; break; }
				Duel::ShowDialog("Do you want to banish a card from your opponent's hand?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (Duel::DialogResult().Answer == Answer::Yes)
				{
					auto card = opp.GetRandomCardInHand();
					card.Move(Location::BANISHED);
				}
				state++;
			}break;
			case 2: // Field
			{
				if (opp.NumberOfCardsOnField() == 0) { state += 2; break; }
				Duel::ShowDialog("Do you want to banish a card from your opponent's field?", DialogMode::YESNO);
				state++;
			}break;
			case 3:
			{
				if (Duel::DialogResult().Answer == Answer::Yes)
				{
					if (!Duel::FieldSelectionConfirmed()) break;
					auto zone = Duel::SelectedZone();

					if (zone.isEmpty() || zone.getSide() != opp.playerIndex) break;
					zone.Banish();
				}
				state++;
			}break;
			case 4: // Grave
			{
				if (opp.cardsInGrave() == 0) { state += 3; break; }
				Duel::ShowDialog("Do you want to banish a card from your opponent's graveyard?", DialogMode::YESNO);
				state++;
			}break;
			case 5:
			{
				if (Duel::DialogResult().Answer == Answer::Yes)
				{
					self->sourcePlayer().OpenSelectionMenu(1, Location::GRAVE, [self](std::vector<Card>& list)
						{
							for (int i = 0; i < self->sourcePlayer().opponent().cardsInGrave(); i++)
							{
								auto card = self->sourcePlayer().opponent().grave(i);
								list.push_back(card);
							}
						});
				}
				else state++;
				state++;
			}break;
			case 6:
			{
				auto selected = Duel::SelectedCards();
				if (selected.empty()) break;

				selected[0].Move(Location::BANISHED);
				state++;
			}break;
			case 7:
			{
				return true;
			}
		}

		return false;
	}
	bool Condition_Trishula(EffectContext* self, EffectContext* target)
	{
		auto opp = self->sourcePlayer().opponent();
		return 
			opp.NumberOfCardsOnField() > 0 ||
			opp.cardsInHand() > 0 ||
			opp.cardsInGrave() > 0;
	}
}

void Install_Trishula()
{
	CardBuilder builder("Trishula, Dragon of the Ice Barrier", TRISHULA);
	builder
		.Synchro([](std::vector<Card> materials)
		{
			int combinedLevel = 0;
			int tuners = 0;
			int nonTuners = 0;
			for (auto& card : materials)
			{
				if (card.IsTuner()) tuners++;
				else nonTuners++;
				combinedLevel += card.level();
			}

			return tuners == 1 && nonTuners >= 2 && combinedLevel == 9;
		})
		.SynchroSummonTrigger()
		.Effect({
			.effect = Effect_Trishula,
			.condition = Condition_Trishula
			})
		.Build();
}