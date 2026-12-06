#include "Input.h"
#include "../../Registry/CardFlags.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Interaction.h"
#include "../../../Shared/Types/Types.h"

namespace Runtime::Patch::Input
{
	namespace
	{
		bool __stdcall Dispatch_CardHover()
		{
			using namespace Engine::Functions;
			using Shared::Types::Location;

			auto duel = Engine::Structures::Duel::getDuel();
			uint8_t localSide = Interaction::GetLocalSide();

			if (Interaction::GetTurnPlayer() != localSide) return false;
			if (Interaction::GetSelectedSide() != localSide) return false;
			if (Interaction::GetSelectedLocation() == static_cast<uint8_t>(Location::EXTRA))
			{
				if (duel->players[localSide].cardsInExtra == 0) return false;

				for (size_t i = 0; i < duel->players[localSide].cardsInExtra; i++)
				{
					uint16_t cardInExtra = duel->players[localSide].extra[i].GetIntID();
					for (const auto& extraMonster : Runtime::Registry::GetExtraSummons())
					{
						if (cardInExtra == extraMonster.cardIntID && extraMonster.condition(localSide))
						{
							return true;
						}
					}
				}
			}
			else if (Interaction::GetSelectedLocation() == static_cast<uint8_t>(Location::GRAVE))
			{
				if (duel->players[localSide].cardsInGrave == 0) return false;

				for (size_t i = 0; i < duel->players[localSide].cardsInGrave; i++)
				{
					uint16_t cardIntID = duel->players[localSide].grave[i].GetIntID();
					if (Runtime::Registry::GetActivatableGraveCards()[cardIntID])
					{
						return true;
					}
				}
			}
			return false;
		}
	}
	__declspec(naked) void CardHover()
	{
		__asm
		{
		hook:
			PUSH EAX
			CALL Dispatch_CardHover
			TEST AL, AL
			POP EAX
			JZ hook_end
			OR ESI, 0x8
		hook_end:
			MOV AX, SI
			PUSH 0x005a0160
			RET
		}
	}
}
