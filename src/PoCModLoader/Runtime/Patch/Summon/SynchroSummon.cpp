#include "Summon.h"
#include "../../../SDK/Game/Duel.h"
#include "../../Registry/SummonRegistry.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		std::vector<int> _validMasks;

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
				for (int zoneIdx = 0; zoneIdx < 5; zoneIdx++)
				{
					if ((mask & (1 << zoneIdx)) == 0) continue;
					auto zone = YGO::Duel::getPlayer(side).zone(zoneIdx);
					if (!zone.isEmpty()) materials.push_back(zone.card());
				}
				if (materials.size() > 0 && rule(materials)) validMasks.push_back(mask);
			}
			return validMasks;
		}
		bool InMask(int mask, int zoneIdx)
		{
			return (mask & (1 << zoneIdx)) != 0;
		}
		void ConsumeZone(int zoneIdx)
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
			if (_validMasks.size() == 1 && _validMasks[0] == 0) _validMasks.clear();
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

		return [side, rule](int& state) -> bool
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
						ConsumeZone(selectedZone);

						if (_validMasks.size() == 0) return true;
					}break;
				}
				return false;
			};
	}
}