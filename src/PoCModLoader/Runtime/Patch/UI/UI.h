#pragma once

#include <cstdint>

namespace Runtime::Patch::UI
{
	void Install();

	inline void* gSelectionListPopulationTrampoline = nullptr;
	void SelectionListPopulation();
}