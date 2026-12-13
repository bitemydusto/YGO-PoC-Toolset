#pragma once

#include <cstdint>

namespace Runtime::Patch::Render
{
	void Install();

	inline void* gZoneOverlayTrampoline = nullptr;
	void ZoneOverlay();
}
