#include "Event.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Action.h"

namespace Runtime::Patch::Event
{
	namespace
	{
		void __stdcall Dispatch_TurnedFaceDown(uint32_t side, uint32_t zone)
		{
			side &= 1;
			if (zone > 10) return;

			auto& z = Engine::Structures::Duel::getDuel()->players[side].cardZones[zone];
			for (int i = z.effectCount - 1; i >= 0; i--)
			{
				uint8_t type = z.zoneEffects[i].type & 0xf;
				uint8_t subType = z.zoneEffects[i].type >> 4;
				if (type == 0xe) Engine::Functions::Action::RemoveEffectEntity(side, zone, i);
				else if (type == 0xf)
				{
					if (subType == 1) Engine::Functions::Action::RemoveEffectEntity(side, zone, i);
				}
			}
		}
	}
	__declspec(naked) void OnCardSet()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EDX
			PUSH EDX
			PUSH EAX
			CALL Dispatch_TurnedFaceDown
			POP EDX
			POP EAX
		hook_end :
			JMP[gOnCardSetTrampoline]
		}
	}
}