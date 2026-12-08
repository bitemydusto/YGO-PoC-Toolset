#pragma once

#include <cstdint>
#include "../../Shared/Types/Types.h"
#include "../Game/Zone.h"
#include "../../Shared/Structures/EffectBlock.h"

namespace YGO::Event
{
	using namespace Shared::Types;
	using namespace Shared::Structures;

	MOD_API void OnPhase(Phase phase, void(*event)());
	MOD_API void OnSummon(void(*event)(Zone zone));
	MOD_API void OnEffectActivated(void(*event)(EffectBlock* source, uint8_t respondingSide));
}