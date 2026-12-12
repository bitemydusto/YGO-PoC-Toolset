#include "Event.h"
#include "../../Registry/EventRegistry.h"
#include "../../../SDK/Game/Duel.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Event
{
	namespace
	{
		bool __stdcall Dispatch_CardLeavingField(uint32_t side, uint32_t zone, uint32_t* dest, uint32_t* action, uint32_t* effectIntID)
		{
			for (const auto& event : Runtime::Registry::GetCardLeavingFieldEvents())
			{
				auto destination = *(Shared::Types::Location*)dest;
				bool destroy = (*action & 2) != 0;
				bool banish = (*action & 0x10000) != 0;
				bool skip = event(YGO::Duel::getPlayer(side).zone(zone), destination, destroy, banish, Engine::Functions::CardProperty::GetCardId(*effectIntID));

				*dest = (uint32_t)destination;
				destroy ? *action |= 2 : *action &= ~2u;
				banish ? *action |= 0x10000 : *action &= ~0x10000u;

				if (skip) return true;
			}
			return false;
		}
	}
	__declspec(naked) void CardLeavingField()
	{
		__asm
		{
		hook:
			PUSH EAX
			LEA EAX, [ESP + 0x18]
			PUSH EAX
			LEA EAX, [ESP + 0x18]
			PUSH EAX
			LEA EAX, [ESP + 0x18]
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH DWORD PTR DS : [ESP + 0x18]
			CALL Dispatch_CardLeavingField
			TEST AL, AL
			POP EAX
			JZ hook_end
			XOR EAX, EAX
			PUSH 0x00576e75
			RET
		hook_end :
			JMP[gCardLeavingFieldTrampoline]
		}
	}
}
