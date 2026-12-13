#include "Summon.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Addresses/Data/Input.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		uint8_t __stdcall Dispatch_InitialSummonState(uint16_t cardID, uint32_t summonType)
		{
			uint8_t loc = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_LOCATION;
			if (loc == static_cast<uint8_t>(Shared::Types::Location::EXTRA)) return 0xff; // extra summon

			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			auto p = Runtime::Registry::GetSummonProcedures()[idx];
			if (p.normal || p.special)
			{
				if (summonType == 0)
				{
					if (!p.normal) return 0;
					else return 0xfd; // custom normal

				}
				else
				{
					if (!p.special) return 0;
					else return 0xfe; // custom special
				}
			}
			return 0;

		}
	}
	__declspec(naked) void InitialSummonState()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x250]
			PUSH EAX
			CALL Dispatch_InitialSummonState
			TEST AL, AL
			JZ hook_end

			ADD ESP, 0x4
			MOV CL, BYTE PTR DS : [0x00a57808]
			POP EDI
			AND ECX, 0xFF
			POP ESI
			OR CH, AL
			POP EBP
			MOV WORD PTR DS : [0x00a57808] , CX

			PUSH 0x0059e0e1
			RET
		hook_end:
			POP EAX
			JMP[gInitialSummonStateTrampoline]
		}
	}
}
