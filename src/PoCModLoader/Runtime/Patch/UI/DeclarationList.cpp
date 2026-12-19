#include "UI.h"
#include "../Library/Library.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Functions/Deck.h"

// Rewrite of FUN_0043acd0: builds the card declaration list (Prohibition and the like) of the
// selection list window. The original only went through the 1115 stock cards (int IDs 1..0x45A),
// this one goes through the whole library.
namespace Runtime::Patch::UI
{
	namespace
	{
		// std::vector<uint32_t> as laid out by the game's compiler: allocator padding, then first/last/end
		struct GameVector
		{
			uint32_t allocator;
			uint32_t* first;
			uint32_t* last;
			uint32_t* end;

			uint32_t size() const { return first ? (uint32_t)(last - first) : 0; }
		};

		// vector<uint32_t>::insert(where, count, value) (FUN_0043c6a0)
		using VectorInsert = void(__thiscall*)(GameVector* self, uint32_t* where, uint32_t count, const uint32_t* value);
		// vector<uint32_t>::erase(from, to) (FUN_0045d820)
		using VectorErase = void(__thiscall*)(GameVector* self, uint32_t* from, uint32_t* to);
		// qsort(base, count, width, compare) (FUN_005c3f59)
		using CompareFunc = int(__cdecl*)(const void* a, const void* b);
		using QSort = void(__cdecl*)(void* base, uint32_t count, uint32_t width, CompareFunc compare);

		const auto GameVectorInsert = reinterpret_cast<VectorInsert>(0x0043c6a0);
		const auto GameVectorErase = reinterpret_cast<VectorErase>(0x0045d820);
		const auto GameQSort = reinterpret_cast<QSort>(0x005c3f59);
		// Compares two int IDs by their position in card_sorteng.bin (LAB_0043aeb0, also used by the album)
		const auto CompareBySortOrder = reinterpret_cast<CompareFunc>(0x0043aeb0);

		constexpr uint32_t LIST_TYPE_OFFSET = 0x38;     // selection list type (the flags given to InitiateSelectionList)
		constexpr uint32_t LIST_VECTOR_OFFSET = 0x1a8;  // first/last/end at +0x1ac/+0x1b0/+0x1b4

		constexpr uint32_t FIRST_DECLARATION_TYPE = 0x2a;
		constexpr uint32_t LAST_DECLARATION_TYPE = 0x2e;

		// 0x2a normal monsters, 0x2b effect monsters, 0x2c fusion/ritual (synchros included), 0x2d spells, 0x2e traps
		bool MatchesCategory(uint32_t listType, uint32_t subType)
		{
			switch (subType)
			{
			case 0: return listType == 0x2a;
			case 1: return listType == 0x2b;
			case 2:
			case 3: return listType == 0x2c;
			case 7: return listType == 0x2d;
			case 8: return listType == 0x2e;
			}
			return false;
		}
	}

	// Replaces FUN_0043acd0. __fastcall to match the original: ECX = the selection list window.
	void __fastcall BuildDeclarationList(uint8_t* window)
	{
		uint32_t listType = *(uint32_t*)(window + LIST_TYPE_OFFSET);
		if (listType < FIRST_DECLARATION_TYPE || listType > LAST_DECLARATION_TYPE) return;

		GameVector* list = (GameVector*)(window + LIST_VECTOR_OFFSET);
		uint16_t versionMask = (uint16_t)Engine::Functions::Deck::GetVersionMask();
		uint32_t cardCount = Library::gCollectionSize; // number of int IDs in the library

		auto included = [listType, versionMask](uint32_t intID)
			{
				uint16_t pack = (uint16_t)Engine::Functions::CardProperty::GetCardPack((uint16_t)intID);
				if ((pack & versionMask) == 0) return false;
				uint16_t subType = (uint16_t)Engine::Functions::CardProperty::GetCardSubType((uint16_t)intID);
				return MatchesCategory(listType, subType);
			};

		// First pass: count, like the original, so the list is resized once
		uint32_t count = 0;
		for (uint32_t intID = 1; intID < cardCount; intID++)
		{
			if (included(intID)) count++;
		}

		// Resize with the game's own vector functions, the buffer belongs to (and is freed by) the game
		uint32_t size = list->size();
		if (size < count)
		{
			uint32_t zero = 0;
			GameVectorInsert(list, list->last, count - size, &zero);
		}
		else if (size > count)
		{
			GameVectorErase(list, list->first + count, list->last);
		}

		// Second pass: fill
		uint32_t filled = 0;
		for (uint32_t intID = 1; intID < cardCount && filled < count; intID++)
		{
			if (included(intID)) list->first[filled++] = intID;
		}

		GameQSort(list->first, filled, 4, CompareBySortOrder);
	}
}