#pragma once

#include <cstdint>
#include "Zone.h"
#include "../Export.h"

namespace YGO
{
	class MOD_API BattleResultSide
	{
	public:
		BattleResultSide(void* result, void* resultSide, uint8_t index);

		Zone zone();
		bool isAttacker();
		bool isDestroyed();
		void setDestroyed(bool destroyed);
		uint16_t getDamage();
		void setDamage(uint16_t damage);

	private:
		void* result;
		void* resultSide;
		uint8_t index;
	};
	class MOD_API BattleResult
	{
	public:
		BattleResult(void* result);

		BattleResultSide side(uint8_t index);
		BattleResultSide attacker();
		BattleResultSide defender();
		bool isDirectAttack();

	private:
		void* result;
	};
}
