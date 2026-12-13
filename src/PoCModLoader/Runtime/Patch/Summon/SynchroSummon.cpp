#include "Summon.h"
#include "../../../SDK/Game/Duel.h"
#include "../../Registry/SummonRegistry.h"
#include "../../Registry/Registry.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		std::vector<int> _validMasks;
		int summonZone = 0;

		YGO::SynchroRule StandardSynchroRule(uint16_t cardIntID)
		{
			return [cardIntID](std::vector<YGO::Card> materials)
				{
					int totalLevel = 0;
					int tunerCount = 0;
					int nonTunerCount = 0;
					for (auto& card : materials)
					{
						totalLevel += card.level();
						if (card.IsTuner()) tunerCount++;
						else nonTunerCount++;
					}

					return totalLevel == YGO::Card::level(YGO::Card::id(cardIntID)) && tunerCount == 1 && nonTunerCount >= 1;
				};
		}
		std::vector<int> ValidMasks(uint8_t side, YGO::SynchroRule rule)
		{
			std::vector<int> validMasks;
			for (int mask = 1; mask < 32; mask++)
			{
				std::vector<YGO::Card> materials;
				bool valid = true;
				for (int zoneIdx = 0; zoneIdx < 5 && valid; zoneIdx++)
				{
					if ((mask & (1 << zoneIdx)) == 0) continue;
					auto zone = YGO::Duel::getPlayer(side).zone(zoneIdx);
					if (zone.isEmpty() || !zone.faceUp()) valid = false;
					else materials.push_back(zone.card());
				}
				if (valid && rule(materials)) validMasks.push_back(mask);
			}
			return validMasks;
		}
		bool InMask(int mask, int zoneIdx)
		{
			return (mask & (1 << zoneIdx)) != 0;
		}
		bool ConsumeZone(int zoneIdx)
		{
			_validMasks.erase(std::remove_if(_validMasks.begin(), _validMasks.end(),
				[zoneIdx](int mask)
				{
					return !InMask(mask, zoneIdx);
				}), _validMasks.end());
			for (auto& mask : _validMasks)
			{
				mask &= ~(1 << zoneIdx);
			}
			for (int mask : _validMasks) if (mask == 0) return true;
			return false;
		}
	}
	YGO::SummonCondition GetSynchroCondition(uint16_t cardIntID, uint8_t side)
	{
		auto rule = Runtime::Registry::GetSynchroRule(cardIntID);
		if (!rule) rule = StandardSynchroRule(cardIntID);

		return [rule](uint8_t side) -> bool
			{
				auto validMasks = ValidMasks(side, rule);
				return validMasks.size() > 0;
			};
	}
	YGO::SummonProcedure GetSynchroProcedure(uint16_t cardIntID, uint8_t side)
	{
		auto rule = Runtime::Registry::GetSynchroRule(cardIntID);
		if (!rule) rule = StandardSynchroRule(cardIntID);

		return [side, rule, cardIntID](int& state) -> bool
			{
				switch (state)
				{
					case 0:
					{
						YGO::Duel::ShowDialog("Select the listed materials on your side of the field.");
						_validMasks = ValidMasks(side, rule);
						if (_validMasks.size() == 0) return true;
						state++;
					}break;
					case 1:
					{
						if (!YGO::Duel::FieldSelectionConfirmed()) return false;
						auto zone = YGO::Duel::SelectedZone();
						
						if (zone.isEmpty() || !zone.MonsterZone() || zone.getSide() != side) return false;

						int selectedZone = -1;
						for (auto& mask : _validMasks)
						{
							if (InMask(mask, zone.getIndex()))
							{
								selectedZone = zone.getIndex();
								zone.ToGrave();
								break;
							}
						}
						if (selectedZone < 0) return false;
						if (ConsumeZone(selectedZone)) state++;
					}break;
					case 2:
					{
						summonZone = YGO::Duel::getPlayer(side).GetFreeMonsterZoneIndex();
						YGO::Duel::getPlayer(side).GetCardFromLocation(Shared::Types::Location::EXTRA, YGO::Card::id(cardIntID)).SpecialSummon(side, false, true);

						state++;
					}break;
					case 3:
					{
						if (Runtime::Registry::GetSynchroSummonTriggers()[cardIntID])
						{
							YGO::Duel::getPlayer(side).zone(summonZone).card().InvokeEffect();
						}
						return true;
					}
				}
				return false;
			};
	}
}