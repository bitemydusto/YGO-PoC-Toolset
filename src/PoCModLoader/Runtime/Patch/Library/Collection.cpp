#include "Library.h"
#include "../Patches.h"
#include "../../../Engine/Addresses/Data/Misc.h"
#include "../../../Shared/Logger/Logger.h"
#include <cstring>
#include <format>

// Moves the player's collection out of the save data and into gCollection (4096 entries).
//
// Every instruction that addresses the stock collection (0x00a53ccc - 0x00a54582) is rewritten to address gCollection instead.
// The stock part of the collection (the first 1115 entries) still lives in the save data, so it's copied:
//   save -> gCollection: whenever the save is read from disk, or cleared for a new game
//   gCollection -> save: right before the save's checksum is computed, which happens before every write
// Custom cards (1115 and up) only ever exist in gCollection.
namespace Runtime::Patch::Library
{
	namespace
	{
		using namespace Engine::Addresses::Data::Misc;

		// Instructions that address an entry of the collection: [reg*2 + collection], [reg + collection], [collection + n] or a pointer to an entry.
		// They are moved to the same entry of gCollection.
		constexpr uintptr_t ENTRY_SITES[] =
		{
			0x00445a1a, // MOV BL, [EAX*2 + collection]
			0x00469571, // OR byte [EAX*2 + collection + 1], 0x40
			0x00469a73, // OR byte [EAX*2 + collection + 1], 0x40
			0x0046a0e3, // TEST word [ECX*2 + collection], BX
			0x0047d9e0, // MOV ESI, &collection[1]                  (duel reward pool loop start, FUN_0047d9d0)
			0x0047da15, // CMP ESI, collection end                  (duel reward pool loop end, stays at the stock cards, see below)
			0x0047db09, // OR byte [collection + 1], 0x40           (album init)
			0x0047dc5f, // MOV ESI, collection                      (FUN_0047dc50 backup of the seen flags)
			0x0047dcef, // OR word [EAX + collection], CX           (FUN_0047dc50 restore of the seen flags)
			0x0047de96, // MOV CL, [EAX*2 + collection]             (album hover)
			0x0047e7df, // MOV AL, [EDI*2 + collection]             (album page)
			0x0047ea77, // TEST byte [ECX*2 + collection + 1], 0x40 (album page, "new" marker)
			0x0047f67b, // MOV AL, [EDI*2 + collection]             (album click)
			0x0047f690, // MOV AX, [EDI*2 + collection]             (album click)
			0x0047f6a0, // MOV [EDI*2 + collection], AX             (album click, sets seen)
			0x005bdd3b, // OR word [ESI*2 + collection], BP         (starter deck)
			0x005bdda1, // OR word [ESI*2 + collection], BP         (starter deck)
			// Deck validation (FUN at 0x005be250). 0x005be272 is inside the CanAddToDeck hook's bytes,
			// so this has to run before that hook is installed
			0x005be272,
			0x005be2f5, 0x005be31e, 0x005be351, 0x005be37a, 0x005be3a3, 0x005be3cc, 0x005be40e,
			0x005be43d, 0x005be466, 0x005be4a1, 0x005be4ca, 0x005be4f3, 0x005be54f, 0x005be572,
			0x005be595, 0x005be5b4, 0x005be5d3, 0x005be5fe, 0x005be631, 0x005be650, 0x005be66f,
			0x005be69b, 0x005be6c4, 0x005be704, 0x005be721, 0x005be74a, 0x005be76b, 0x005be7aa,
			0x005be7c7, 0x005be7f6, 0x005be813,
			// Adding copies to the collection (FUN_005be8e0 and its neighbours)
			0x005be8a4, 0x005be8ac, 0x005be8f4, 0x005be8fc, 0x005be969, 0x005be970,
			0x005be9dd, 0x005be9e4, 0x005bea35, 0x005bea3d,
			0x005bed60, // MOV EAX, collection                      (ClearCollectionFlags loop start)
			0x005bee38, // MOV ESI, &collection[1]                  (FUN_005bee30 loop start)
		};

		// Loop ends (CMP reg, 0x00a54582). These loops now run over the whole library, not just the stock cards.
		constexpr uintptr_t END_SITES[] =
		{
			0x005bed6d, // ClearCollectionFlags
			0x005bee76, // FUN_005bee30
		};

		// Not patched on purpose:
		//   0x004640aa - 0x0046412b: replaced by LoadDeckBuilder1/2
		//   0x0047dbdc - 0x0047dc1d: inside FUN_LoadAlbum, replaced by LoadAlbum
		//   0x005beaeb - 0x005becfb: inside FUN_RebuildDeck, replaced by RebuildDeck
		//   0x0047dcf9 (CMP EAX, 0x8b6): FUN_0047dc50 copies exactly 1115 entries into a stack buffer of that size
		//   0x0047da15 is moved to the end of the stock cards in gCollection (in ENTRY_SITES), not to the end of the library:
		//              FUN_0047d9d0 counts the duel reward pool, and the reward picker (FUN_00445920) only searches the stock
		//              cards (CMP ESI, 0x45b at 0x004459e3). Counting custom cards there makes it pick a card it can't find

		constexpr uint32_t OLD_START = (uint32_t)STOCK_COLLECTION_START;
		constexpr uint32_t OLD_END = (uint32_t)STOCK_COLLECTION_END;

		// Finds the collection address in the instruction at "address" and returns its offset, or 0 if there isn't one
		size_t FindAddressOperand(uintptr_t address)
		{
			// The address is never the first byte, and no instruction here is longer than 10 bytes
			for (size_t offset = 1; offset <= 6; offset++)
			{
				uint32_t value = *(uint32_t*)(address + offset);
				if (value >= OLD_START && value <= OLD_END) return offset;
			}
			return 0;
		}
		void RedirectEntry(uintptr_t address)
		{
			size_t offset = FindAddressOperand(address);
			if (offset == 0)
			{
				Shared::Logger::Log(std::format("Collection patch: no collection address found at 0x{:X}", address));
				return;
			}
			uint32_t oldValue = *(uint32_t*)(address + offset);
			uint32_t newValue = (uint32_t)gCollection + (oldValue - OLD_START);
			PatchBytes(address + offset, &newValue, sizeof(newValue));
		}
		void RedirectEnd(uintptr_t address)
		{
			size_t offset = FindAddressOperand(address);
			if (offset == 0 || *(uint32_t*)(address + offset) != OLD_END)
			{
				Shared::Logger::Log(std::format("Collection patch: no collection end found at 0x{:X}", address));
				return;
			}
			uint32_t newValue = (uint32_t)gCollection + gCollectionSize * 2;
			PatchBytes(address + offset, &newValue, sizeof(newValue));
		}

		void __stdcall SyncFromSave()
		{
			memcpy(gCollection, (void*)STOCK_COLLECTION_START, STOCK_COLLECTION_SIZE * 2);
		}
		void __stdcall SyncToSave()
		{
			memcpy((void*)STOCK_COLLECTION_START, gCollection, STOCK_COLLECTION_SIZE * 2);
		}
		void __stdcall ClearStockCollection()
		{
			memset(gCollection, 0, STOCK_COLLECTION_SIZE * 2);
		}

		void* gSaveLoadedTrampoline = nullptr;
		void* gSaveChecksumTrampoline = nullptr;
		void* gSaveClearTrampoline = nullptr;

		// 0x004832ff, inside FUN_004831f0: the save file was just copied into the save data
		__declspec(naked) void SaveLoaded()
		{
			__asm
			{
				PUSHAD
				PUSHFD
				CALL SyncFromSave
				POPFD
				POPAD
				JMP[gSaveLoadedTrampoline]
			}
		}
		// 0x005be170, FUN_005be170: computes the save's checksum, called right before the save is written
		__declspec(naked) void SaveChecksum()
		{
			__asm
			{
				PUSHAD
				PUSHFD
				CALL SyncToSave
				POPFD
				POPAD
				JMP[gSaveChecksumTrampoline]
			}
		}
		// 0x005be1d0, FUN_005be1d0: clears the save data for a new game
		__declspec(naked) void SaveCleared()
		{
			__asm
			{
				PUSHAD
				PUSHFD
				CALL ClearStockCollection
				POPFD
				POPAD
				JMP[gSaveClearTrampoline]
			}
		}
	}
	void InstallCollectionPatches()
	{
		// Custom cards are always owned (10 copies) and never "new", from the first frame on
		for (uint32_t i = STOCK_COLLECTION_SIZE; i < gCollectionSize; i++) gCollection[i] = 0x400a;

		for (uintptr_t address : ENTRY_SITES) RedirectEntry(address);
		for (uintptr_t address : END_SITES) RedirectEnd(address);

		gSaveLoadedTrampoline = InstallHook(0x004832ff, 6, SaveLoaded);      // TEST EAX,EAX / MOV [ESP+0x18],EBX
		gSaveChecksumTrampoline = InstallHook(0x005be170, 8, SaveChecksum);  // PUSH ESI / XOR ECX,ECX / MOV EAX,0x00a53cc0
		gSaveClearTrampoline = InstallHook(0x005be1d0, 5, SaveCleared);      // PUSH 0x1188
	}
}