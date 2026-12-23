#include "Battle.h"
#include "../../../Engine/Functions/CardProperty.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Battle
{
	namespace
	{
		bool __stdcall TriggerEffectOnBattleDamageInflicted(uint16_t cardID)
		{
			uint16_t idx = Engine::Functions::CardProperty::GetCardIntId(cardID);

			return Runtime::Registry::GetDamageInflictedTriggersCards()[idx];
		}
	}
	__declspec(naked) void OnBattleDamageInflicted()
	{
		__asm
		{
		hook:
			PUSHAD
			PUSHFD
			PUSH EAX
			CALL TriggerEffectOnBattleDamageInflicted
			TEST AL, AL
			POPFD
			POPAD
			JZ hook_end
			PUSH 0x005785d2
			RET

		hook_end :
			JMP[gOnBattleDamageInflictedTrampoline]
		}
	}
}