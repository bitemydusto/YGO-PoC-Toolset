#include "RandomCards.h"

namespace
{
	constexpr uint16_t JUNK_SYNCHRON = 0x805;
	uint8_t summonZone = 0;

	bool Effect_JunkSynchron(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				if (self->targets().size() == 0) return true;
				auto inst = self->targets()[0].instance();

				for (int i = 0; i < self->sourcePlayer().cardsInGrave(); i++)
				{
					auto card = self->sourcePlayer().grave(i);
					if (card.instance() == inst)
					{
						summonZone = self->sourcePlayer().GetFreeMonsterZoneIndex();
						card.SpecialSummon(self->sourcePlayer().playerIndex, Position::Defense);
						break;
					}
				}
				state++;
			}break;
			case 1:
			{
				self->sourcePlayer().zone(summonZone).Negate();
				return true;
			}
		}
		return false;
	}
	bool Condition_JunkSynchron(int& state, EffectContext* self, EffectContext* target)
	{
		return
			self->responseWindow() == ResponseWindow::NORMAL_SUMMON &&
			self->sourcePlayer().CanSummon() &&
			self->sourcePlayer().HasFreeMonsterZone() &&
			self->sourcePlayer().NumberOfCardsInLocation(Location::GRAVE, [](Card card)
				{
					return card.IsMonster() && card.CanBeRevived() && card.level() < 3;
				}) > 0;
	}
	bool Target_JunkSynchron(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Do you want to @2Summon@0 a monster from your Graveyard to your graveyard?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (Duel::DialogResult().Answer == Answer::No) return true;
				state++;
			}break;
			case 2:
			{
				Duel::ShowDialog("Select and monster in your graveyard to @2Summon@0.");
				state++;
			}break;
			case 3:
			{
				self->sourcePlayer().OpenSelectionMenu(1, Location::GRAVE, [](std::vector<Card>& list)
					{
						auto player = Duel::turnPlayer();
						for (uint8_t i = 0; i < player.cardsInGrave(); i++)
						{
							auto card = player.grave(i);
							if (card.IsMonster() && card.CanBeRevived() && card.level() < 3) list.push_back(card);
						}
					});
				state++;
			}break;
			case 4:
			{
				if (Duel::SelectedCards().empty()) return false;
				Duel::SelectedCards()[0].Target();
				return true;
			}
		}

		return false;
	}
}

void Install_JunkSynchron()
{
	CardBuilder builder;
	builder
		.ID(JUNK_SYNCHRON)
		.Tuner()
		.NormalSummonTrigger()
		.Effect({
			.effect = Effect_JunkSynchron,
			.condition = Condition_JunkSynchron,
			.target = Target_JunkSynchron
			})
		.Build();
}