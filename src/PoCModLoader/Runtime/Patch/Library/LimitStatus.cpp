#include "Library.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Addresses/Data/Misc.h"

namespace Runtime::Patch::Library
{
	namespace
	{
		uint16_t __stdcall Dispatch_LimitStatus(uint16_t cardIntID)
		{
			uint16_t limit = Runtime::Registry::GetCardLimits()[cardIntID];
			uint8_t disallowBanned = *reinterpret_cast<uint8_t*>(Engine::Addresses::Data::Misc::DISALLOW_BANNED);
			if (limit == 0 && disallowBanned == 0) limit = 1; // If the card is banned, but the game is set to allow banned cards, treat it as limited instead

			return limit;
		}
	}
	__declspec(naked) void LimitStatus()
	{
		__asm
		{
		hook:
			CALL Dispatch_LimitStatus
			PUSH 0x005be234
			RET
		}
	}
}
