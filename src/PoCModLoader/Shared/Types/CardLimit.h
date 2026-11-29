#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class CardLimit : uint8_t
	{
		Forbidden = 0,
		Limited = 1,
		SemiLimited = 2,
		Unlimited = 3
	};
}