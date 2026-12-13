#include "UI.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::UI
{
	namespace
	{
		bool __stdcall Dispatch_HandCardSelection(uint8_t side)
		{
			if (YGO::Duel::handCardSelectionFilter)
			{
				return YGO::Duel::handCardSelectionFilter(YGO::Duel::getPlayer(side).SelectedCardInHand());
			}
			return true; // shouldn't happen, but just in case
		}
	}
	__declspec(naked) void HandCardSelection()
	{
		__asm
		{
		hook:
			TEST AX, AX
			JNZ hook_end

			PUSH EAX
			PUSH ESI
			CALL Dispatch_HandCardSelection
			TEST AL, AL
			POP EAX
			JZ hook_null
			PUSH 0x005a9e53 // fall through
			RET
		hook_null:
			PUSH 0x005a9f15 // return 0
			RET
		hook_end :
			JMP[gHandCardSelectionTrampoline]
		}
	}
}