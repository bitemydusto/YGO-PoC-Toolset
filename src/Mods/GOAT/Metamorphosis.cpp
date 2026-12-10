#include "GOAT.h"

namespace
{
    constexpr uint16_t METAMORPHOSIS = Cards::ARLOWNAY;

    int tributedLevel = 0;
    std::vector<int> validLevels;

    bool Effect_Meta(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Select a @3Fusion Monster@0 to summon.");
                state++;
            }break;
            case 1:
            {
                self->sourcePlayer().OpenSelectionMenu(1, Location::EXTRA, [self](std::vector<Card>& list)
                    {
                        auto player = self->sourcePlayer();
                        for (size_t i = 0; i < player.cardsInExtra(); i++)
                        {
							auto card = player.extra(i);
							if (!card.IsSynchro() && card.level() == tributedLevel && card.CanBeSummonedByEffect())
							{
								list.push_back(card);
							}
                        }
                    });
                state++;
            }break;
            case 2:
            {
				auto selectedCards = Duel::SelectedCards();
                if (selectedCards.empty()) return false;

                selectedCards[0].SpecialSummon(self->sourcePlayer().playerIndex);

                return true;
            }
        }

        return false;
    }
    bool Condition_Meta(int& state, EffectContext* self, EffectContext* target)
    {
		auto player = self->sourcePlayer();

        if (player.cardsInExtra() == 0) return false;
        if (!player.CanSummon()) return false;
        if (Duel::IsCardFaceUpOnTheField(Cards::MASK_OF_RESTRICT)) return false;

        validLevels.clear();
        for (size_t i = 0; i < 5; i++)
        {
			auto zone = player.zone(i);
            if (!zone.isEmpty() && zone.CanBeTributed(self->sourcePlayer()))
            {
				int fieldLevel = zone.card().level();

                for (size_t j = 0; j < player.cardsInExtra(); j++)
                {
					auto card = player.extra(j);
					if (card.IsSynchro()) continue;
                    int extraLevel = card.level();

                    if (fieldLevel == extraLevel && card.CanBeSummonedByEffect())
                    {
                        validLevels.push_back(fieldLevel);
                    }
                }
            }
        }

        return validLevels.size() > 0;
    }
    bool Cost_Meta(int& state, EffectContext* self, EffectContext* target)
    {
        switch (state)
        {
            case 0:
            {
                Duel::ShowDialog("Select a monster to Tribute.");
                state++;
            }break;
            case 1:
            {
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

                if ( zone.isEmpty() ||
                    !zone.MonsterZone() ||
					!zone.CanBeTributed(self->sourcePlayer()) ||
                     zone.getSide() != self->sourcePlayer().playerIndex) return false;
                bool correctLevel = false;
				for (const auto& level : validLevels)
				{
					if (zone.card().level() == level)
					{
						correctLevel = true;
						break;
					}
				}
				if (!correctLevel) return false;

				tributedLevel = zone.card().level();
                zone.MarkForTribute();
                zone.Tribute();

                return true;
            }break;
        }

        return false;
    }
}

void Install_Metamorphosis()
{
	CardBuilder builder;
    builder
        .ID(METAMORPHOSIS)
		.Effect({
			.effect = Effect_Meta,
			.condition = Condition_Meta,
			.cost = Cost_Meta
			})
        .Build();
}