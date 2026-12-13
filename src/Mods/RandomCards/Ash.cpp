#include "RandomCards.h"

namespace
{
	constexpr uint16_t ASH = 0x808;

	bool Effect_ASH(int& state, EffectContext* self, EffectContext* target)
	{
		if (target)
		{
			target->NegateActivation(false);
		}
		return true;
	}
	bool Condition_ASH(int& state, EffectContext* self, EffectContext* target)
	{
		if (!target) return false;
		if (Duel::UsedCardEffectThisTurn(self->sourcePlayer().playerIndex, ASH)) return false;

		auto card = target->sourceCard();
		for (const auto tag : card.tags())
		{
			if (tag == CardTag::DRAW ||
				tag == CardTag::SEARCH ||
				tag == CardTag::SEND_FROM_DECK ||
				tag == CardTag::SUMMON_DECK)
			{
				return true;
			}
		}

		return false;
	}
	bool Cost_ASH(int& state, EffectContext* self, EffectContext* target)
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
		Duel::SetHardOncePerTurnFlag(self->sourcePlayer().playerIndex, ASH);
		return true;
	}
}

void Install_Ash()
{
	CardBuilder builder;
	builder
		.ID(ASH)
		.Tuner()
		.ActivatableHand()
		.SpellSpeed(SpellSpeed::Quick)
		.Effect({
			.effect = Effect_ASH,
			.condition = Condition_ASH,
			.cost = Cost_ASH
			})
		.Build();
}