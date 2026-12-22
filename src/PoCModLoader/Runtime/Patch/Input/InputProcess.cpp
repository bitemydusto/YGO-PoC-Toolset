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

			CMP extraRunning, 0x1
			JE hook_extra
			CMP graveRunning, 0x1
			JGE hook_grave

			PUSH EAX
			MOVZX EAX, WORD PTR DS : [0x00a5780a] // Location of the committed action
			SHR EAX, 9
			CMP EAX, 0xc
			POP EAX
			JE hook_extra

			PUSH EAX
			MOVZX EAX, WORD PTR DS : [0x00a5780a]
			SHR EAX, 9
			CMP EAX, 0xe
			POP EAX
			JE hook_grave
		hook_end :
			JMP[gInputProcessTrampoline]
		hook_extra :
			MOV extraRunning, 0x1
			PUSH 0x005b8d84
			RET
		hook_grave :
			CALL ActivatableGraveEffect
			PUSH 0x005b8d92
			RET
		}
	}
}
