#include "Library.h"
#include "../../../Engine/Addresses/Data/Misc.h"

namespace Runtime::Patch::Library
{
	namespace
	{
		uint16_t __stdcall Dispatch_GetCardIntID(uint16_t cardID)
		{
			cardID &= 0xFFF;
			if (cardID > 0xfff) return 0;
			uint16_t* INTID_LIST = *reinterpret_cast<uint16_t**>(Engine::Addresses::Data::Misc::INT_ID_LIST_PTR);

			return INTID_LIST[cardID];
		}
		uint16_t __stdcall Dispatch_GetCardID(uint16_t cardIntID)
		{
			cardIntID &= 0xFFF;
			if (cardIntID > 0xfff) return 0;
			uint16_t* CARDID_LIST = *reinterpret_cast<uint16_t**>(Engine::Addresses::Data::Misc::CARD_ID_LIST_PTR);

			return CARDID_LIST[cardIntID];
		}
	}
	__declspec(naked) void GetCardIntID()
	{
		__asm
		{
			PUSH DWORD PTR DS : [ESP + 4]
			CALL Dispatch_GetCardIntID
			PUSH 0x004024cb
			RET
		}
	}
	__declspec(naked) void GetCardID()
	{
		__asm
		{
			PUSH DWORD PTR DS : [ESP + 4]
			CALL Dispatch_GetCardID
			PUSH 0x00402321
			RET
		}
	}
}
