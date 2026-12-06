#include "Summon.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/Interaction.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		uint8_t __stdcall Dispatch_SummonState(uint8_t stateCode)
		{
			if (stateCode == 0xff) return static_cast<uint8_t>(ExtraSummonState());
			if (stateCode == 0xfe)
			{
				auto& cardState = Runtime::Registry::GetCardSummonStates()[Engine::Functions::Interaction::GetLastCardUsed()];
				if (cardState.state) return static_cast<uint8_t>(cardState.state());
			}

			auto state = Runtime::Registry::GetSummonStates()[stateCode];
			if (state) return static_cast<uint8_t>(state());

			return 2; // Not found
		}
	}
	__declspec(naked) void SummonState()
	{
		__asm
		{
		hook:
			AND ECX, 0xFFFF
			PUSH EBX
			SHR ECX, 0x8
			PUSH EBP
			PUSH ESI
			PUSH ECX
			PUSH EAX
			PUSH ECX
			CALL Dispatch_SummonState
			CMP AL, 0x2
			JE hook_end

			ADD ESP, 0x8
			CMP AL, 0x0
			JE hook_0
		hook_1:
			AND WORD PTR DS : [0x00a57804] , 0xfffd
			MOV AL, 0x1
			JMP hook_out

		hook_0:
			XOR EAX, EAX

		hook_out:
			POP ESI
			POP EBP
			POP EBX
			ADD ESP, 0x234
			PUSH 0x0059eb1f
			RET

		hook_end:
			POP EAX
			POP ECX
			PUSH 0x0059def9
			RET
		}
	}
}
