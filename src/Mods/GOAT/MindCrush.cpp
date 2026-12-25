#include "GOAT.h"

namespace
{
	uint16_t declaredCard = 0xffff;

	bool Effect_MindCrush(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog(
					"Activate which effect?\n"
					"\n"
					"  Monster\n"
					"  Spell\n"
					"  Trap",
					DialogMode::OPTION3);
				state++;
			}break;
			case 1:
			{
				auto result = Duel::DialogResult().OptionIndex;
				if (result > 0)
				{
					self->sourcePlayer().DeclareCard((DeclarationCategory)(result + 2));
					state = 4;
					return false;
				}
				state++;
			}break;
			case 2:
			{
				Duel::ShowDialog(
					"Activate which effect?\n"
					"\n"
					"  Normal Monster\n"
					"  Effect Monster\n"
					"  Fusion/Synchro/Ritual",
					DialogMode::OPTION3);
				state++;
			}break;
			case 3:
			{
				auto result = Duel::DialogResult().OptionIndex;
				self->sourcePlayer().DeclareCard((DeclarationCategory)(result));
				state++;
			}break;
			case 4:
			{
				declaredCard = Duel::DeclaredCard();
				Card::FlashPortrait(declaredCard);
				state++;
			}break;
			case 5:
			{
				self->sourcePlayer().opponent().RevealHand();
				Duel::ShowDialog("Confirm your opponent's hand");
				state++;
			}break;
			case 6:
			{
				bool hasCard = false;
				for (int i = self->sourcePlayer().opponent().cardsInHand() - 1; i >= 0; i--)
				{
					auto card = self->sourcePlayer().opponent().hand(i);
					if (card.id() == declaredCard)
					{
						hasCard = true;
						self->sourcePlayer().opponent().Discard(i, true);
					}
				}
				if (!hasCard)
				{
					self->sourcePlayer().DiscardRandom();
				}
				return true;
			}
		}
		return false;
	}
}

void Install_MindCrush()
{
	CardBuilder builder("Mind Crush");
	builder
		.Effect({
			.effect = Effect_MindCrush
			})
		.Build();
}