#include "GOAT.h"

namespace
{
	const uint16_t REASONING = Card::id("Reasoning");

	uint8_t reasoningLevel = 0;
	uint8_t reasoningOption1 = 0;
	uint8_t reasoningOption2 = 0;
	uint8_t reasoningOption3 = 0;

	bool Effect_Reasoning(int& state, EffectContext* self, EffectContext* target)
	{
		// Activating side
		if (!target) return true;

		// Declaring side
		auto player = self->sourcePlayer().opponent();
		auto pDeclaring = self->sourcePlayer();
		switch (state)
		{
			case 0:
			{
				if (pDeclaring.isAI())
				{
					reasoningLevel = 0;
					reasoningLevel += pDeclaring.RollDice();
					reasoningLevel += pDeclaring.RollDice();

					state = 5;;
				}
				else
				{
					Duel::ShowDialog("Declare a level between 1 and 12:", DialogMode::OK);
					state++;
				}
			}break;
			case 1:
			{
				Duel::ShowDialog(
					"Choose a number\n"
					"\n"
					"  1-6\n"
					"  7-12\n", DialogMode::OPTION2);

				state++;
			}break;
			case 2:
			{
				reasoningOption1 = Duel::DialogResult().OptionIndex;
				if (reasoningOption1 == 0)
				{
					Duel::ShowDialog(
						"Choose a number\n"
						"\n"
						"  1-3\n"
						"  4-6\n", DialogMode::OPTION2);
				}
				else
				{
					Duel::ShowDialog(
						"Choose a number\n"
						"\n"
						"  7-9\n"
						"  10-12\n", DialogMode::OPTION2);
				}

				state++;
			}break;
			case 3:
			{
				reasoningOption2 = Duel::DialogResult().OptionIndex;
				if (reasoningOption1 == 0)
				{
					if (reasoningOption2 == 0)
					{
						Duel::ShowDialog(
							"Choose a number\n"
							"\n"
							"  1\n"
							"  2\n"
							"  3\n", DialogMode::OPTION3);
					}
					else
					{
						Duel::ShowDialog(
							"Choose a number\n"
							"\n"
							"  4\n"
							"  5\n"
							"  6\n", DialogMode::OPTION3);
					}
				}
				else
				{
					if (reasoningOption2 == 0)
					{
						Duel::ShowDialog(
							"Choose a number\n"
							"\n"
							"  7\n"
							"  8\n"
							"  9\n", DialogMode::OPTION3);
					}
					else
					{
						Duel::ShowDialog(
							"Choose a number\n"
							"\n"
							"  10\n"
							"  11\n"
							"  12\n", DialogMode::OPTION3);
					}
				}

				state++;
			}break;
			case 4:
			{
				reasoningOption3 = Duel::DialogResult().OptionIndex;
				reasoningLevel = reasoningOption1 * 6 + reasoningOption2 * 3 + reasoningOption3 + 1;
				state++;
			}break;
			case 5:
			{
				if (player.cardsInDeck() == 0) return true;
				auto card = player.deck(0);

				player.RevealTopCard();
				if (card.IsMonster() && !card.HasInherentSummon() && card.CanBeSummonedByEffect())
				{
					state++;
				}
				else player.Mill();
			}break;
			case 6:
			{
				auto card = player.deck(0);

				if (card.level() == reasoningLevel) player.Mill();
				else card.SpecialSummon(player.playerIndex);

				return true;
			}
		}
		return false;
	}
	bool Condition_Reasoning(EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		
		return
			target || (
			player.cardsInDeck() > 0 &&
			player.CanSummon() &&
			player.HasFreeMonsterZone());
	}
	void OnEffectActivated(EffectContext* ctx, uint8_t respondingSide)
	{
		auto card = ctx->sourceCard();
		if (Duel::ChainStackCount() == 1 && card.id() == REASONING && ctx->sourcePlayer().playerIndex != respondingSide)
		{
			ctx->Chain(card, ctx->sourcePlayer().opponent());
		}
	}
}

void Install_Reasoning()
{
	CardBuilder builder;
	bool success = builder
					.ID(REASONING)
					.Effect({
						.effect = Effect_Reasoning,
						.condition = Condition_Reasoning,
						})
					.Build();

	if (!success) return;
	Event::OnEffectActivated(OnEffectActivated);
}