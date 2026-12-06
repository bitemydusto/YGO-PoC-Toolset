#pragma once

#include <cstdint>

namespace Runtime::Patch::Input
{
	void Install();

	// 1 while the extra deck summon procedure (selection list + state machine) is running
	inline int extraRunning = 0;
	// 0 = idle, 1 = waiting for the selection, 2 = activating the effect of the selected card
	inline int graveRunning = 0;

	inline void* gCardHoverTrampoline = nullptr;
	void CardHover();

	inline void* gInputProcessTrampoline = nullptr;
	void InputProcess();

	// State machine that lets the player pick a graveyard card with an activatable effect and activates it
	uint32_t __stdcall ActivatableGraveEffect();
	// Fills the selection list with the graveyard cards that have an activatable effect
	void __stdcall LoadSelectionListGrave(uint32_t playerIdx);
}
