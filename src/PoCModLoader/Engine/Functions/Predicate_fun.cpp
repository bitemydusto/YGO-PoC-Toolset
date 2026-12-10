#include "Predicate.h"
#include "../Addresses/Functions/Predicate.h"

namespace Engine::Functions::Predicate
{
	bool CanBeTargeted(uint8_t side, uint8_t zone)
	{
		return reinterpret_cast<bool(__cdecl*)(uint32_t, uint32_t)>(Addresses::Functions::Predicate::CanBeTargeted)(side, zone);
	}
}