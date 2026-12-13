#include "Render.h"
#include "../Patches.h"

namespace Runtime::Patch::Render
{
	void Install()
	{
		gZoneOverlayTrampoline = InstallHook(0x00419e79, 5, ZoneOverlay);
	}
}
