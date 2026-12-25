#include "GOAT.h"

namespace
{
	uint16_t BLS = 0;
	uint16_t CED = 0;
	uint16_t DMOC = 0;
	uint16_t CS = 0;
	uint16_t PS = 0;

	uint16_t cedDamage = 0;

	bool Effect_BLS(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() > 0)
		{
			self->targetZones()[0].Banish();
		}
		return true;
	}
	bool Condition_BLS(EffectContext* self, EffectContext* target)
	{
		auto zone = self->sourceZone();

		if (self->sourcePlayer().opponent().IsCardFaceUpOnField(Cards::KYCOO_THE_GHOST_DESTROYER)) return false;
		if (zone.UsedEffectThisTurn()) return false;
		if (zone.AttackedThisTurn()) return false;
		for (uint8_t i = 0; i < zone.effectCount(); i++) { if (zone.effect(i).sourceID == BLS) return false; }

		return true;
	}
	bool Cost_BLS(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourceZone().AddOncePerTurnFlag();

		return true;
	}
	bool Target_BLS(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Target @31@0 monster on the field to @3banish@0.");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;

				auto zone = Duel::SelectedZone();
				if (zone.isEmpty() || !zone.MonsterZone() || !zone.CanBeTargeted() || (!zone.faceUp() && self->sourceCard().id() == CS)) return false;
				zone.Target();

				return true;
			}
		}
		return false;
	}
	void BLS_DoubleAttack()
	{
		auto result = Duel::BattleResult();
		for (uint8_t side = 0; side < 2; side++)
		{
			auto attacker = result.side(side);
			if (!attacker.isAttacker()) continue;

			auto zone = attacker.zone();
			if (zone.isEmpty() || !zone.MonsterZone() || zone.card().id() != BLS) return;
			if (!result.side(side ^ 1).isDestroyed()) return;
			if (zone.UsedEffectThisTurn()) return;
			for (uint8_t i = 0; i < zone.effectCount(); i++) { if (zone.effect(i).sourceID == BLS) return; }

			zone.ResetAttackedThisTurn();
			if (!Duel::IsOnline() || Duel::turnPlayer().isLocal())
			{
				ZoneEffect temp = ZoneEffect::TemporaryEffect(BLS);
				zone.AddEffect(temp);
			}
			return;
		}
	}

	bool Effect_CED(int& state, EffectContext* self, EffectContext* target)
	{
		auto player = self->sourcePlayer();
		auto opp = player.opponent();

		switch (state)
		{
			case 0:
			{
				cedDamage = (player.cardsInHand() + player.NumberOfCardsOnField() + opp.cardsInHand() + opp.NumberOfCardsOnField()) * 300;
				state++;
			}break;
			case 1:
			{
				if (opp.cardsInHand() != 0)
				{
					opp.Discard(0, true);
					return false;
				}
				state++;
			}break;
			case 2:
			{
				if (player.cardsInHand() != 0)
				{
					player.Discard(0, false);
					return false;
				}
				state++;
			}break;
			case 3:
			{
				for (uint8_t side = 0; side < 2; side++)
				{
					for (uint8_t i = 0; i < 11; i++)
					{
						auto zone = Duel::getPlayer(side).zone(i);
						if (!zone.isEmpty()) zone.Mark();
					}
				}
				Duel::SendMarkedZones(Location::GRAVE);
				state++;
			}break;
			case 4:
			{
				opp.DealDamage(cedDamage);
				return true;
			}
		}
		return false;
	}
	bool Condition_CED(EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().LP() > 1000;
	}
	bool Cost_CED(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().PayLP(1000);
		return true;
	}

	bool Effect_DMOC(int& state, EffectContext* self, EffectContext* target)
	{
		auto targets = self->targets();
		if (targets.empty()) return true;

		if (targets[0].getLocation() == Location::GRAVE)
		{
			targets[0].Move(Location::HAND);
		}
		return true;
	}
	bool Condition_DMOC(EffectContext* self, EffectContext* target)
	{
		auto window = self->responseWindow();
		if (window != ResponseWindow::NORMAL_SUMMON && window != ResponseWindow::SPECIAL_SUMMON) return false;
		if (self->eventZone().card().instance() != self->sourceCard().instance()) return false;

		return self->sourcePlayer().NumberOfCardsInLocation(Location::GRAVE, [](Card card)
			{
				return card.cardType() == CardType::Spell;
			}) > 0;
	}
	bool Target_DMOC(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Do you want to add a @2Spell Card@0 from your Graveyard to your hand?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (Duel::DialogResult().Answer == Answer::No) return true;
				state++;
			}break;
			case 2:
			{
				Duel::ShowDialog("Select a @2Spell Card@0 from your Graveyard to add to your hand.");
				state++;
			}break;
			case 3:
			{
				self->sourcePlayer().OpenSelectionMenu(1, Location::GRAVE, [self](std::vector<Card>& list)
					{
						auto player = self->sourcePlayer();
						for (uint8_t i = 0; i < player.cardsInGrave(); i++)
						{
							auto card = player.grave(i);
							if (card.cardType() == CardType::Spell) list.push_back(card);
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
						return true;
					}
				}
				return false;
			}
		}
		return false;
	}
	void DMOC_BanishOnKill()
	{
		if (Duel::IsOnline() && !Duel::turnPlayer().isLocal()) return;

		auto result = Duel::BattleResult();
		for (uint8_t side = 0; side < 2; side++)
		{
			auto attacker = result.side(side);
			if (!attacker.isAttacker()) continue;

			auto defender = result.side(side ^ 1);
			if (attacker.zone().card().id() != DMOC) return;
			if (!defender.isDestroyed()) return;
			if (Duel::getPlayer(side ^ 1).IsCardFaceUpOnField(Cards::KYCOO_THE_GHOST_DESTROYER)) return;

			defender.zone().Banish();
			return;
		}
	}
	bool DMOC_BanishOnLeavingField(Zone zone, Location& destination, bool& destroy, bool& banish, uint16_t sourceCardID)
	{
		if (!zone.MonsterZone() || zone.isEmpty() || zone.card().id() != DMOC) return false;

		if (destination == Location::GRAVE) destination = Location::BANISHED;
		return false;
	}

	bool Effect_PS(int& state, EffectContext* self, EffectContext* target)
	{
		auto targets = self->targets();
		if (state >= (int)targets.size()) return true;

		auto card = targets[state++];
		if (card.getLocation() == Location::BANISHED)
		{
			card.Move(Location::HAND);
		}
		return false;
	}
	bool Condition_PS(EffectContext* self, EffectContext* target)
	{
		if (self->sourcePlayer().cardsInBanish() < 2) return false;
		if (!Duel::IsCardFaceUpOnTheField(BLS) && !Duel::IsCardFaceUpOnTheField(CED)) return false;

		return true;
	}
	bool Target_PS(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Select @32@0 of your banished cards to add to your hand.");
				state++;
			}break;
			case 1:
			{
				self->sourcePlayer().OpenSelectionMenu(2, Location::BANISHED, [self](std::vector<Card>& list)
					{
						auto player = self->sourcePlayer();
						for (uint8_t i = 0; i < player.cardsInBanish(); i++)
						{
							list.push_back(player.banish(i));
						}
					});
				state++;
			}break;
			case 2:
			{
				auto selected = Duel::SelectedCards();
				if (selected.size() < 2) return false;

				for (auto& card : selected)
				{
					if (card.getLocation() == Location::BANISHED) card.Target();
				}
				return true;
			}
		}
		return false;
	}

	bool Chaos_SummonCondition(uint8_t side)
	{
		auto player = Duel::getPlayer(side);

		if (player.opponent().IsCardFaceUpOnField(Cards::KYCOO_THE_GHOST_DESTROYER)) return false;
		if (!player.HasFreeMonsterZone()) return false;
		if (!player.CanSummon()) return false;

		bool hasLight = player.NumberOfCardsInLocation(Location::GRAVE, [](Card card)
			{
				return card.IsMonster() && card.attribute() == Attribute::LIGHT;
			}) > 0;
		bool hasDark = player.NumberOfCardsInLocation(Location::GRAVE, [](Card card)
			{
				return card.IsMonster() && card.attribute() == Attribute::DARK;
			}) > 0;

		return hasLight && hasDark;
	}
	void OpenAttributeMenu(Attribute attribute)
	{
		static Attribute wanted;
		wanted = attribute;

		Duel::turnPlayer().OpenSelectionMenu(1, Location::GRAVE, [](std::vector<Card>& list)
			{
				auto player = Duel::turnPlayer();
				for (uint8_t i = 0; i < player.cardsInGrave(); i++)
				{
					auto card = player.grave(i);
					if (card.IsMonster() && card.attribute() == wanted) list.push_back(card);
				}
			});
	}
	bool BanishSelected(Attribute attribute)
	{
		for (auto& card : Duel::SelectedCards())
		{
			if (card.getLocation() == Location::GRAVE && card.IsMonster() && card.attribute() == attribute)
			{
				card.Move(Location::BANISHED);
				return true;
			}
		}
		return false;
	}
	bool Summon(int& state)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("You must banish @31@0 @2LIGHT@0 and @31@0 @2DARK@0 monster from your Graveyard to summon this monster. Do you wish to @2Summon@0?", DialogMode::YESNO);
				state++;
			}break;
			case 1:
			{
				if (Duel::DialogResult().Answer == Answer::No) return true;
				state++;
			}break;
			case 2:
			{
				OpenAttributeMenu(Attribute::LIGHT);
				state++;
			}break;
			case 3:
			{
				if (!BanishSelected(Attribute::LIGHT)) return false;
				state++;
			}break;
			case 4:
			{
				OpenAttributeMenu(Attribute::DARK);
				state++;
			}break;
			case 5:
			{
				if (!BanishSelected(Attribute::DARK)) return false;
				state++;
			}break;
			case 6:
			{
				Position position = Duel::CursorPrompt() == CursorPrompt::SpecialSummon_ATK ? Position::Attack : Position::Defense;
				Duel::turnPlayer().UsedHandCard().SpecialSummonFromHand(position);

				return true;
			}
		}
		return false;
	}
	void AttackDeclared(Zone attacker, Zone target, bool isDirectAttack)
	{
		for (int i = 0; i < 5; i++)
		{
			if (i == attacker.getIndex()) continue;

			auto zone = Duel::getPlayer(attacker.getSide()).zone(i);
			if (!zone.isEmpty() && zone.card().id() == BLS)
			{
				for (int j = 0; j < zone.effectCount(); j++)
				{
					if (zone.effect(j).sourceID == BLS)
					{
						zone.AddOncePerTurnFlag();
						break;
					}
				}
			}
		}
	}
}

void Install_Chaos()
{
	Event::AfterDamageCalculation(BLS_DoubleAttack);
	Event::AfterDamageCalculation(DMOC_BanishOnKill);
	Event::OnCardLeavingField(DMOC_BanishOnLeavingField);
	Event::OnAttackDeclared(AttackDeclared);

	CardBuilder bls("Black Luster Soldier Envoy of the Beginning", BLS);
	bls
		.Activatable()
		.InherentSpecialSummon(SummonRestriction::SpecialFirst)
		.CustomSpecialSummon(Chaos_SummonCondition, Summon)
		.AttackCondition([](Zone zone)
			{
				if (zone.UsedEffectThisTurn()) return false;
				return true;
			})
		.Effect({
			.effect = Effect_BLS,
			.condition = Condition_BLS,
			.cost = Cost_BLS,
			.target = Target_BLS
			})
		.Build();

	CardBuilder cs("Chaos Sorcerer", CS);
	cs
		.Activatable()
		.InherentSpecialSummon(SummonRestriction::SpecialFirst)
		.CustomSpecialSummon(Chaos_SummonCondition, Summon)
		.AttackCondition([](Zone zone)
			{
				if (zone.UsedEffectThisTurn()) return false;
				return true;
			})
		.Effect({
			.effect = Effect_BLS,
			.condition = Condition_BLS,
			.cost = Cost_BLS,
			.target = Target_BLS
			})
		.Build();

	CardBuilder ced("Chaos Emperor Dragon Envoy of the End", CED);
	ced
		.Activatable()
		.InherentSpecialSummon(SummonRestriction::SpecialOnly)
		.CustomSpecialSummon(Chaos_SummonCondition, Summon)
		.Effect({
			.effect = Effect_CED,
			.condition = Condition_CED,
			.cost = Cost_CED
			})
		.Build();

	CardBuilder dmoc("Dark Magician of Chaos", DMOC);
	dmoc
		.NormalSummonTrigger()
		.SpecialSummonTrigger()
		.Effect({
			.effect = Effect_DMOC,
			.condition = Condition_DMOC,
			.target = Target_DMOC
			})
		.Build();

	CardBuilder ps("Primal Seed", PS);
	ps
		.Effect({
			.effect = Effect_PS,
			.condition = Condition_PS,
			.target = Target_PS
			})
		.Build();
}