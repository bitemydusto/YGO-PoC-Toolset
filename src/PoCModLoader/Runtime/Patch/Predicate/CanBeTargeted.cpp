#include "Predicate.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../SDK/Game/Zone.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_UnTargetable(uint8_t side, uint8_t zone)
		{
			uint16_t cardIntID = Engine::Structures::Duel::getDuel()->players[side].cardZones[zone].card.GetIntID();
			auto condition = Runtime::Registry::GetUnTargetableConditions()[cardIntID];

			return condition && condition(YGO::Zone(side, zone));
		}
	}
	__declspec(naked) void CanBeTargeted()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0xc]
			PUSH DWORD PTR DS : [ESP + 0xc]
			CALL Dispatch_UnTargetable
			TEST AL, AL
			POP EAX
			JZ hook_end
			XOR EAX, EAX
			PUSH 0x0056c547
			RET
		hook_end :
			JMP[gCanBeTargetedTrampoline]
		}
	}
}
