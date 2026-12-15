#include "../../SDK/Game/ZoneEffect.h"
#include "../../SDK/Game/Card.h"

namespace YGO
{
	ZoneEffect ZoneEffect::PermanentEffect(uint16_t sourceID, uint8_t param)
	{
		return ZoneEffect{ ZoneEffectType::Permanent, sourceID, param, 0 };
	}

	ZoneEffect ZoneEffect::TemporaryEffect(uint16_t sourceID, uint8_t duration)
	{
		return ZoneEffect{ ZoneEffectType::Temporary, sourceID, 0, duration };
	}
	ZoneEffect ZoneEffect::ControlChangeEffect(uint16_t sourceID, uint8_t newOwner)
	{
		return ZoneEffect{ ZoneEffectType::ControlChange, sourceID, newOwner, 0 };
	}
}