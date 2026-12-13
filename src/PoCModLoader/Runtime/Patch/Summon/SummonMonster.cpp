#include "Summon.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Addresses/Data/GameState.h"
#include "../../../SDK/Game/Zone.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		void __stdcall Dispatch_OnMonsterSummon()
		{
			uint32_t summonParam = *reinterpret_cast<uint32_t*>(Engine::Addresses::Data::GameState::SUMMON_PARAM);
			uint8_t side = summonParam & 1;
			uint8_t zone = (summonParam >> 1) & 0x1F;

			for (const auto& event : Runtime::Registry::GetSummonEvents())
			{
				event(YGO::Zone(side, zone));
			}
		}
	}
	__declspec(naked) void SummonMonster()
	{
		__asm
		{
		hook:
			PUSH EAX
			CALL Dispatch_OnMonsterSummon
			POP EAX
		hook_end :
			JMP[gSummonMonsterTrampoline]
		}
	}
}
