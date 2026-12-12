#include "RandomCards.h"

namespace
{
	constexpr uint16_t JUNK_SYNCHRON = 0x805;

	bool Effect_JunkSynchron(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targets().size() == 0) return true;
		auto inst = self->targets()[0].instance();
	
		for (int i = 0; i < self->sourcePlayer().cardsInGrave(); i++)
		{
			auto card = self->sourcePlayer().grave(i);
			if (card.instance() == inst)
			{
				card.SpecialSummon(self->sourcePlayer().playerIndex, Position::Defense);
				return true;
			}
		}

		return true;
	}
	bool Condition_JunkSynchron(int& state, EffectContext* self, EffectContext* target)
	{
		return
			self->responseWindow() == ResponseWindow::NORMAL_SUMMON &&
			self->sourcePlayer().CanSummon() &&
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
				for (auto& card : Duel::SelectedCards())
				{
					if (card.getLocation() == Location::GRAVE && card.cardType() == CardType::Spell)
					{
						card.Target();
						self->AddTarget(card);
						return true;
					}
				}
			}break;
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