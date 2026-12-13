#include "Event.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Event
{
	namespace
	{
		bool __stdcall Dispatch_BanishOnLeavingField(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			return Runtime::Registry::GetBanishOnLeavingFieldCards()[idx];
		}
	}
	__declspec(naked) void BanishOnLeavingField()
	{
		__asm
		{
		hook:
			ADD ESP, 0x4
			PUSH EAX
			AND EAX, 0xFFFF
			PUSH EAX
			CALL Dispatch_BanishOnLeavingField
			TEST AL, AL
			POP EAX
			JZ hook_end

			OR EBX, 0x10000
		hook_end :
			SUB ESP, 0x4
			JMP[gBanishOnLeavingFieldTrampoline]
		}
	}
}
