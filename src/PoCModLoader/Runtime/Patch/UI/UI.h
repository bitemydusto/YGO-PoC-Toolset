#pragma once

#include <cstdint>

namespace Runtime::Patch::UI
{
	void Install();

	inline void* gSelectionListPopulationTrampoline = nullptr;
	void SelectionListPopulation();

	inline void* gHandCardSelectionTrampoline = nullptr;
	void HandCardSelection();

	void __fastcall BuildDeclarationList(uint8_t* window);
}