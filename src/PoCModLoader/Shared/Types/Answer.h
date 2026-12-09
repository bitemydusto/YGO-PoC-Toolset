#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class Answer : uint8_t
	{
		Yes = 0,
		No = 1
	};
	enum class Coin : uint8_t
	{
		Heads = 0,
		Tails = 1
	};
}