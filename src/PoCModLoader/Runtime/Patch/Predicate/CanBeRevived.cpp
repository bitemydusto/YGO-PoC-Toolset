#include "Predicate.h"
#include "../../Registry/Registry.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_CanBeRevived(uint16_t cardID)
		{
			for (const auto& id : Runtime::Registry::unrevivableCards)
			{
				if (id == cardID)
				{
					return false;
				}
			}
			return true;
		}
	}
	__declspec(naked) void CanBeRevived()
	{
		__asm
		{
		hook:
			AND EAX, 0xfff
			PUSH EAX
			PUSH EAX
			CALL Dispatch_CanBeRevived
			TEST AL, AL
			POP EAX
			JNZ hook_end
			POP ESI
			MOV EAX, 0
			PUSH 0x00568bfa
			RET
		hook_end :
			JMP[gCanBeRevivedTrampoline]
		}
	}
}