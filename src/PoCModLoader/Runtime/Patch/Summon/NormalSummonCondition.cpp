#include "Summon.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		// 0 = not found, 1 = can summon, 2 = cannot summon
		uint32_t __stdcall Dispatch_NormalSummonCondition(uint16_t cardID, uint32_t playerIdx)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			auto condition = Runtime::Registry::GetNormalSummonConditions()[idx];
			if (!condition) return 0;

			if (condition(static_cast<uint8_t>(playerIdx))) return 1;
			else return 2;
		}
	}
	__declspec(naked) void NormalSummonCondition()
	{
		__asm
		{
		hook:
			ADD ESP, 0x4
			PUSH EAX
			PUSH ESI
			AND EAX, 0xFFF
			PUSH EAX
			CALL Dispatch_NormalSummonCondition
			CMP AL, 0x0
			JZ hook_end
			CMP AL, 0x1
			JNZ hook_cannot
		hook_can:
			POP EAX
			PUSH 0x005aad71
			RET
		hook_cannot:
			POP EAX
			MOV EAX, 0x0
			PUSH 0x005aadb1
			RET
		hook_end:
			POP EAX
			SUB ESP, 0x4
			JMP[gNormalSummonConditionTrampoline]
		}
	}
}
