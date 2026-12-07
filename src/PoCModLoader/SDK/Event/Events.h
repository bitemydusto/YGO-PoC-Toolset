#pragma once

#include <cstdint>
#include "../../Shared/Types/Types.h"
#include "../Game/Zone.h"
#include "../../Shared/Structures/EffectBlock.h"

namespace YGO::Event
{
	using namespace Shared::Types;
	using namespace Shared::Structures;

	void OnPhase(Phase phase, void(*event)());
	void OnSummon(void(*event)(Zone zone));
	void OnEffectActivated(void(*event)(EffectBlock* source, uint8_t respondingSide));

	void StatModifier(void(*modifier)(Zone zone, uint32_t& atk, uint32_t& def));
}