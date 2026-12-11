#include "../../SDK/Game/ZoneEffect.h"
#include "../../SDK/Game/Card.h"

namespace YGO
{
	PermanentEffect::PermanentEffect(uint16_t sourceID)
	{
		this->sourceID = sourceID;
	}
	TemporaryEffect::TemporaryEffect(uint16_t sourceID, uint8_t duration)
	{
		this->sourceID = sourceID;
		this->duration = duration;
	}
	CounterEffect::CounterEffect(uint16_t sourceID, uint8_t count)
	{
		this->sourceID = sourceID;
		this->count = count;
	}
}