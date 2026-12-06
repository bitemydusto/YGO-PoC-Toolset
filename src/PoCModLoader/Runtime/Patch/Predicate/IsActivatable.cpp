#include "Predicate.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_IsActivatable(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			return Runtime::Registry::GetActivatableCards()[idx];
		}
	}
	__declspec(naked) void IsActivatable()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_IsActivatable
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x0056813b
			RET
		hook_end :
			JMP[gIsActivatableTrampoline]
		}
	}
}
