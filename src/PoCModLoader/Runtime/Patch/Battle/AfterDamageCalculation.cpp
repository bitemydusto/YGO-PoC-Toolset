#include "Battle.h"
#include "../../../SDK/Game/Duel.h"
#include "../../Registry/EventRegistry.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		void __stdcall Dispatch_AfterDamageCalculation()
		{
			if (!YGO::Duel::IsLocalAuthority) return;
			for (const auto& event : Runtime::Registry::GetAfterDamageCalculationEvents())
			{
				event();
			}
		}
	}
	__declspec(naked) void AfterDamageCalculation()
	{
		__asm
		{
		hook:
			CALL Dispatch_AfterDamageCalculation
		hook_end :
			JMP[gAfterDamageCalculationTrampoline]
		}
	}
}
