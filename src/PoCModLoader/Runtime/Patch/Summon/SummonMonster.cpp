#include "Summon.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Addresses/Data/GameState.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Summon
{
	namespace
	{
		void __stdcall Dispatch_OnMonsterSummon()
		{
			if (!YGO::Duel::IsLocalAuthority()) return;
			uint32_t summonParam = *reinterpret_cast<uint32_t*>(Engine::Addresses::Data::GameState::SUMMON_PARAM);
			uint8_t side = summonParam & 1;
			uint8_t zoneIdx = (summonParam >> 1) & 0x1F;

			for (const auto& event : Runtime::Registry::GetSummonEvents())
			{
				auto zone = YGO::Duel::getPlayer(side).zone(zoneIdx);
				if (!zone.isEmpty())
				{
					event(zone);
				}
			}
		}
	}
	__declspec(naked) void SummonMonster()
	{
		__asm
		{
		hook:
			PUSHAD
			PUSHFD
			CALL Dispatch_OnMonsterSummon
			POPFD
			POPAD
		hook_end :
			JMP[gSummonMonsterTrampoline]
		}
	}
}
