#include "GOAT.h"

namespace
{
	uint16_t MIRAGE_OF_NIGHTMARE = 0;

	bool Effect_Mirage(int& state, EffectContext* self, EffectContext* target)
	{
		if (Duel::currentPhase() != Phase::StandbyPhase) return true;
		if (!self->inOriginalLocation()) return true;

		auto player = self->sourcePlayer();
		if (Duel::turnPlayer().playerIndex == player.playerIndex)
		{
			auto zone = self->sourceZone();
			for (size_t i = 0; i < zone.effectCount(); i++)
			{
				auto effect = zone.effect(i);
				if (effect.type == ZoneEffectType::Permanent)
				{
					if (effect.sourceID == MIRAGE_OF_NIGHTMARE)
					{
						player.DiscardRandom(effect.param);
						zone.RemoveEffect(effect);
						break;
					}
				}
			}
		}
		else
		{
			int n = 4 - player.cardsInHand();

			auto effect =ZoneEffect::PermanentEffect(self->sourceCard().id(), n);
			self->sourceZone().AddEffect(effect);
			player.Draw(n);
		}
		return true;
	}
	void StandbyPhase()
	{
		for (size_t i = 0; i < 2; i++)
		{
			for (size_t j = 5; j < 10; j++)
			{
				auto zone = Duel::getPlayer(i).zone(j);
				if (!zone.isEmpty() && zone.card().id() == MIRAGE_OF_NIGHTMARE)
				{
					if (Duel::turnPlayer().playerIndex == i || Duel::getPlayer(i).cardsInHand() < 4)
					{
						zone.card().InvokeEffect();
					}
				}
			}
		}
	}
}

void Install_Mirage()
{
	Event::OnPhase(Phase::StandbyPhase, StandbyPhase);
	
	CardBuilder builder("Mirage of Nightmare", MIRAGE_OF_NIGHTMARE);
	builder
		.AddTag(CardTag::DRAW)
		.Effect({
		.effect = Effect_Mirage
			})
		.Build();
}