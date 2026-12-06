#include "Predicate.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../SDK/Game/Zone.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_UnAffectedBySpells(uint8_t side, uint8_t zone)
		{
			uint16_t cardIntID = Engine::Structures::Duel::getDuel()->players[side].cardZones[zone].card.GetIntID();
			auto condition = Runtime::Registry::GetUnAffectedBySpellsConditions()[cardIntID];

			return condition && condition(YGO::Zone(side, zone));
		}
	}
	__declspec(naked) void IsUnaffectedBySpells()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0xc]
			PUSH DWORD PTR DS : [ESP + 0xc]
			CALL Dispatch_UnAffectedBySpells
			TEST AL, AL
			POP EAX
			JZ hook_end
			MOV EAX, 0x1
			PUSH 0x0056c504
			RET
		hook_end :
			JMP[gIsUnaffectedBySpellsTrampoline]
		}
	}
}
