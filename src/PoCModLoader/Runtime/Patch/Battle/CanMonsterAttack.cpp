#include "Battle.h"
#include "../../Registry/EventRegistry.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		bool __stdcall Dispatch_CanMonsterAttack(uint8_t side, uint8_t zone)
		{
			auto _zone = YGO::Duel::getPlayer(side & 1).zone(zone);
			auto condition = Runtime::Registry::GetCanMonsterAttackConditions(_zone.card().id());
			if (condition)
			{
				if (!condition(_zone)) return false;
			}
			for (const auto& condition : Runtime::Registry::GetCanMonsterAttackConditions())
			{
				if (!condition(_zone)) return false;
			}
			return true; // Default to true if no conditions are registered
		}
	}
	__declspec(naked) void CanMonsterAttack()
	{
		__asm
		{
		hook:
			PUSHAD
			PUSH EDI
			PUSH EBX
			CALL Dispatch_CanMonsterAttack
			TEST AL, AL
			POPAD
			JNZ hook_end
			PUSH 0x0056b768 // If the hook returns false, jump to this address to prevent the monster from attacking
			RET
		hook_end :
			MOV CX, WORD PTR DS : [ECX + 0xa55d7a]
			PUSH 0x0056b775
			RET
		}
	}
}
