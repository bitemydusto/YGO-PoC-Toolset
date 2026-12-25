#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class CardSpellTrapType : uint8_t
	{
		NORMAL = 0,
		COUNTER = 1,
		FIELD = 2,
		EQUIP = 3,
		CONTINUOUS = 4,
		QUCKPLAY = 5,
		RITUAL = 6
	};
}
