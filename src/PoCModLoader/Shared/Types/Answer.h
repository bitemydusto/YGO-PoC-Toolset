#pragma once

#include <cstdint>

namespace Shared::Types
{
	enum class Answer : uint8_t
	{
		No = 0,
		Yes = 1
	};
	enum class Coin : uint8_t
	{
		Heads = 0,
		Tails = 1
	};
}