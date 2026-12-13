#include "Input.h"
#include "../../Registry/CardFlags.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Addresses/Data/Input.h"
#include "../../../Shared/Types/Types.h"
#include "../Summon/Summon.h"

namespace Runtime::Patch::Input
{
	namespace
	{

		bool __stdcall Dispatch_CardHover()
		{
			using namespace Engine::Addresses::Data::Input;
			using Shared::Types::Location;

			auto duel = Engine::Structures::Duel::getDuel();
			uint8_t turnPlayer = *(uint8_t*)Engine::Addresses::Data::GameState::TURN_INFO & 1;
			uint8_t localSide = *(uint8_t*)Engine::Addresses::Data::GameState::SIDE_INFO & 1;
			uint8_t selectedSide = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_SIDE;
			uint8_t selectedLocation = *(uint8_t*)Engine::Addresses::Data::Input::SELECTED_LOCATION;

			if (turnPlayer != localSide) return false;
			if (selectedSide != localSide) return false;
			if (selectedLocation == static_cast<uint8_t>(Location::EXTRA))
			{
				if (duel->players[localSide].cardsInExtra == 0) return false;

				for (size_t i = 0; i < duel->players[localSide].cardsInExtra; i++)
				{
					auto cardInExtra = duel->players[localSide].extra[i];
					if (Runtime::Registry::GetSynchroMonsters()[cardInExtra.GetIntID()])
					{
						if (Runtime::Registry::GetSummonConditions()[cardInExtra.GetIntID()].special)
						{
							if (Runtime::Registry::GetSummonConditions()[cardInExtra.GetIntID()].special(localSide))
							{
								return true;
							}
						}
						else
						{
							if (Runtime::Patch::Summon::GetSynchroCondition(cardInExtra.GetIntID(), localSide)(localSide))
							{
								return true;
							}
						}
					}
					else
					{
						auto procedure = Runtime::Registry::GetSummonProcedures()[cardInExtra.GetIntID()];
						if (procedure.extra)
						{
							if (Runtime::Registry::GetSummonConditions()[cardInExtra.GetIntID()].special(localSide))
							{
								return true;
							}
						}
					}
				}
			}
			else if (selectedLocation == static_cast<uint8_t>(Location::GRAVE))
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
			OR ESI, 0x400
		hook_end:
			MOV AX, SI
			PUSH 0x005a0160
			RET
		}
	}
}
