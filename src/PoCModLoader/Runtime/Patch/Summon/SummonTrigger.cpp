#include "Summon.h"
#include "../../Registry/CardFlags.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		bool __stdcall Dispatch_NormalSummonTrigger(uint16_t cardID, uint32_t summonParam)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);

			for (const auto& event : Runtime::Registry::GetNormalSummonCustomTriggers(idx))
			{
				uint32_t playerIdx = summonParam & 1;
				uint32_t zoneIdx = (summonParam >> 1) & 0x1F;
				event(YGO::Duel::getPlayer(playerIdx).zone(zoneIdx));
			}
			return Runtime::Registry::GetNormalSummonTriggerCards()[idx];
		}
		bool __stdcall Dispatch_FlipSummonTrigger(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);

			return Runtime::Registry::GetFlipSummonTriggerCards()[idx];
		}
		bool __stdcall Dispatch_SpecialSummonTrigger(uint16_t cardID, uint32_t summonParam)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);

			for (const auto& event : Runtime::Registry::GetSpecialSummonCustomTriggers(idx))
			{
				uint32_t playerIdx = summonParam & 1;
				uint32_t zoneIdx = (summonParam >> 1) & 0x1F;
				event(YGO::Duel::getPlayer(playerIdx).zone(zoneIdx));
			}
			return Runtime::Registry::GetSpecialSummonTriggerCards()[idx];
		}
	}
	__declspec(naked) void NormalSummonTrigger()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [0x00a55080]
			PUSH EAX
			CALL Dispatch_NormalSummonTrigger
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x005ac110
			RET
		hook_end :
			JMP[gNormalSummonTriggerTrampoline]
		}
	}
	__declspec(naked) void FlipSummonTrigger()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EAX
			CALL Dispatch_FlipSummonTrigger
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x005acce4
			RET
		hook_end :
			JMP[gFlipSummonTriggerTrampoline]
		}
	}
	__declspec(naked) void SpecialSummonTrigger()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [0x00a55080]
			PUSH EAX
			CALL Dispatch_SpecialSummonTrigger
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x005ad63a
			RET
		hook_end :
			JMP[gSpecialSummonTriggerTrampoline]
		}
	}
	__declspec(naked) void SpecialSummonTrigger2()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [0x00a55080]
			PUSH EAX
			CALL Dispatch_SpecialSummonTrigger
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x005ad149
			RET
		hook_end :
			JMP[gSpecialSummonTriggerTrampoline]
		}
	}
	// AX = card ID. Replaces the stock check that only creates cards 0x780 - 0x783 (tokens).
	// Real cards are numbered from 1, so instance number 0 means the card doesn't exist yet.
	__declspec(naked) void SummonCreatedCard()
	{
		__asm
		{
			CMP AX, 0x780
			JB not_token
			CMP AX, 0x783
			JBE create_card
		not_token:
			TEST DWORD PTR DS : [0x00a55088], 0x7F000000 // instance number of the card being summoned
			JZ create_card

			PUSH 0x005acfe6 // move an existing card (command 0x70)
			RET
		create_card :
			PUSH 0x005acf9b // create the card (command 0xA5)
			RET
		}
	}
}
