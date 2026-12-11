#include "GOAT.h"

namespace
{
	constexpr uint16_t MONSTER_GATE = 0x802;

	bool Effect_MG(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		switch (state)
		{
			case 0:
			{
				if (player.cardsInDeck() == 0) return true;

				player.RevealTopCard();
				auto card = player.deck(0);
				if (!card.IsMonster() || card.HasInherentSummon() || !card.CanBeSummonedByEffect())
				{
					player.Mill();
				}
				else state++;
			}break;
			case 1:
			{
				player.deck(0).SpecialSummon(player.playerIndex);
				return true;
			}
		}
		return false;
	}
	bool Condition_MG(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		if (player.cardsInDeck() == 0) return false;
		if (!player.CanSummon()) return false;
		if (player.NumberOfCardsOnField([](Zone zone) { return zone.MonsterZone(); }) == 0) return false;
		if (!player.HasFreeMonsterZone()) return false;

		return true;
	}
	bool Cost_MG(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select a monster to @3Tribute@0.");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.getSide() != self->sourcePlayer().playerIndex || !zone.MonsterZone() || zone.isEmpty()) return false;
				zone.MarkForTribute();
				zone.Tribute();

				return true;
			}
		}

		return false;
	}
}

void Install_MonsterGate()
{
	CardBuilder builder;
	builder
		.ID(MONSTER_GATE)
		.Effect({
			.effect = Effect_MG,
			.condition = Condition_MG,
			.cost = Cost_MG
			})
		.Build();
}