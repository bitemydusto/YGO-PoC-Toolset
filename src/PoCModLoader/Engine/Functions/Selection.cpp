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
	bool SelectionConfirmed()
	{
		return reinterpret_cast<uint32_t(__cdecl*)()>(Addresses::Functions::Selection::SELECTION_CONFIRMED)() != 0;
	}
	bool DialogConfirmed()
	{
		return reinterpret_cast<uint32_t(__cdecl*)()>(Addresses::Functions::Selection::DIALOG_CONFIRMED)() != 0;
	}
}
