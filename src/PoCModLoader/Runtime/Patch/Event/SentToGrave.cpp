#include "Event.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Event
{
	namespace
	{
		bool __stdcall Dispatch_SentToGrave(uint16_t cardID, uint32_t playerIdx, uint32_t zoneIdx)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			auto& trigger = Runtime::Registry::GetSentToGraveTriggers()[idx];
			if (!trigger.registered) return false;

			if (trigger.event != nullptr)
			{
				auto zone = YGO::Duel::getPlayer(playerIdx).zone(zoneIdx);
				trigger.event(zone);
				return false;
			}
			else
			{
				return true;
			}
		}
	}
	bool __stdcall Dispatch_DestroyedByBattle(uint16_t cardID, uint32_t playerIdx, uint32_t zoneIdx)
	{
		uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID) & 0xFFF;
		auto& trigger = Runtime::Registry::GetDestroyedByBattleTriggers()[idx];
		if (!trigger.registered)
			return Dispatch_SentToGrave(cardID, playerIdx, zoneIdx);   // "sent to GY" also covers battle

		if (trigger.event != nullptr)
		{
			auto zone = YGO::Duel::getPlayer(playerIdx).zone(zoneIdx);
			trigger.event(zone);
			return false;
		}
		return true;
	}
	__declspec(naked) void SentToGrave()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH EDI
			PUSH EAX
			CALL Dispatch_SentToGrave
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x00577080
			RET
		hook_end :
			JMP[gSentToGraveTrampoline]
		}
	}
	__declspec(naked) void SentToGrave2()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EBP          // zone index
			PUSH EDI          // side
			PUSH EAX          // card ID
			CALL Dispatch_DestroyedByBattle
			TEST AL, AL
			POP EAX
			JZ hook_end

			PUSH 0x00577e19
			RET
		hook_end :
			JMP[gSentToGraveTrampoline2]
		}
	}
}
