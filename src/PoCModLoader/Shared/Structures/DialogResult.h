#pragma once

#include <cstdint>
#include "../Types/Types.h"

namespace Shared::Structures
{
	using namespace Types;

	struct DialogResult
	{
		Answer Answer;
		CardType Type;
		Attribute Attribute;
		Position Position;
		Coin Coin;
		int OptionIndex;
	};
}