#include "Predicate.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_HasEffectInHand(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			return Runtime::Registry::GetActivatableHandCards()[idx];
		}
	}
	__declspec(naked) void HasEffectInHand()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_HasEffectInHand
			TEST AL, AL
			POP EAX
			JZ hook_end
			PUSH 0x00568302
			RET
		hook_end :
			JMP[gHasEffectInHandTrampoline]
		}
	}
	__declspec(naked) void HasEffectInHand2()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_HasEffectInHand
			TEST AL, AL
			POP EAX
			JZ hook_end
			PUSH 0x005b8e1b
			RET
		hook_end :
			JMP[gHasEffectInHandTrampoline2]
		}
	}
}
