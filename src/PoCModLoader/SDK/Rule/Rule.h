#pragma once

#include "../Game/Zone.h"
#include "../Export.h"

namespace YGO::Rule
{
	// For registering custom field negation rules
	// Don't call Zone::IsNegated() inside it
	MOD_API void IsNegated(bool(*isNegates)(Zone zone));

	// For registering custom attack target rules
	// Return false to make the target invalid, or true to continue with the game's own check
	// Only read the game's state inside it, because it's called many times and also for the AI
	MOD_API void IsValidAttackTarget(bool(*isValid)(Zone attacker, Zone target));
}