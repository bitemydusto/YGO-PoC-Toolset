#include "Effect.h"
#include "../Patches.h"
#include "../../Registry/EffectScripts.h"
#include "../../../Engine/Addresses/Data/GameState.h"

namespace Runtime::Patch::Effect
{
	void Install()
	{
		// Point the game to the registry's effect script table
		uint32_t tableAddress = reinterpret_cast<uint32_t>(Runtime::Registry::GetEffectScripts());
		PatchBytes(Engine::Addresses::Data::GameState::EFFECT_SCRIPT_LIST, &tableAddress, sizeof(tableAddress));

		InstallHook(0x0059dc13, 7, CardEffectScript1);
		InstallHook(0x0059dc62, 7, CardEffectScript2);
		InstallHook(0x0059dce2, 7, CardEffectScript3);
		InstallHook(0x0059dd4f, 6, CardEffectScript4);
		InstallHook(0x0059ddef, 7, CardEffectScript5);
		InstallHook(0x0059de2f, 7, CardEffectScript6);
		InstallHook(0x0059de6c, 7, CardEffectScript7);
		InstallHook(0x005b3e4c, 7, CardEffectScript8);
		InstallHook(0x005bb1f1, 7, CardEffectScript9);
		InstallHook(0x005bb316, 7, CardEffectScript10);
		InstallHook(0x005bba21, 7, CardEffectScript11);

		PatchCall(0x0059dbfd, GetEffectScriptIndex);
		PatchCall(0x0059dc53, GetEffectScriptIndex);
		PatchCall(0x0059dcd3, GetEffectScriptIndex);
		PatchCall(0x0059dd3d, GetEffectScriptIndex);
		PatchCall(0x0059ddd9, GetEffectScriptIndex);
		PatchCall(0x0059de19, GetEffectScriptIndex);
		PatchCall(0x0059de59, GetEffectScriptIndex);
		PatchCall(0x005b3def, GetEffectScriptIndex);
		PatchCall(0x005bb1d0, GetEffectScriptIndex);
		PatchCall(0x005bb2f5, GetEffectScriptIndex);
		PatchCall(0x005bba12, GetEffectScriptIndex);

		PatchCall(0x0059be65, GetFusionMaterial);
		PatchCall(0x00591578, GetNumOfFusionReqs);
		PatchCall(0x00591640, GetNumOfFusionReqs);
		PatchCall(0x005922cc, GetNumOfFusionReqs);
		PatchCall(0x0059bde6, GetNumOfFusionReqs);
		PatchCall(0x005805f3, CanFuse);
		PatchCall(0x005922b2, CanFuse);
		PatchCall(0x0059c190, CanFuse);
	}
}
