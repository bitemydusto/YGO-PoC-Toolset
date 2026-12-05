#include "Predicate.h"
#include "../../Registry/Registry.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_IsFlipMonster(uint16_t cardID)
		{
			for (const auto& id : Runtime::Registry::flipMonsters)
			{
				if (id == cardID)
				{
					return true;
				}
			}
			return false;
		}
	}
	__declspec(naked) void IsFlipMonster()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_IsFlipMonster
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x00567716
			RET
		hook_end :
			JMP[gIsFlipMonsterTrampoline]
		}
	}
}