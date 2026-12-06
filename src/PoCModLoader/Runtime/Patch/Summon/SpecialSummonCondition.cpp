#include "Summon.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		bool __stdcall Dispatch_SpecialSummonCondition(uint16_t cardID, uint32_t playerIdx)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			auto condition = Runtime::Registry::GetSpecialSummonConditions()[idx];
			if (!condition) return false;

			return condition(static_cast<uint8_t>(playerIdx));
		}
	}
	__declspec(naked) void SpecialSummonCondition()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 8]
			PUSH EAX
			CALL Dispatch_SpecialSummonCondition
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x005ab148
			RET
		hook_end :
			JMP[gSpecialSummonConditionTrampoline]
		}
	}
}
