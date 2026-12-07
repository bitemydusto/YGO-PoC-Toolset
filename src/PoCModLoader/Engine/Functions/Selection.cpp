#include "Selection.h"
#include "../Addresses/Functions/Selection.h"
#include "../Addresses/Data/GameState.h"

namespace Engine::Functions::Selection
{
	uint32_t GetSelectionListCount()
	{
		return reinterpret_cast<uint32_t(__cdecl*)()>(Addresses::Functions::Selection::GET_SELECTION_LIST_COUNT)();
	}
	uint32_t* GetSelectedItem()
	{
		return reinterpret_cast<uint32_t*(__cdecl*)()>(Addresses::Functions::Selection::GET_SELECTED_ITEM)();
	}
	void SetSelectionList(const std::vector<uint32_t>& items, uint16_t location)
	{
		using namespace Addresses::Data::GameState;

		*reinterpret_cast<uint8_t*>(SELECTION_LIST_SIZE) = static_cast<uint8_t>(items.size());
		for (size_t i = 0; i < items.size(); i++)
		{
			*reinterpret_cast<uint32_t*>(SELECTION_LIST + (i * 4)) = items[i];
			*reinterpret_cast<uint16_t*>(SELECTION_PICK_LIST + (i * 2)) = location;
		}
	}
	bool SelectionConfirmed()
	{
		return *reinterpret_cast<uint32_t*>(Addresses::Functions::Selection::SELECTION_CONFIRMED) != 0;
	}
}
