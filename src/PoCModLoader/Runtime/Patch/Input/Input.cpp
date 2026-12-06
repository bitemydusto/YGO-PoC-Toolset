#include "Input.h"
#include "../Patches.h"

namespace Runtime::Patch::Input
{
	void Install()
	{
		gCardHoverTrampoline = InstallHook(0x005a0206, 5, CardHover);
		gInputProcessTrampoline = InstallHook(0x005b8da4, 7, InputProcess);
	}
}
