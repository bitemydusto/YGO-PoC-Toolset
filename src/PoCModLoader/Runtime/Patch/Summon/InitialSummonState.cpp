#include "Summon.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../Engine/Functions/Interaction.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		uint8_t __stdcall Dispatch_InitialSummonState(uint16_t cardID, uint32_t summonType)
		{
			if (Engine::Functions::Interaction::GetSelectedLocation() == static_cast<uint8_t>(Shared::Types::Location::EXTRA)) return 0xff;

			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);

			auto& cardState = Runtime::Registry::GetCardSummonStates()[idx];
			if (cardState.state)
			{
				if (summonType == 0 && cardState.useDefaultNS) return 0;
				return 0xfe;
			}

			auto& initialState = Runtime::Registry::GetInitialSummonStates()[idx];
			if (initialState.registered)
			{
				if (summonType == 0 && initialState.useDefaultNS) return 0;
				return initialState.stateCode;
			}
			return 0;
		}
	}
	__declspec(naked) void InitialSummonState()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x250]
			PUSH EAX
			CALL Dispatch_InitialSummonState
			TEST AL, AL
			JZ hook_end

			ADD ESP, 0x4
			MOV CL, BYTE PTR DS : [0x00a57808]
			POP EDI
			AND ECX, 0xFF
			POP ESI
			OR CH, AL
			POP EBP
			MOV WORD PTR DS : [0x00a57808] , CX

			PUSH 0x0059e0e1
			RET
		hook_end:
			POP EAX
			JMP[gInitialSummonStateTrampoline]
		}
	}
}
