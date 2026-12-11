#pragma once

#include <cstdint>
#include "Zone.h"

namespace YGO
{
	class BattleResultSide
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
	class BattleResult
	{
	public:
		BattleResult(void* result);

		BattleResultSide side(uint8_t index);

	private:
		void* result;
	};
}
