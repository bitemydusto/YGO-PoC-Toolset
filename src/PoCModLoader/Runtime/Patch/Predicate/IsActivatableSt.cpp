#include "Predicate.h"
#include "../../Registry/CardFlags.h"
#include "../../Registry/EffectScripts.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Interaction.h"
#include "../../../Shared/Structures/EffectBlock.h"

namespace Runtime::Patch::Predicate
{
	namespace
	{
		bool __stdcall Dispatch_IsActivatableSt(uint16_t _cardIntID, uint8_t zoneIdx)
		{
			using namespace Engine::Functions;

			uint8_t selectedSide = Interaction::GetSelectedSide();
			uint8_t turnPlayer = Interaction::GetTurnPlayer();
			uint8_t selectedZone = Interaction::GetSelectedZone();

			if (turnPlayer != selectedSide) return false;

			uint16_t cardIntID = _cardIntID & 0xfff;
			if (!Runtime::Registry::GetActivatableStCards()[cardIntID]) return false;

			Shared::Structures::EffectBlock block;
			block.BuildId(cardIntID);
			block.BuildProperties(selectedSide, selectedZone, 0, 0, 0);
			block.BuildFlags(0, 0, Engine::Structures::Duel::getDuel()->players[selectedSide].cardZones[selectedZone].card.GetInstance(), 0);

			uint8_t nullBlock[32] = {};

			auto condition = reinterpret_cast<bool(__cdecl*)(unsigned int*, unsigned int*, unsigned int)>(Runtime::Registry::GetEffectScripts()[cardIntID].condition);

			if (condition && condition((unsigned int*)&block, (unsigned int*)&nullBlock, 0))
			{
				return true;
			}

			return false;
		}
	}
	__declspec(naked) void IsActivatableSt()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0x10]
			PUSH ECX
			CALL Dispatch_IsActivatableSt
			TEST AL, AL
			POP EAX
			JZ hook_end
			ADD ESP, 0xc
			MOV ESI, EAX
			OR ESI, 0x8
			MOV AX, SI
			PUSH 0x005a0189
			RET
		hook_end :
			JMP[gIsActivatableStTrampoline]
		}
	}
}
