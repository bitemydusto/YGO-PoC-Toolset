#pragma once

#include <cstdint>
#include <vector>
#include "../Game/Card.h"

namespace YGO
{
	class EffectContext
	{
	public:
		EffectContext(void* block);

		uint8_t playerIdx();
		Card sourceCard();
		uint8_t& leavesAfterResolving();
		uint8_t targetCount();
		std::vector<Card> targets();

		void AddTarget(Card card);

	private:
		void* _block = nullptr;
	};
}