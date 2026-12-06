#include "Summon.h"
#include "../Patches.h"

namespace Runtime::Patch::Summon
{
	void Install()
	{
		gSpecialSummonConditionTrampoline = InstallHook(0x005aaeaf, 5, SpecialSummonCondition);
		gNormalSummonConditionTrampoline = InstallHook(0x005aac59, 7, NormalSummonCondition);
		gInitialSummonStateTrampoline = InstallHook(0x0059df41, 5, InitialSummonState);
		gSummonStateTrampoline = InstallHook(0x0059deed, 6, SummonState);
		gNormalSummonTriggerTrampoline = InstallHook(0x005ac08c, 5, NormalSummonTrigger);

		gSpecialSummonTriggerTrampoline = InstallHook(0x005ad62c, 5, SpecialSummonTrigger);
		// The original code installed SpecialSummonTrigger here as well and left SpecialSummonTrigger2 unused
		gSpecialSummonTriggerTrampoline2 = InstallHook(0x005ad13b, 5, SpecialSummonTrigger);

		gSummonMonsterTrampoline = InstallHook(0x005ad890, 6, SummonMonster);
	}
}
