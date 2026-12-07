#pragma once

#include <vector>
#include <string>
#include "Card.h"
#include "ZoneEffect.h"
#include "../../Shared/Types/Types.h"
#include "../Export.h"
#include "../Effects/EffectContext.h"

namespace YGO
{
	class MOD_API Player;

	class MOD_API Zone
	{
		using Position = Shared::Types::Position;
		using Location = Shared::Types::Location;

	public:
		Zone(uint8_t side, uint8_t index);

		bool isEmpty();
		Card card();
		bool faceUp();
		Position position();
		uint32_t currentATK();
		uint32_t currentDEF();
		uint8_t turnCounters();
		uint8_t deathCounters();

		uint16_t effectCount();
		std::vector<ZoneEffect> effects();
		void Target(EffectContext* context);
		void AddEffect(ZoneEffect* effect);
		void Set();
		void Flip(bool allowFlipTrigger = true);
		void ToggleFaceUp(bool allowFlipTrigger = true);
		void Destroy();
		void Banish();
		void ToHand();
		void ToDeck(bool top);
		void ShuffleIntoDeck();
		void AddOncePerTurnFlag();
		void AddCustomCounter(std::string counterName);
		void RemoveCustomCounter(std::string counterName);
		uint8_t GetCustomCounter(std::string counterName);

		bool CanBeTributed(const Player& tributeBy);
		bool UsedEffectThisTurn();
		void MarkForTribute();
		void MarkForFusion();
	private:
		uint8_t side;
		uint8_t index;
	};
}
