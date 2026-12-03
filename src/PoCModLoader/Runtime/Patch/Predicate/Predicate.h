#pragma once

#include <cstdint>

namespace Runtime::Patch::Predicate
{
	void Install();

	inline void* gCanBeRevivedTrampoline = nullptr;
	void CanBeRevived();
}