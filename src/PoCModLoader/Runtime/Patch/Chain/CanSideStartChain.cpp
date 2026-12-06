#include "Chain.h"
#include "../../../Engine/Functions/EffectInfo.h"
#include "../../../Engine/Functions/Interaction.h"

namespace Runtime::Patch::Chain
{
	namespace
	{
		bool __stdcall Dispatch_CanSideStartChain(uint16_t cardIntID, uint8_t side)
		{
			if (Engine::Functions::Interaction::GetTurnPlayer() != side && Engine::Functions::Effect::GetSpellSpeed(cardIntID) < 2) return false;

			return true; // Continue
		}
	}
	__declspec(naked) void CanSideStartChain()
	{
		__asm
		{
		hook:
			PUSH EAX
			AND EDI, 0xfff
			PUSH DWORD PTR DS : [ESP + 0x8]
			PUSH EDI
			CALL Dispatch_CanSideStartChain
			TEST AL, AL
			POP EAX
			JZ hook_end
			JMP[gCanSideStartChainTrampoline]
		hook_end :
			PUSH 0x00597a56
			RET
		}
	}
}
