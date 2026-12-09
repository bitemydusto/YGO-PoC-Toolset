#pragma once

#include <cstdint>
#include <vector>

namespace Engine::Functions::Selection
{
	uint32_t GetSelectionListCount();
	// Returns a pointer to the card dword that is currently selected in the selection list
	uint32_t* GetSelectedItem();
	// Replaces the contents of the selection list. "location" is the location icon displayed above each card.
	bool SelectionConfirmed();
	bool DialogConfirmed();
}
