#pragma once

#include <cstdint>

namespace Runtime::Patch::Battle
{
	void Install();

	inline void* gAfterDamageCalculationTrampoline = nullptr;
	void AfterDamageCalculation();

	inline void* gLosingBattleTrampoline = nullptr;
	void LosingBattle();

	inline void* gCanMonsterAttackTrampoline = nullptr;
	void CanMonsterAttack();

	inline void* gValidAttackTargetTrampoline = nullptr;
	uint32_t __cdecl ValidAttackTarget(uint32_t attackerSide, uint32_t attackerZone, uint32_t targetSide, uint32_t targetZone);

	inline void* gStatChangeTrampoline = nullptr;
	void StatChange();

	inline void* gStatChangeEffectTrampoline = nullptr;
	void StatChangeEffect();

	inline void* gStatChangeEquipTrampoline = nullptr;
	void StatChangeEquip();

	inline void* gOnBattleDamageInflictedTrampoline = nullptr;
	void OnBattleDamageInflicted();

	inline void* gAttackDeclaredTrampoline = nullptr;
	void AttackDeclared();
}
