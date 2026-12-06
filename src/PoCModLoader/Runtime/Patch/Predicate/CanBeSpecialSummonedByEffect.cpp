#include "Predicate.h"
#include "../../Registry/CardFlags.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		// 0 = cannot be special summoned, 1 = can be special summoned, 2 = not registered
		uint32_t __stdcall Dispatch_CanBeSpecialSummonedByEffect(uint16_t cardIntID)
		{
			uint8_t state = Runtime::Registry::GetCanBeSpecialSummonedByEffect()[cardIntID & 0xfff];
			if (state == 1) return 1;
			if (state == 2) return 0;

			if (Engine::Functions::CardProperty::GetCardSubType(cardIntID) == static_cast<uint32_t>(Shared::Types::CardSubType::FUSION)) return 1; // A "fix" to the original logic. I think it should work like this.
			return 2;
		}
	}
	__declspec(naked) void CanBeSpecialSummonedByEffect()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x10]
			CALL Dispatch_CanBeSpecialSummonedByEffect
			CMP EAX, 0x2
			JE hook_end
			ADD ESP, 0x4
			PUSH 0x00570af9
			RET
		hook_end :
			POP EAX
			JMP[gCanBeSpecialSummonedByEffectTrampoline]
		}
	}
}
