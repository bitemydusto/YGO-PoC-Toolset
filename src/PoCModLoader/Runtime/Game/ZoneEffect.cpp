#include "../../SDK/Game/ZoneEffect.h"
#include "../../SDK/Game/Card.h"

namespace YGO
{
	PermanentEffect::PermanentEffect(uint16_t sourceID, uint8_t param)
	{
		this->_sourceID = sourceID;
		this->_param = param;
	}
	uint16_t PermanentEffect::sourceID() const
	{
		return this->_sourceID;
	}
	uint8_t PermanentEffect::param() const
	{
		return this->_param;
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
}