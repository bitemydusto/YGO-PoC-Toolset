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
