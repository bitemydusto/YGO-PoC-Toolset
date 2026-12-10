#include "GOAT.h"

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


	//uint32_t __cdecl Effect_YZ(unsigned int* param, int param2, int param3)
	//{
	//	FUN::Param funParam(param);

	//	if (funParam.finishedResolving) return 0;
	//	if (funParam.targetCount == 0 && funParam.location < 5) return 0;


	//	if (funParam.location < 5)
	//	{
	//		uint8_t tSide = funParam.GetFieldTargetSide(0);
	//		uint8_t tZone = funParam.GetFieldTargetZone(0);

	//		switch (GameData::GetEffectState())
	//		{
	//		case 0x80:
	//		{
	//			if (duel->players[tSide].cardZones[tZone].card.GetIntID() == 0 || duel->players[tSide].cardZones[tZone].IsFaceUp() == false) return 0;

	//			destZoneYZ = FUN::GetEmptySpellTrapZoneIdx(funParam.playerIdx);
	//			if (destZoneYZ < 0) return 0;

	//			FUN::MoveCardOnTheField(funParam.block, funParam.playerIdx, funParam.zoneIdx, funParam.playerIdx, destZoneYZ);
	//			FUN::EquipCard(funParam.playerIdx, destZoneYZ << 8 | funParam.playerIdx, tZone << 8 | funParam.playerIdx, 1);

	//			return 0x7f;
	//		}
	//		case 0x7f:
	//		{
	//			// Set OPT flag
	//			duel->players[funParam.playerIdx].cardZones[destZoneYZ].effectIDs[31] = 0x1;

	//			return 0;
	//		}
	//		}
	//	}
	//	else
	//	{
	//		switch (GameData::GetEffectState())
	//		{
	//		case 0x80:
	//		{
	//			destZoneYZ = FUN::GetSummonZone(funParam.playerIdx);
	//			if (destZoneYZ < 0) return 0;

	//			uint32_t cardDWORD = duel->players[funParam.playerIdx].cardZones[funParam.zoneIdx].card.fullValue;
	//			FUN::SpecialSummon(funParam.playerIdx, &cardDWORD, 1, 0x20, funParam.location, 0);
	//			return 0x7f;
	//		}
	//		case 0x7f:
	//		{
	//			// Set OPT flag
	//			duel->players[funParam.playerIdx].cardZones[destZoneYZ].effectIDs[31] = 0x1;

	//			return 0;
	//		}
	//		}
	//	}
	//}
	//bool __cdecl AppliesTo_YZ(unsigned int* param, int param2, int param3)
	//{
	//	FUN::Param funParam(param);

	//	uint8_t zoneIdx = param2 >> 8 & 0xff;
	//	uint8_t sideIdx = (param2 & 0xff) & 1;

	//	if (4 < zoneIdx) return false;
	//	if (sideIdx != funParam.playerIdx) return false;

	//	if (sideIdx == funParam.playerIdx && zoneIdx == funParam.location) return false;

	//	uint16_t selfID = FUN::GetCardID(funParam.cardIntID);
	//	uint16_t targetID = FUN::GetCardID(duel->players[sideIdx].cardZones[zoneIdx].card.GetIntID());
	//	if (targetID != X_HEAD_CANNON && (targetID != Y_DRAGON_HEAD || selfID != Z_METAL_TANK)) return false;

	//	return true;
	//}
	//uint32_t __cdecl Condition_YZ(unsigned int* param, int param2, int param3)
	//{
	//	FUN::Param funParam(param);

	//	if (funParam.location > 4)
	//	{
	//		if (FUN::CanPlayerSummon(funParam.playerIdx) == 0) return 0;
	//		if (FUN::NumOfEmptyValidSummonZones(funParam.playerIdx) == 0) return 0;
	//	}
	//	else
	//	{
	//		if (FUN::GetEmptySpellTrapZoneIdx(funParam.playerIdx) < 0) return 0;
	//	}

	//	if (duel->players[funParam.playerIdx].cardZones[funParam.zoneIdx].effectIDs[31] == 0x1) return 0;
	//	uint16_t selfID = FUN::GetCardID(funParam.cardIntID);
	//	for (size_t i = 0; i < 5; i++)
	//	{
	//		uint16_t cardIntID = duel->players[funParam.playerIdx].cardZones[i].card.GetIntID();
	//		if (cardIntID != 0)
	//		{
	//			uint16_t cardID = FUN::GetCardID(cardIntID);
	//			if (cardID == X_HEAD_CANNON) return 1;
	//			if (cardID == Y_DRAGON_HEAD && selfID == Z_METAL_TANK) return 1;
	//		}
	//	}

	//	return 0;
	//}
	//uint32_t __cdecl Target_YZ(unsigned int* param, int param2, int param3)
	//{
	//	FUN::Param funParam(param);

	//	if (funParam.location > 4)
	//	{
	//		return 1;
	//	}
	//	else
	//	{
	//		auto targetCard = reinterpret_cast<uint32_t(__cdecl*)(unsigned int* param, int param2, int param3)>(0x00596570);

	//		return targetCard(param, param2, param3);
	//	}
	//}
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
	//void __stdcall StatChange_Y(uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
	//{
	//	// Modify stats
	//	// 0x20 = ATK, 0x24 = DEF
	//	uint32_t& refATK = *(uint32_t*)(statAddress + 0x20);
	//	uint32_t& refDEF = *(uint32_t*)(statAddress + 0x24);

	//	refATK = refATK += 400;
	//	refDEF = refDEF += 400;
	//}
	//void __stdcall StatChange_Z(uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
	//{
	//	// Modify stats
	//	// 0x20 = ATK, 0x24 = DEF
	//	uint32_t& refATK = *(uint32_t*)(statAddress + 0x20);
	//	uint32_t& refDEF = *(uint32_t*)(statAddress + 0x24);

	//	refATK = refATK += 600;
	//	refDEF = refDEF += 600;

	//}
	//void __stdcall Protection()
	//{
	//	for (size_t side = 0; side < 2; side++)
	//	{
	//		if ((battleResult->sides[side].ResultFlags & 0x10) != 0)
	//		{
	//			uint8_t zone = (side == (battleResult->StateFlags & 1)) ? battleResult->GetZone(0) : battleResult->GetZone(1);

	//			if (duel->players[side].cardZones[zone].effectCount != 0)
	//			{
	//				for (size_t i = 0; i < duel->players[side].cardZones[zone].effectCount; i++)
	//				{
	//					if (duel->players[side].cardZones[zone].effectEntries[i].type == 1)
	//					{
	//						uint16_t loc = duel->players[side].cardZones[zone].effectIDs[i];
	//						uint8_t equipSide = loc & 0x1;
	//						uint8_t equipZone = loc >> 8 & 0xff;

	//						uint16_t equipIntID = duel->players[equipSide].cardZones[equipZone].card.GetIntID();
	//						uint16_t equipID = FUN::GetCardID(equipIntID);
	//						if (equipID == Y_DRAGON_HEAD || equipID == Z_METAL_TANK)
	//						{
	//							// Prevent destruction
	//							battleResult->sides[side].ResultFlags &= ~0x10;

	//							FUN::FieldMaskGenerator maskGen;
	//							maskGen.zones[equipSide][equipZone] = true;
	//							uint8_t block[32] = {};

	//							FUN::SendCardFromField(block, maskGen.GenerateMask(), 0xe, 2);
	//							break;
	//						}
	//					}
	//				}
	//			}
	//		}
	//	}
	//}
	//// Returns true if the rest of the stock function should be skipped, false otherwise
	//bool __stdcall EffectProtection(uint32_t side, uint32_t zone, uint32_t* dest, uint32_t* action, uint32_t* effectIntID)
	//{
	//	// Check for destruction
	//	// Same fxCode in SendCardFromField
	//	if (*action != 2) return false;
	//	if (zone > 4) return false;

	//	auto effectCount = duel->players[side].cardZones[zone].effectCount;
	//	if (effectCount == 0) return false;

	//	for (size_t i = 0; i < effectCount; i++)
	//	{
	//		if (duel->players[side].cardZones[zone].effectEntries[i].type == 1)
	//		{
	//			uint16_t loc = duel->players[side].cardZones[zone].effectIDs[i];
	//			uint8_t equipSide = loc & 0x1;
	//			uint8_t equipZone = loc >> 8 & 0xff;


	//			uint16_t equipIntID = duel->players[equipSide].cardZones[equipZone].card.GetIntID();
	//			uint16_t equipID = FUN::GetCardID(equipIntID);
	//			if (equipID == Y_DRAGON_HEAD || equipID == Z_METAL_TANK)
	//			{
	//				FUN::FieldMaskGenerator maskGen;
	//				maskGen.zones[equipSide][equipZone] = true;
	//				uint8_t block[32] = {};

	//				FUN::SendCardFromField(block, maskGen.GenerateMask(), 0xe, 2);

	//				return true;
	//			}
	//		}
	//	}

	//	return false;
	//}
}

void Install_XYZ()
{
	//Register_ExtraSummonMonster(XYZ_DRAGON_CANNON, CanBeSummoned, SummonStates);
	//Register_ActivatableEffect(XYZ_DRAGON_CANNON);
	//Register_UnRevivable(XYZ_DRAGON_CANNON);
	//Register_CanBeSummonedByEffect(XYZ_DRAGON_CANNON, false);

	//Register_ActivatableEffect(Y_DRAGON_HEAD);
	//Register_ActivatableStEffect(Y_DRAGON_HEAD);
	//Register_StatChangeEquip(Y_DRAGON_HEAD, StatChange_Y);

	//Register_ActivatableEffect(Z_METAL_TANK);
	//Register_ActivatableStEffect(Z_METAL_TANK);
	//Register_StatChangeEquip(Z_METAL_TANK, StatChange_Z);

	//Register_AfterDamageCalculation(Protection);
	//Register_OnCardLeavingField(EffectProtection);

	//Register_EffectScript({
	//	.CardID = XYZ_DRAGON_CANNON,
	//	.Effect = 0x00585C10,
	//	.AppliesTo = reinterpret_cast<uintptr_t>(&AppliesTo_XYZ),
	//	.Condition = reinterpret_cast<uintptr_t>(&Condition_XYZ),
	//	.Cost = reinterpret_cast<uintptr_t>(&Cost_XYZ),
	//	.Target = 0x00596570
	//	});
	//Register_EffectScript({
	//	.CardID = Y_DRAGON_HEAD,
	//	.Effect = reinterpret_cast<uintptr_t>(&Effect_YZ),
	//	.AppliesTo = reinterpret_cast<uintptr_t>(&AppliesTo_YZ),
	//	.Condition = reinterpret_cast<uintptr_t>(&Condition_YZ),
	//	.Cost = 0,
	//	.Target = reinterpret_cast<uintptr_t>(&Target_YZ)
	//	});
	//Register_EffectScript({
	//	.CardID = Z_METAL_TANK,
	//	.Effect = reinterpret_cast<uintptr_t>(&Effect_YZ),
	//	.AppliesTo = reinterpret_cast<uintptr_t>(&AppliesTo_YZ),
	//	.Condition = reinterpret_cast<uintptr_t>(&Condition_YZ),
	//	.Cost = 0,
	//	.Target = reinterpret_cast<uintptr_t>(&Target_YZ)
	//	});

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
			
}