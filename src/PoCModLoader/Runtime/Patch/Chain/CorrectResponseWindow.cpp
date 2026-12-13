#include "Chain.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Chain
{
	namespace
	{
		bool __stdcall Dispatch_ResponseWindow(uint8_t side, uint16_t cardIntID, uint8_t responseWindow)
		{
			for (const auto& window : *Runtime::Registry::GetResponseWindows(cardIntID))
			{
				if (window == 0x3f) return true;
				if (window == responseWindow) return true;
			}
			return false;
		}
	}
	__declspec(naked) void CorrectResponseWindow()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x10]
			PUSH DWORD PTR DS : [ESP + 0x10]
			PUSH DWORD PTR DS : [ESP + 0x10]
			CALL Dispatch_ResponseWindow
			TEST AL, AL
			POP EAX
			JZ hook_end
			MOV EAX, 1
			PUSH 0x00597698
			RET
		hook_end :
			JMP[gCorrectResponseWindowTrampoline]
		}
	}
}
