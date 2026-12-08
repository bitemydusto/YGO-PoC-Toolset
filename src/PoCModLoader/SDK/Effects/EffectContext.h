#pragma once

#include <cstdint>
#include <vector>
#include "../Game/Card.h"
#include "../Game/Player.h"
#include "../../Shared/Types/Types.h"
#include "../Export.h"

namespace YGO
{
	class MOD_API Zone;

	class MOD_API EffectContext
	{
	public:
		EffectContext(void* block);

		Player sourcePlayer();
		Card sourceCard();
		Zone sourceZone();
		bool leavesAfterResolving();
		Shared::Types::ResponseWindow responseWindow();
		uint8_t zoneTargetCount();
		uint8_t cardTargetCount();
		std::vector<Card> targets();
		std::vector<Zone> targetZones();
		Zone eventZone();

		void AddTarget(Card card);
		void AddZoneTarget(Zone zone);

	private:
		void* _block = nullptr;
	};
}