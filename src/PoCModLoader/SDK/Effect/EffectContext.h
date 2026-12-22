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
		bool inOriginalLocation();
		Shared::Types::ResponseWindow responseWindow();
		uint8_t activationType();
		std::vector<Card> targets();
		std::vector<Zone> targetZones();
		bool zoneTargetStillValid(uint8_t index);	
		Zone eventZone();

		void AddTarget(Card card);
		void AddZoneTarget(Zone zone);
		void NegateActivation(bool destroy);
		// Chain the specified card's effect to the current effect
		void Chain(Card chainCard);
		void Chain(Card chainCard, Player chainedBy);

	private:
		void* _block = nullptr;
		uint8_t zoneTargetCount();
		uint8_t cardTargetCount();
	};
}