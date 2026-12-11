#include "../../SDK/Game/ZoneEffect.h"
#include "../../SDK/Game/Card.h"

namespace YGO
{
	PermanentEffect::PermanentEffect(uint16_t sourceID)
	{
		this->_sourceID = sourceID;
	}
	uint16_t PermanentEffect::sourceID() const
	{
		return this->_sourceID;
	}
	TemporaryEffect::TemporaryEffect(uint16_t sourceID, uint8_t duration)
	{
		this->_sourceID = sourceID;
		this->_duration = duration;
	}
	uint16_t TemporaryEffect::sourceID() const
	{
		return this->_sourceID;
	}
	uint8_t TemporaryEffect::duration()	const
	{
		return this->_duration;
	}
	CounterEffect::CounterEffect(uint16_t sourceID, uint8_t count)
	{
		this->_sourceID = sourceID;
		this->_count = count;
	}
	uint16_t CounterEffect::sourceID() const
	{
		return this->_sourceID;
	}
	uint8_t CounterEffect::count() const
	{
		return this->_count;
	}
}