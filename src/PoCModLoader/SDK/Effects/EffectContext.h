#pragma once

#include <cstdint>
#include <vector>
#include "../Game/Card.h"
#include "../../Shared/Types/Types.h"

namespace YGO
{
	class EffectContext
	{
	public:
		EffectContext(void* block);

		uint8_t playerIdx();
		Card sourceCard();
		Zone sourceZone();
		uint8_t& leavesAfterResolving();
		Shared::Types::ResponseWindow responseWindow();
		uint8_t targetCount();
		std::vector<Card> targets();
		std::vector<Zone> targetZones();
		Card eventCard();

		void AddTarget(Card card);

	private:
		void* _block = nullptr;
	};
}