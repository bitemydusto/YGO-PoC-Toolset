#include "Battle.h"
#include "../../Registry/EventRegistry.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Battle
{
	// Replaces the start of the game's attack target check, so it covers the player, the AI, replays and Shift
	uint32_t __cdecl ValidAttackTarget(uint32_t attackerSide, uint32_t attackerZone, uint32_t targetSide, uint32_t targetZone)
	{
		auto attacker = YGO::Duel::getPlayer(attackerSide & 1).zone(attackerZone);
		auto target = YGO::Duel::getPlayer(targetSide & 1).zone(targetZone);

		// The game also asks about empty zones, which are never valid
		if (target.isEmpty()) return 0;

		for (const auto& condition : Runtime::Registry::GetValidAttackTargetConditions())
		{
			if (!condition(attacker, target)) return 0;
		}

		using OriginalCheck = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t);
		return reinterpret_cast<OriginalCheck>(gValidAttackTargetTrampoline)(attackerSide, attackerZone, targetSide, targetZone);
	}
}
