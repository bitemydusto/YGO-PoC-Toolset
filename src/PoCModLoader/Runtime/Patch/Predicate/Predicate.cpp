#include "Predicate.h"
#include "../Patches.h"

namespace Runtime::Patch::Predicate
{
	void Install()
	{
		gCanBeRevivedTrampoline = InstallHook(0x00568bd8, 5, CanBeRevived);
		gIsFlipMonsterTrampoline = InstallHook(0x00567632, 5, IsFlipMonster);
	}
}