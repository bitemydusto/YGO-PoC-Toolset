#include "Battle.h"
#include "../../Registry/EventRegistry.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		bool __stdcall Dispatch_CanMonsterAttack(uint8_t side, uint8_t zone)
		{
			for (const auto& condition : Runtime::Registry::GetCanMonsterAttackConditions())
			{
				if (!condition(side, zone)) return false;
			}
			return true; // Default to true if no conditions are registered
		}
	}
	__declspec(naked) void CanMonsterAttack()
	{
		__asm
		{
		hook:
			PUSHAD
			PUSH EBX
			PUSH EDI
			CALL Dispatch_CanMonsterAttack
			TEST AL, AL
			POPAD
			JNZ hook_end
			PUSH 0x0056b768 // If the hook returns false, jump to this address to prevent the monster from attacking
			RET
		hook_end :
			MOV CX, WORD PTR DS : [ECX + 0xa55d7a]
			PUSH 0x0056b775
			RET
		}
	}
}
