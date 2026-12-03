#pragma once

#include <vector>
#include <cstdint>

namespace Runtime::Registry
{
	inline std::vector<uint16_t> unrevivableCards;

	void RegisterUnRevivable(uint16_t cardID);
}