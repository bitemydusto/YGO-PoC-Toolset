#include "UI.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::UI
{
	namespace
	{
		bool __stdcall Dispatch_HandCardSelection(uint8_t side, uint16_t cardID)
		{
			if (cardID == 0 && YGO::Duel::handCardSelectionFilter)
			{
				return YGO::Duel::handCardSelectionFilter(YGO::Duel::getPlayer(side).SelectedCardInHand());
			}
			return true;
		}
	}
	__declspec(naked) void HandCardSelection()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			PUSH ESI
			CALL Dispatch_HandCardSelection
			TEST AL, AL
			POP EAX
			JNZ hook_end
			PUSH 0x005a9f15 // return 0
			RET

		hook_end :
			JMP[gHandCardSelectionTrampoline]
		}
	}
}