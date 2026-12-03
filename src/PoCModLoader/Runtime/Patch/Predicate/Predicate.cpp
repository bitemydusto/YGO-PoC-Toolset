#include "Predicate.h"
#include "../Patches.h"

namespace Runtime::Patch::Predicate
{
	void Install()
	{
		gCanBeRevivedTrampoline = InstallHook(0x00568bd8, 5, CanBeRevived);
	}
}