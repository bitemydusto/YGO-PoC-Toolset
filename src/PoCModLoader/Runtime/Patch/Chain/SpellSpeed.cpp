#include "Chain.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Chain
{
	namespace
	{
		uint32_t __stdcall Dispatch_SpellSpeed(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			return Runtime::Registry::GetSpellSpeeds()[idx]; // 0 = default speed
		}
	}
	__declspec(naked) void SpellSpeed()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_SpellSpeed
			TEST EAX, EAX
			JZ hook_end

			CMP EAX, 0x1
			JE hook_1
			CMP EAX, 0x2
			JE hook_2
			CMP EAX, 0x3
			JE hook_3
			JMP hook_end
		hook_1 :
			POP EAX
			MOV EAX, 0x0057e09a
			JMP EAX
		hook_2 :
			POP EAX
			MOV EAX, 0x0057e0a2
			JMP EAX
		hook_3 :
			POP EAX
			POP EDI
			MOV EAX, 0x3
			POP ESI
			PUSH 0x0057e0a9
			RET
		hook_end :
			POP EAX
			JMP[gSpellSpeedTrampoline]
		}
	}
}
