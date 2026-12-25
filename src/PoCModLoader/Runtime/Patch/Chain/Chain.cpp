#include "Chain.h"
#include "../Patches.h"

namespace Runtime::Patch::Chain
{
	void Install()
	{
		gSpellSpeedTrampoline = InstallHook(0x0057e06f, 5, SpellSpeed);
		gOnEffectActivatedTrampoline = InstallHook(0x0057ef00, 5, OnEffectActivated);
		gCorrectResponseWindowTrampoline = InstallHook(0x00597630, 5, CorrectResponseWindow);
		gCanSideStartChainTrampoline = InstallHook(0x00597a19, 6, CanSideStartChain);

		// Removes the original spell speed check on the side that starts the chain
		PatchBytes(0x005979d8, "\x90\x90\x90\x90\x90\x90", 6);

		gChainCardFromHandTrampoline = InstallHook(0x0059fd00, 6, ChainCardFromHand);
		gLeavesAfterResolvingTrampoline = InstallHook(0x005bbe10, 5, LeavesAfterResolving);
	}
}
