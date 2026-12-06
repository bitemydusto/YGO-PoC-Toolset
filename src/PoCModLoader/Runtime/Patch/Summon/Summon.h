#pragma once

#include <cstdint>

namespace Runtime::Patch::Summon
{
	void Install();

	inline void* gSpecialSummonConditionTrampoline = nullptr;
	void SpecialSummonCondition();

	inline void* gNormalSummonConditionTrampoline = nullptr;
	void NormalSummonCondition();

	inline void* gInitialSummonStateTrampoline = nullptr;
	void InitialSummonState();

	inline void* gSummonStateTrampoline = nullptr;
	void SummonState();

	inline void* gNormalSummonTriggerTrampoline = nullptr;
	void NormalSummonTrigger();

	inline void* gSpecialSummonTriggerTrampoline = nullptr;
	inline void* gSpecialSummonTriggerTrampoline2 = nullptr;
	void SpecialSummonTrigger();
	void SpecialSummonTrigger2();

	inline void* gSummonMonsterTrampoline = nullptr;
	void SummonMonster();

	// Summon state machine of the monsters that are summoned from the extra deck with a custom procedure (state code 0xff)
	uint32_t __stdcall ExtraSummonState();
	// Fills the selection list with the extra deck monsters that can be summoned with a custom procedure
	void __stdcall LoadSelectionListExtra(uint32_t playerIdx);
}
