#include "Predicate.h"
#include "../Patches.h"

namespace Runtime::Patch::Predicate
{
	void Install()
	{
		gCanBeRevivedTrampoline = InstallHook(0x00568bd8, 5, CanBeRevived);
		gIsFlipMonsterTrampoline = InstallHook(0x00567632, 5, IsFlipMonster);
		gIsActivatableTrampoline = InstallHook(0x00568042, 5, IsActivatable);
		gIsActivatableStTrampoline = InstallHook(0x005a0181, 5, IsActivatableSt);
		gHasInherentSpecialSummonTrampoline = InstallHook(0x00567a43, 5, HasInherentSpecialSummon);
		gHasEffectInHandTrampoline = InstallHook(0x005682e2, 5, HasEffectInHand);
		gHasEffectInHandTrampoline2 = InstallHook(0x005b8e10, 5, HasEffectInHand2);
		gCanBeTargetedTrampoline = InstallHook(0x0056c510, 6, CanBeTargeted);
		gIsUnaffectedBySpellsTrampoline = InstallHook(0x0056c460, 5, IsUnaffectedBySpells);
		gCanBeSpecialSummonedByEffectTrampoline = InstallHook(0x00570ac1, 5, CanBeSpecialSummonedByEffect);
	}
}