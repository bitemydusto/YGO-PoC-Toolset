#include "UI.h"
#include "../../../SDK/Game/Duel.h"
#include "../Summon/Summon.h"
#include "../Input/Input.h"

namespace Runtime::Patch::UI
{
	namespace
	{
		bool __stdcall Dispatch_SelectionListPopulation(uint16_t cardID, uint32_t playerIdx)
		{
			if (cardID == 0 && YGO::Duel::selectionListPopulationFunction)
			{
				YGO::Duel::selectionListPopulationFunction();
				return true;
			}
			return false;
		}
	}
	__declspec(naked) void SelectionListPopulation()
	{
		__asm
		{
		hook:
			PUSH EBX
			AND EBX, 0xFFFF
			PUSH ECX
			PUSH EDX
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x1c]
			PUSH EBX
			CALL Dispatch_SelectionListPopulation
			TEST AL, AL
			POP EAX
			POP EDX
			POP ECX
			POP EBX
			JZ hook_end

			MOV ESI, 0x4
			PUSH 0x0059c432
			RET
		hook_end :
			CMP EBX, 0x460
			JMP[gSelectionListPopulationTrampoline]
		}
	}
}