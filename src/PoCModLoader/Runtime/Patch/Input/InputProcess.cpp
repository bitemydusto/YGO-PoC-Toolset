#include "Input.h"

namespace Runtime::Patch::Input
{
	__declspec(naked) void InputProcess()
	{
		__asm
		{
		hook:
			PUSH EAX
			MOV AL, BYTE PTR DS : [0x00a577fa] // Turn player
			XOR AL, BYTE PTR DS : [0x00a54e5c] // Local side
			TEST AL, 0x1
			POP EAX
			JNZ hook_end

			CMP BYTE PTR DS : [0x00a55048] , 0xc
			JE hook_extra
			CMP extraRunning, 0x1
			JE hook_extra
			CMP BYTE PTR DS : [0x00a55048] , 0xe
			JE hook_grave
			CMP graveRunning, 0x1
			JGE hook_grave
		hook_end:
			JMP[gInputProcessTrampoline]
		hook_extra:
			MOV extraRunning, 0x1
			PUSH 0x005b8d84
			RET
		hook_grave:
			call ActivatableGraveEffect
			PUSH 0x005b8d92
			RET
		}
	}
}
