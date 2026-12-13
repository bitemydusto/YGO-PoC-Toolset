#include "Battle.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		bool Dispatch(Runtime::Registry::StatChange* table, uint16_t cardID, uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);
			auto statChange = table[idx];
			if (!statChange) return false;

			statChange(statAddress, playerIdx, zoneIdx);
			return true;
		}
		bool __stdcall Dispatch_StatChange(uint16_t cardID, uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
		{
			return Dispatch(Runtime::Registry::GetStatChanges(), cardID, statAddress, playerIdx, zoneIdx);
		}
		bool __stdcall Dispatch_StatChangeEffect(uint16_t cardID, uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
		{
			return Dispatch(Runtime::Registry::GetStatChangeEffects(), cardID, statAddress, playerIdx, zoneIdx);
		}
		bool __stdcall Dispatch_StatChangeEquip(uint16_t cardID, uint32_t statAddress, uint32_t playerIdx, uint32_t zoneIdx)
		{
			return Dispatch(Runtime::Registry::GetStatChangeEquips(), cardID, statAddress, playerIdx, zoneIdx);
		}
	}
	__declspec(naked) void StatChange()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH EDI
			PUSH DWORD PTR DS : [ESP + 68]
			PUSH ESP
			PUSH EAX
			CALL Dispatch_StatChange
			TEST AL, AL
			POP EAX
			JZ hook_end

			MOV EAX, 0x0056df89
			JMP EAX
		hook_end :
			JMP[gStatChangeTrampoline]
		}
	}
	__declspec(naked) void StatChangeEffect()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x4C]
			PUSH DWORD PTR DS : [ESP + 0x4C]
			PUSH ESP
			PUSH EAX
			CALL Dispatch_StatChangeEffect
			TEST AL, AL
			POP EAX
			JZ hook_end
			MOV EAX, 0x0056f083
			JMP EAX
		hook_end :
			JMP[gStatChangeEffectTrampoline]
		}
	}
	__declspec(naked) void StatChangeEquip()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x4C]
			PUSH DWORD PTR DS : [ESP + 0x4C]
			PUSH ESP
			PUSH EAX
			CALL Dispatch_StatChangeEquip
			TEST AL, AL
			POP EAX
			JZ hook_end
			MOV EAX, 0x0056f083
			JMP EAX
		hook_end :
			JMP[gStatChangeEquipTrampoline]
		}
	}
}
