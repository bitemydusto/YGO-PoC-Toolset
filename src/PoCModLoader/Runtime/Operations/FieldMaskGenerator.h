#pragma once

#include <cstdint>

namespace Runtime::Operations
{
	struct FieldMaskGenerator
	{
		bool zones[2][11] = {};

		uint32_t GenerateMask()
		{
			uint32_t mask = 0;
			for (int i = 0; i < 11; i++)
			{
				if (zones[0][i]) mask |= (1 << i);
				if (zones[1][i]) mask |= (1 << (i + 16));
			}
			return mask;
		}
	};
}