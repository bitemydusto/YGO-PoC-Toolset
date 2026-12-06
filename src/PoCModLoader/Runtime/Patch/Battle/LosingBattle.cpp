#include "Battle.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Addresses/Data/GameState.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		bool __stdcall Dispatch_MonsterLosingBattle(uint32_t sideIdx, uint32_t zoneIdx, uint32_t* zone, uint32_t param4, uint32_t param5)
		{
			for (const auto& event : Runtime::Registry::GetMonsterLosingBattleEvents())
			{
				event(sideIdx, zoneIdx, zone);

				auto FUN_005984d0 = reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t)>(0x005984d0);
				FUN_005984d0(*reinterpret_cast<uint32_t*>(Engine::Addresses::Data::GameState::TURN_INFO) & 1, 0x15, param5);

				return true;
			}
			return false;
		}
	}
	__declspec(naked) void LosingBattle()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH DWORD PTR DS : [ESP + 0x18]
			PUSH DWORD PTR DS : [ESP + 0x18]
			CALL Dispatch_MonsterLosingBattle
			TEST AL, AL
			POP EAX
			JZ hook_end
			PUSH 0x00577f65
			RET
		hook_end :
			JMP[gLosingBattleTrampoline]
		}
	}
}
