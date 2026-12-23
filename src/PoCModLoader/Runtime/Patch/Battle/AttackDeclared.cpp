#include "Battle.h"
#include "../../Registry/EventRegistry.h"
#include "../../../SDK/Game/Duel.h"
#include "../../../Engine/Structures/BattleResult.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		void __stdcall Dispatch_AttackDeclared()
		{
			auto battleResult = YGO::Duel::BattleResult();

			for (const auto& event : Runtime::Registry::GetAttackDeclaredEvents())
				event(battleResult.attacker().zone(), battleResult.defender().zone(), battleResult.isDirectAttack());
		}
	}
	__declspec(naked) void AttackDeclared()
	{
		__asm
		{
		hook:
			PUSHAD
			CALL Dispatch_AttackDeclared
			POPAD
		hook_end:
			JMP[gAttackDeclaredTrampoline]
		}
	}
}