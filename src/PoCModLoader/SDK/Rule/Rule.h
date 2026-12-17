#pragma once

#include "../Game/Zone.h"

namespace YGO::Rule
{
	void IsNegated(bool(*isNegates)(Zone zone));
}