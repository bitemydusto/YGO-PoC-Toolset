#pragma once

#include <cstdint>
#include <vector>
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/CardProperty.h"

namespace Runtime::Operations::Actions
{
	void AddZoneEffect(uint8_t side, uint8_t zone, uint16_t cardId, uint16_t effectPack);
	void ChangeSelectionList(std::vector<uint32_t> dwordList, uint8_t flags);
}
