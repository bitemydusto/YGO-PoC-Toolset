#include "Library.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Functions/Deck.h"
#include "../../../Engine/Addresses/Data/Misc.h"

namespace Runtime::Patch::Library
{
	namespace
	{
		void __stdcall Dispatch_LoadAlbum(uint32_t album)
		{
			using namespace Engine::Functions;

			uint16_t thisPack = 0;
			if (*(char*)(album + 0x43c) == 0) thisPack = Deck::GetThisPack();
			else thisPack = Deck::GetVersionMask();

			int& refCount = *(int*)(album + 0x434);
			int& refPages = *(int*)(album + 0x438);
			int& refOwned = *(int*)(album + 0x430);

			refCount = 0;

			// Load available cards for this game version
			for (uint32_t i = 1; i < gCollectionSize; i++)
			{
				uint16_t pack = CardProperty::GetCardPack(i);
				if ((pack & thisPack) != 0)
				{
					refCount++;
				}
			}
			// Set the number of pages in the album
			refPages = (refCount + 0x31) / 0x32;

			auto FUN_0047f840 = (void(__thiscall*)(void*, int))0x0047f840;
			FUN_0047f840((void*)(album + 0x444), refCount);

			refOwned = 0;
			int* list = *(int**)(album + 0x448);

			int n = 0;
			for (uint32_t i = 1; i < gCollectionSize; i++)
			{
				uint16_t pack = CardProperty::GetCardPack(i);
				if ((pack & thisPack) != 0)
				{
					list[n++] = i;
					if (i > 1114) *(uint16_t*)(Engine::Addresses::Data::Misc::STOCK_COLLECTION_START + i * 2) = gCollection[i];

					if (i > 1114) refOwned++;
					else
					{
						uint8_t amount = (uint8_t)(gCollection[i] & 0xFF);
						if (amount != 0)
						{
							refOwned++;
						}
					}
				}
			}
			auto FUN_005c3f59 = (void(__cdecl*)(int*, int, int, void*))0x005c3f59;
			FUN_005c3f59(list, refCount, 4, (void*)0x0043aeb0);
		}
	}
	__declspec(naked) void LoadAlbum()
	{
		__asm
		{
			PUSH ECX
			CALL Dispatch_LoadAlbum
			PUSH 0x0047dc47
			RET
		}
	}
}
