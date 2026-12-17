#pragma once

#include "../Game/Zone.h"
#include "../Export.h"

namespace YGO::Rule
{
	// For registering custom field negation rules
	// Don't call Card::IsNegated() inside it
	MOD_API void IsNegated(bool(*isNegates)(Zone zone));
}