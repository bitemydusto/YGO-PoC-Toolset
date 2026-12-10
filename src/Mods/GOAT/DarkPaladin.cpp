#include "GOAT.h"

namespace
{
	constexpr uint16_t DARK_PALADIN = 0x804;

	bool Effect_DarkPaladin(int& state, EffectContext* self, EffectContext* target)
	{

		if (self->inOriginalLocation() && self->sourceZone().faceUp())
		{
			target->NegateActivation(true);
		}

		return true;
	}
	bool Condition_DarkPaladin(int& state, EffectContext* self, EffectContext* target)
	{
		return
			target &&
			target->sourceCard().cardType() == CardType::Spell &&
			target->activationType() != 0 &&
			self->sourcePlayer().cardsInHand() > 0;
	}
	bool Cost_DarkPaladin(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().ForceDiscard(1, false);

		return true;
	}
	void AttackBuff(Zone zone, uint32_t& atk, uint32_t& def)
	{
		int n = 0;
		n += Duel::NumberOfCardsOnField([](Zone zone)
			{
				return !zone.isEmpty() && zone.faceUp() && zone.card().cardType() == CardType::Dragon;
			});
		n += Duel::NumberOfCardsInLocation(Location::GRAVE, [](Card card)
			{
				return card.cardType() == CardType::Dragon;
			});

		atk += 500 * n;
	}
}

void Install_DarkPaladin()
{
	CardBuilder builder;
	builder
		.ID(DARK_PALADIN)
		.Activatable()
		.SpellSpeed(SpellSpeed::Quick)
		.UnRevivable()
		.UnSummonableByEffect()
		.StatModifier(AttackBuff)
		.FusionMaterials({ Shared::Cards::BUSTER_BLADER, Shared::Cards::DARK_MAGICIAN })
		.Effect({
			.effect = Effect_DarkPaladin,
			.condition = Condition_DarkPaladin,
			.cost = Cost_DarkPaladin
			})
		.Build();
}