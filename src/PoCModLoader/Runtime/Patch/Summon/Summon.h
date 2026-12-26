#pragma once

#include <cstdint>
#include "../../../SDK/CardBuilder/SummonDefinition.h"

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

	inline void* gFlipSummonTriggerTrampoline = nullptr;
	void FlipSummonTrigger();

	inline void* gSpecialSummonTriggerTrampoline = nullptr;
	inline void* gSpecialSummonTriggerTrampoline2 = nullptr;
	void SpecialSummonTrigger();
	void SpecialSummonTrigger2();

	inline void* gSummonMonsterTrampoline = nullptr;
	void SummonMonster();

	// Lets a special summon create any card on the field, not only the stock tokens
	void SummonCreatedCard();

	//// Called by InitialSummonState. Returns true if the summon is handled by a procedure.
	//bool BeginCustomSummon(bool fromExtra, uint16_t cardIntID, uint32_t summonType);
	//// Called by SummonState every tick. Returns true when the summon is finished.
	//bool RunCustomSummon();

	// Returns true when finished
	bool CustomSummon(uint8_t stateCode);

	YGO::SummonCondition GetSynchroCondition(uint16_t cardIntID, uint8_t side);
	YGO::SummonProcedure GetSynchroProcedure(uint16_t cardIntID, uint8_t side);
}
