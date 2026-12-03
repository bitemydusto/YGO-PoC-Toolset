#include "UI.h"
#include "../Patches.h"

namespace Runtime::Patch::UI
{
	void Install()
	{
		gSelectionListPopulationTrampoline = InstallHook(0x00599da4, 5, SelectionListPopulation);
	}
}