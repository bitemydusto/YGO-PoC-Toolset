#include "Predicate.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_HasInherentSpecialSummon(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			return Runtime::Registry::GetInherentSpecialSummons()[idx];
		}
	}
	__declspec(naked) void HasInherentSpecialSummon()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_HasInherentSpecialSummon
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x00567ab0
			RET
		hook_end :
			JMP[gHasInherentSpecialSummonTrampoline]
		}
	}
}
