#include "Library.h"
#include "../Patches.h"
#include "../../Registry/CardFlags.h"
#include <filesystem>

namespace Runtime::Patch::Library
{
	namespace
	{
		uint16_t GetCollectionSize()
		{
			int size = std::filesystem::file_size("data/bin#/card_id.bin");
			return (uint16_t)size / 2;
		}
	}
	void Install()
	{
		// FUN_GetCardProp: AND ECX,0x7ff -> AND ECX,0xfff, so internal IDs 2048+ read their own properties
		uint8_t cardPropMask = 0x0F;
		PatchBytes(0x00402631, &cardPropMask, 1);

		gCollectionSize = GetCollectionSize();

		collectionStart = (uint32_t)gCollection;
		collectionEnd = collectionStart + (gCollectionSize * 2);

		InstallCollectionPatches();

		InstallHook(0x00402460, 6, GetCardIntID);
		InstallHook(0x004022e0, 6, GetCardID);

		InstallHook(0x0047db50, 5, LoadAlbum);
		InstallHook(0x005beae0, 5, RebuildDeck);
		InstallHook(0x004640aa, 5, LoadDeckBuilder1);
		InstallHook(0x004640ce, 5, LoadDeckBuilder2);

		gCanAddToDeckTrampoline = InstallHook(0x005be271, 9, CanAddToDeck);

		Runtime::Registry::LoadStockCardLimits();
		InstallHook(0x005be206, 5, LimitStatus);
	}
}