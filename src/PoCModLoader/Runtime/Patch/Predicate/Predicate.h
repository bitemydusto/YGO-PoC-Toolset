#pragma once

#include <cstdint>
#include "../../../Engine/Functions/CardProperty.h"

namespace Runtime::Patch::Predicate
{
	void Install();

	inline void* gCanBeRevivedTrampoline = nullptr;
	void CanBeRevived();

	inline void* gIsFlipMonsterTrampoline = nullptr;
	void IsFlipMonster();
}