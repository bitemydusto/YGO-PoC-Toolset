#include "Chain.h"
#include "../../Registry/CardFlags.h"

namespace Runtime::Patch::Chain
{
	// Replaces the start of the game's check for sending a resolved card to the graveyard (1 = leaves, 0 = stays)
	int __cdecl LeavesAfterResolving(Engine::Structures::EffectBlock* block)
	{
		// 0x2 = activation negated, 0x4 = effect negated, 0x8 = forced to leave
		bool negatedOrForced = (block->flags & 0xE) != 0;
		if (!negatedOrForced && Runtime::Registry::GetStaysAfterResolutionCards()[block->GetIntID()]) return 0;

		using OriginalCheck = int(__cdecl*)(Engine::Structures::EffectBlock*);
		return reinterpret_cast<OriginalCheck>(gLeavesAfterResolvingTrampoline)(block);
	}
}
