#pragma once

#include <cstdint>
#include "../../Shared/Types/Types.h"
#include "../Game/Zone.h"
#include "../../Engine/Structures/EffectBlock.h"
#include "../Game/BattleResult.h"
#include "../Effect/EffectContext.h"

namespace YGO::Event
{
	using namespace Shared::Types;

	// Runs on player 0's computer only
	MOD_API void OnPhase(Phase phase, void(*event)());
	MOD_API void OnSummon(void(*event)(Zone zone));
	MOD_API void OnEffectActivated(void(*event)(EffectContext* ctx, uint8_t respondingSide));
	// Runs on both computers during online, which is necessary to change the battle result
	// Make sure to run SDK actions only on one side using Duel::IsLocalAuthority() or Duel::getLocalPlayer()
	MOD_API void AfterDamageCalculation(void(*event)());
	// The given functions should return true if the rest of the stock checks should be skipped, false otherwise
	MOD_API void OnCardLeavingField(bool(*event)(Zone zone, Location& destination, bool& destroy, bool& banish, uint16_t sourceCardID));
	MOD_API void OnAttackDeclared(void(*event)(Zone attacker, Zone target, bool directAttack));
}