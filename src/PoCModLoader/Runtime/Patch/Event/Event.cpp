#include "Event.h"
#include "../Patches.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Event
{
	void Install()
	{
		gPhaseTrampoline = InstallHook(0x00404970, 5, Phase);
		gSentToGraveTrampoline = InstallHook(0x00576f26, 5, SentToGrave);
		gSentToGraveTrampoline2 = InstallHook(0x00577d4b, 5, SentToGrave2);
		gBanishOnLeavingFieldTrampoline = InstallHook(0x00576b58, 7, BanishOnLeavingField);
		gCardLeavingFieldTrampoline = InstallHook(0x00576a80, 5, CardLeavingField);
		gOnCardSetTrampoline = InstallHook(0x0056af9b, 5, OnCardSet);
		gEffectResolveTrampoline = InstallHook(0x0059de50, 5, OnEffectResolve);
		PatchCall(0x004091ce, AddMovedCard);
		PatchJump(0x0040d388, 6, MoveAnimation);

		// Both are end phase events, they run before the events registered by the mods
		Runtime::Registry::RegisterPhaseEvent(Shared::Types::Phase::EndPhase, ReturnSpiritsToHand);
		Runtime::Registry::RegisterPhaseEvent(Shared::Types::Phase::EndPhase, ResetSpecialFlags, true);

		Runtime::Registry::RegisterSummonEvent(OnSummon);
		Runtime::Registry::RegisterAfterDamageCalculation(AfterDamageCalculation);

		// Allow command 0x87 to remove zone effect type 0xe and 0xf
		Patch::PatchBytes(0x0056ad00, "\x0f", 1);
	}
}
