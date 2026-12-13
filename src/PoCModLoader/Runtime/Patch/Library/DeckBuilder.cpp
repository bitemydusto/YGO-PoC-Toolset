#include "Library.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Functions/Deck.h"
#include "../../../Engine/Addresses/Data/Misc.h"

namespace Runtime::Patch::Library
{
	namespace
	{
		bool __stdcall Dispatch_RebuildDeck()
		{
			using namespace Engine::Addresses::Data::Misc;

			for (size_t i = 0; i < 4096; i++)
			{
				if (i < 1115) gCollection[i] = *(uint16_t*)(STOCK_COLLECTION_START + i * 2);
				else if (i < gCollectionSize)
				{
					if (gCollection[i] == 0) gCollection[i] = 0x4003;
				}
			}

			for (uint32_t i = 0; i < gCollectionSize; i++)
			{
				gCollection[i] &= 0xC0FF;
			}
			for (uint32_t i = 0; i < 1115; i++)
			{
				*(uint16_t*)(STOCK_COLLECTION_START + i * 2) &= 0xC0FF;
			}

			uint16_t& refMainDeckSize = *(uint16_t*)MAIN_DECK_SIZE;
			uint16_t& refSideDeckSize = *(uint16_t*)SIDE_DECK_SIZE;
			uint16_t& refExtraDeckSize = *(uint16_t*)EXTRA_DECK_SIZE;

			uint16_t* mainDeck = (uint16_t*)MAIN_DECK;
			uint16_t* sideDeck = (uint16_t*)SIDE_DECK;
			uint16_t* extraDeck = (uint16_t*)EXTRA_DECK;

			bool deckModified = false;

			if (refMainDeckSize != 0)
			{
				for (int i = 0; i < refMainDeckSize;)
				{
					uint16_t card = mainDeck[i];

					uint16_t updated = ((gCollection[card] & 0xff00) + 0x100 ^ gCollection[card]) & 0x300 ^ gCollection[card];
					gCollection[card] = updated;
					if (card < 1115) *(uint16_t*)(STOCK_COLLECTION_START + card * 2) = updated;
					i++;
				}
			}

			if (refExtraDeckSize != 0)
			{
				for (int i = 0; i < refExtraDeckSize;)
				{
					uint16_t card = extraDeck[i];

					uint16_t updated = ((gCollection[card] & 0xf000) + 0x1000 ^ gCollection[card]) & 0x3000 ^ gCollection[card];
					gCollection[card] = updated;
					if (card < 1115) *(uint16_t*)(STOCK_COLLECTION_START + card * 2) = updated;
					i++;
				}
			}

			if (refSideDeckSize != 0)
			{
				for (int i = 0; i < refSideDeckSize;)
				{
					uint16_t card = sideDeck[i];

					uint16_t updated = ((gCollection[card] & 0xfc00) + 0x400 ^ gCollection[card]) & 0xc00 ^ gCollection[card];
					gCollection[card] = updated;
					if (card < 1115) *(uint16_t*)(STOCK_COLLECTION_START + card * 2) = updated;
					i++;
				}
			}
			return deckModified;
		}
	}
	__declspec(naked) void RebuildDeck()
	{
		__asm
		{
			CALL Dispatch_RebuildDeck
			PUSH 0x005bed58
			RET
		}
	}
	__declspec(naked) void LoadDeckBuilder1()
	{
		__asm
		{
			MOV EAX, collectionStart
		hook_loop :
			CMP BYTE PTR DS : [EAX] , 0
			JZ hook_skip
			INC ECX
		hook_skip :
			ADD EAX, 0x2
			CMP EAX, collectionEnd
			JL hook_loop
			PUSH 0x004640bf
			RET
		}
	}
	__declspec(naked) void LoadDeckBuilder2()
	{
		__asm
		{
			MOV ESI, collectionStart
		hook_loop:
			CMP BYTE PTR DS : [ESI] , 0
			JZ hook_skip
			PUSH EDI
			CALL Engine::Functions::CardProperty::GetCardPack
			ADD ESP, 0x4
			MOV BX, AX
			CALL Engine::Functions::Deck::GetVersionMask
			AND EBX, EAX
			TEST BX, BX
			JZ hook_skip
			XOR EAX, EAX
			MOV AX, WORD PTR DS : [ESI]
			MOV ECX, EAX
			MOV EDX, EAX
			SHR ECX, 0xc
			AND ECX, 0x3
			AND EDX, 0xff
			SUB EDX, ECX
			MOV ECX, EAX
			SHR ECX, 0xa
			AND ECX, 0x3
			SHR EAX, 0x8
			SUB EDX, ECX
			AND EAX, 0x3
			SUB EDX, EAX
			MOV ECX, EBP
			PUSH EDX
			MOV EDX, DWORD PTR DS : [ESP + 0x14]
			PUSH EDI
			PUSH EDX
			MOV EAX, 0x00464fc0
			CALL EAX

		hook_skip:
			ADD ESI, 0x2
			INC EDI
			CMP ESI, collectionEnd
			JL hook_loop
			PUSH 0x00464133
			RET
		}
	}
	__declspec(naked) void CanAddToDeck()
	{
		__asm
		{
		hook:
			CMP ECX, 1115
			JL hook_end
			MOV AL, 1
			POP EDI
			POP ESI
			POP EBX
			PUSH 0x005be82d
			RET

		hook_end:
			JMP[gCanAddToDeckTrampoline]
		}
	}
}
