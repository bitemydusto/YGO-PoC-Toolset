#pragma once

#include <cstdint>
#include "../../Shared/Types/Types.h"
#include "../Game/Zone.h"
#include "../../Shared/Structures/EffectBlock.h"
#include "../Game/BattleResult.h"
#include "../Effects/EffectContext.h"

namespace YGO::Event
{
	using namespace Shared::Types;
	using namespace Shared::Structures;

	MOD_API void OnPhase(Phase phase, void(*event)());
	MOD_API void OnSummon(void(*event)(Zone zone));
	MOD_API void OnSpecialSummon(void(*event)(Zone zone));
	MOD_API void OnEffectActivated(void(*event)(EffectContext* ctx, uint8_t respondingSide));
	MOD_API void AfterDamageCalculation(void(*event)());
	// Returns true if the rest of the stock checks should be skipped, false otherwise
	MOD_API void OnCardLeavingField(bool(*event)(Zone zone, Location& destination, bool& destroy, uint16_t sourceCardID));
}