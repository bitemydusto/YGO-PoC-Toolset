#include "../../SDK/Game/ZoneEffect.h"
#include "../../SDK/Game/Card.h"

namespace YGO
{
	PermanentEffect::PermanentEffect(Card* source)
	{
		this->source = source;
	}
	TemporaryEffect::TemporaryEffect(Card* source, uint8_t duration)
	{
		this->source = source;
		this->duration = duration;
	}
	CounterEffect::CounterEffect(Card* source, uint8_t count)
	{
		this->source = source;
		this->count = count;
	}
}