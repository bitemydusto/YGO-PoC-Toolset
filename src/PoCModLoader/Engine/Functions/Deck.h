#pragma once

#include <cstdint>

namespace Engine::Functions::Deck
{
	// Returns the pack mask of the current pack
	int GetThisPack();
	// Returns the pack mask of the current game version
	int GetVersionMask();
	int GetLimitedStatus(uint16_t cardIntID);
	bool CanAddToDeck(uint16_t cardIntID);
}
