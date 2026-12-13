#pragma once

#include <cstdint>

namespace Runtime::Patch::Effect
{
	void Install();

	// Make the game read the effect script table from the registry instead of its own table
	void CardEffectScript1();
	void CardEffectScript2();
	void CardEffectScript3();
	void CardEffectScript4();
	void CardEffectScript5();
	void CardEffectScript6();
	void CardEffectScript7();
	void CardEffectScript8();
	void CardEffectScript9();
	void CardEffectScript10();
	void CardEffectScript11();

	// Replacements of the game's functions
	int __cdecl GetEffectScriptIndex(uint32_t cardIntID);
	uint32_t __cdecl GetNumOfFusionReqs(uint32_t cardIntID);
	int __cdecl GetFusionMaterial(uint32_t cardIntID, uint32_t materialIndex);
	int __cdecl CanFuse(uint32_t player, uint32_t fusionIntID, uint16_t* out);
}
