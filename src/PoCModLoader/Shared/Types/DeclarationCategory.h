#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class DeclarationCategory : uint8_t
	{
		Normal,
		Effect,
		ExtraRitual,
		Spell,
		Trap
	};
}