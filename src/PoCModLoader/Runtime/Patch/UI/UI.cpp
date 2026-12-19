#include "UI.h"
#include "../Patches.h"

namespace Runtime::Patch::UI
{
	void Install()
	{
		gSelectionListPopulationTrampoline = InstallHook(0x00599da4, 5, SelectionListPopulation);
		gHandCardSelectionTrampoline = InstallHook(0x005a9de6, 5, HandCardSelection);
		PatchFunction(0x0043acd0, BuildDeclarationList);
	}
}