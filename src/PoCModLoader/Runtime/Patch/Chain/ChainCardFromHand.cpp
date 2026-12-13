#include "Chain.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Addresses/Data/GameState.h"
#include "../../../Engine/Addresses/Data/Input.h"
#include "../../../Shared/Types/Location.h"

namespace Runtime::Patch::Chain
{
	namespace
	{
		bool __stdcall Dispatch_ChainCardFromHand(uint32_t* cards)
		{
			if (cards == nullptr) return false;

			uint16_t cardIntID = *(uint16_t*)Engine::Addresses::Data::GameState::LAST_CARD_USED & 0xfff;
			if (Engine::Functions::CardProperty::GetCardType(cardIntID) < 0x15)
			{
				*(uint8_t*)(Engine::Addresses::Data::Input::SELECTED_CARD + 1) = (uint8_t)Shared::Types::Location::HAND;
				return true;
			}

			return false;
		}
	}
	__declspec(naked) void ChainCardFromHand()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x10]
			CALL Dispatch_ChainCardFromHand
			TEST AL, AL
			POP EAX
			JZ hook_end
			PUSH 0x0059fd20
			RET
		hook_end :
			JMP[gChainCardFromHandTrampoline]
		}
	}
}
