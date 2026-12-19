#pragma once

#include <cstdint>
#include <vector>
#include <string>
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/CardProperty.h"
#include "../../Shared/Types/Types.h"

namespace Runtime::Operations::Actions
{
	void AddZoneEffect(uint8_t side, uint8_t zone, uint16_t cardId, uint16_t effectPack);
	void ChangeSelectionList(std::vector<uint32_t> dwordList, uint8_t flags);
	std::vector<uint32_t> GetSelectedItems();
	int GetCardIndexFromLocation(uint8_t side, uint32_t cardDWORD, Shared::Types::Location location);
	int GetZoneIndex(uint8_t side, uint32_t cardDWORD);
	void SummonFromHand(uint32_t* dword, uint8_t summoner, uint8_t side, uint8_t zone, uint8_t handIdx, bool attack, bool set, bool special);
	int GetZoneSpriteIndex(const std::string filename);
	int GetCardIndexFromInstance(uint8_t side, uint16_t instance, Shared::Types::Location location);
	int GetCardIndexFromContainer(uint8_t side, uint32_t cardDWORD, Shared::Types::Location& outLoc);
	int GetEmptySpellTrapZone(uint8_t side);
	int GetCardIdByName(const char* name);
	uint16_t DeclareCard();
}
