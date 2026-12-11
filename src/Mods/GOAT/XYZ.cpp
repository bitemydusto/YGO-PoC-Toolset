#include "GOAT.h"
#include <string>

namespace
{
	constexpr uint16_t XYZ_DRAGON_CANNON = Cards::KANIKABUTO;
	constexpr uint16_t X_HEAD_CANNON = Cards::GANIGUMO;
	constexpr uint16_t Y_DRAGON_HEAD = Cards::KAMAKIRIMAN;
	constexpr uint16_t Z_METAL_TANK = Cards::MASKED_CLOWN;

	struct Material
	{
		uint8_t zone;
		uint16_t cardID;
	};
	Material materials[3];

	bool Effect_XYZ(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->targetZones().size() != 0)
		{
			self->targetZones()[0].Destroy();
		}

		return true;
	}
	bool Condition_XYZ(int& state, EffectContext* self, EffectContext* target)
	{
		return self->sourcePlayer().cardsInHand() > 0 && self->sourcePlayer().opponent().NumberOfCardsOnField() > 0;
	}
	bool Cost_XYZ(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourcePlayer().ForceDiscard(1, false);

		return true;
	}
	bool Target_XYZ(int& state, EffectContext* self, EffectContext* target)
	{
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Target @31@0 card your opponent controls");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;

				auto zone = Duel::SelectedZone();
				if (zone.isEmpty() || zone.getSide() == self->sourcePlayer().playerIndex) return false;
				zone.Target();

				return true;
			}
		}
		return false;
	}


	bool Effect_YZ(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceZone().MonsterZone())
		{
			if (self->targetZones().size() == 0) return true;
			if (!self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
				{
					return !zone.MonsterZone() && zone.isEmpty();
				})) return true;

			self->targetZones()[0].Equip(self->sourceZone());
		}
		else
		{
			if (!self->sourcePlayer().CanSummon()) return true;
			if (!self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
				{
					return zone.MonsterZone() && zone.isEmpty();
				})) return true;

			self->sourceCard().SpecialSummon(self->sourcePlayer().playerIndex);
		}
		return true;
	}
	bool Condition_YZ(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceCard().getLocation() == Location::SPELLTRAPZONE)
		{
			if (!self->sourcePlayer().CanSummon()) return false;
			if (!self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
				{
					return zone.MonsterZone() && zone.isEmpty();
				})) return false;
		}
		else
		{
			if (!self->sourcePlayer().NumberOfCardsOnField([](Zone zone)
				{
					return !zone.MonsterZone() && zone.isEmpty();
				})) return false;
		}

		if (self->sourceZone().UsedEffectThisTurn()) return false;
		for (size_t i = 0; i < 5; i++)
		{
			auto zone = self->sourcePlayer().zone(i);
			if (!zone.isEmpty())
			{
				if (zone.card().id() == X_HEAD_CANNON) return true;
				if (zone.card().id() == Y_DRAGON_HEAD && self->sourceCard().id() == Z_METAL_TANK) return true;
			}
		}

		return false;
	}
	bool Cost_YZ(int& state, EffectContext* self, EffectContext* target)
	{
		self->sourceZone().AddOncePerTurnFlag();
		return true;
	}
	bool Target_YZ(int& state, EffectContext* self, EffectContext* target)
	{
		if (self->sourceCard().getLocation() == Location::SPELLTRAPZONE)
		{
			return true;
		}
		else
		{
			switch (state)
			{
				case 0:
				{
					std::string name = self->sourceCard().id() == Y_DRAGON_HEAD ? "X Head Cannon" : "Y Dragon Head";
					std::string text = "Select " + name + " on your field";
					Duel::ShowDialog(text.c_str());
					state++;
				}break;
				case 1:
				{
					if (!Duel::FieldSelectionConfirmed()) return false;
					auto zone = Duel::SelectedZone();

					if (!zone.MonsterZone() || zone.getSide() != self->sourcePlayer().playerIndex) return false;
					if (zone.card().id() != X_HEAD_CANNON && (zone.card().id() != Y_DRAGON_HEAD || self->sourceCard().id() != Z_METAL_TANK)) return false;
					zone.Target();

					return true;
				}
			}
			return false;
		}
	}
	bool XYZ_CanBeSummoned(uint8_t side)
	{
		bool hasX = false;
		bool hasY = false;
		bool hasZ = false;

		auto player = Duel::getPlayer(side);
		for (size_t i = 0; i < 10; i++)
		{
			auto id = player.zone(i).card().id();
			if (id == X_HEAD_CANNON) hasX = true;
			if (id == Y_DRAGON_HEAD) hasY = true;
			if (id == Z_METAL_TANK) hasZ = true;
		}
		return hasX && hasY && hasZ;
	}
	bool XYZ_Summon(int& state)
	{
		auto player = Duel::turnPlayer();
		switch (state)
		{
			case 0:
			{
				Duel::ShowDialog("Banish the listed materials from your side of the field.");
				state++;
			}break;
			case 1:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || zone.getSide() != player.playerIndex || zone.card().getLocation() > Location::SPELLTRAPZONE) return false;
				if (zone.card().id() != X_HEAD_CANNON && zone.card().id() != Y_DRAGON_HEAD && zone.card().id() != Z_METAL_TANK) return false;

				materials[0].zone = zone.getIndex();
				materials[0].cardID = zone.card().id();

				zone.MarkForFusion();

				state++;
			}break;
			case 2:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || zone.getSide() != player.playerIndex || zone.card().getLocation() > Location::SPELLTRAPZONE) return false;
				if (zone.card().id() != X_HEAD_CANNON && zone.card().id() != Y_DRAGON_HEAD && zone.card().id() != Z_METAL_TANK) return false;

				if (materials[0].zone == zone.getIndex() || materials[0].cardID == zone.card().id()) return 0;

				materials[1].zone = zone.getIndex();
				materials[1].cardID = zone.card().id();

				zone.MarkForFusion();

				state++;
			}break;
			case 3:
			{
				if (!Duel::FieldSelectionConfirmed()) return false;
				auto zone = Duel::SelectedZone();

				if (zone.isEmpty() || zone.getSide() != player.playerIndex || zone.card().getLocation() > Location::SPELLTRAPZONE) return false;
				if (zone.card().id() != X_HEAD_CANNON && zone.card().id() != Y_DRAGON_HEAD && zone.card().id() != Z_METAL_TANK) return false;

				if (materials[0].zone == zone.getIndex() || materials[1].zone == zone.getIndex()) return 0;
				if (materials[0].cardID == zone.card().id() || materials[1].cardID == zone.card().id()) return 0;

				materials[2].zone = zone.getIndex();
				materials[2].cardID = zone.card().id();

				zone.MarkForFusion();

				state++;
			}break;
			case 4:
			{
				Duel::ClearFusionMarks();

				player.zone(materials[0].zone).Banish();
				player.zone(materials[1].zone).Banish();
				player.zone(materials[2].zone).Banish();

				state++;
			}break;
			case 5:
			{
				player.GetCardFromLocation(Location::EXTRA, XYZ_DRAGON_CANNON).SpecialSummon(player.playerIndex);

				return true;
			}
		}

		return false;
	}
	void StatChange_Y(Zone zone, uint32_t& atk, uint32_t& def)
	{
		atk += 400;
		def += 400;
	}
	void StatChange_Z(Zone zone, uint32_t& atk, uint32_t& def)
	{
		atk += 600;
		def += 600;
	}
	void BattleProtection()
	{
		auto battleResult = Duel::BattleResult();
		for (size_t side = 0; side < 2; side++)
		{
			if (battleResult.side(side).isDestroyed())
			{
				auto equipments = battleResult.side(side).zone().equippedCards();
				for (auto equip : equipments)
				{
					if (equip.card().id() == Y_DRAGON_HEAD || equip.card().id() == Z_METAL_TANK)
					{
						battleResult.side(side).setDestroyed(false);
						equip.Destroy();
						break;
					}
				}
			}
		}
	}
	bool EffectProtection(Zone zone, Location& destination, bool& destroy, uint16_t sourceCardID)
	{
		if (!destroy) return false;
		if (!zone.MonsterZone()) return false;

		auto equipments = zone.equippedCards();
		for (auto equip : equipments)
		{
			if (equip.card().id() == Y_DRAGON_HEAD || equip.card().id() == Z_METAL_TANK)
			{
				equip.Destroy();
				return true;
			}
		}

		return false;
	}
}

void Install_XYZ()
{
	Event::AfterDamageCalculation(BattleProtection);
	Event::OnCardLeavingField(EffectProtection);

	CardBuilder xyz;
	xyz
		.ID(XYZ_DRAGON_CANNON)
		.Activatable()
		.UnRevivable()
		.UnSummonableByEffect()
		.Effect({
			.effect = Effect_XYZ,
			.condition = Condition_XYZ,
			.cost = Cost_XYZ,
			.target = Target_XYZ
			})
		.CustomSpecialSummon(XYZ_CanBeSummoned, XYZ_Summon)
		.Build();
			
	CardBuilder y;
	y
		.ID(Y_DRAGON_HEAD)
		.Activatable()
		.ActivatableSt()
		.EquipStatModifier(StatChange_Y)
		.Effect({
			.effect = Effect_YZ,
			.condition = Condition_YZ,
			.cost = Cost_YZ,
			.target = Target_YZ
			})
		.Build();

	CardBuilder z;
	z
		.ID(Z_METAL_TANK)
		.Activatable()
		.ActivatableSt()
		.EquipStatModifier(StatChange_Z)
		.Effect({
			.effect = Effect_YZ,
			.condition = Condition_YZ,
			.cost = Cost_YZ,
			.target = Target_YZ
			})
		.Build();
}