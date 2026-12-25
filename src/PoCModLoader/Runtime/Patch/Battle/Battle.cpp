#include "Battle.h"
#include "../Patches.h"

namespace Runtime::Patch::Battle
{
	void Install()
	{
		gStatChangeTrampoline = InstallHook(0x0056dde9, 5, StatChange);
		gStatChangeEffectTrampoline = InstallHook(0x0056e77a, 5, StatChangeEffect);
		gStatChangeEquipTrampoline = InstallHook(0x0056ec35, 5, StatChangeEquip);
		gAfterDamageCalculationTrampoline = InstallHook(0x00407aae, 5, AfterDamageCalculation);
		gLosingBattleTrampoline = InstallHook(0x00577c40, 6, LosingBattle);
		gCanMonsterAttackTrampoline = InstallHook(0x0056b76e, 7, CanMonsterAttack);
		gValidAttackTargetTrampoline = InstallHook(0x0056bd80, 5, ValidAttackTarget);
		gOnBattleDamageInflictedTrampoline = InstallHook(0x005785af, 5, OnBattleDamageInflicted);
		gAttackDeclaredTrampoline = InstallHook(0x005a21e3, 5, AttackDeclared);
	}
}
