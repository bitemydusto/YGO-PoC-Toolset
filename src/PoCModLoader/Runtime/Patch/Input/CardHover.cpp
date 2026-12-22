#include "Input.h"
#include "../../Registry/CardFlags.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Structures/EffectBlock.h"
#include "../../../Engine/Addresses/Data/Input.h"
#include "../../../Shared/Types/Types.h"
#include "../Summon/Summon.h"

namespace Runtime::Patch::Input
{
	namespace
	{
		bool CanActivateFromGrave(uint8_t side, uint8_t index)
		{
			auto& card = Engine::Structures::Duel::getDuel()->players[side].grave[index];
			uint16_t intID = card.GetIntID();
			if (!Runtime::Registry::GetActivatableGraveCards()[intID]) return false;

			auto condition = reinterpret_cast<uint32_t(__cdecl*)(unsigned int*, unsigned int*, unsigned int)>(Runtime::Registry::GetEffectScripts()[intID].condition);
			if (!condition) return true;

			Engine::Structures::EffectBlock block;
			block.BuildId(intID);
			block.BuildProperties(side, (uint8_t)Shared::Types::Location::GRAVE, 0, 0, 0);
			block.BuildFlags(0, 0, card.GetInstance(), 0);
			return condition((unsigned int*)&block, nullptr, 0) != 0;
		}

		uint32_t __stdcall Dispatch_CardHover()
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
								return 1;
							}
						}
						else
						{
							if (Runtime::Patch::Summon::GetSynchroCondition(cardInExtra.GetIntID(), localSide)(localSide))
							{
								return 1;
							}
						}
					}
					else
					{
						auto procedure = Runtime::Registry::GetSummonProcedures()[cardInExtra.GetIntID()];
						if (procedure.extra)
						{
							if (Runtime::Registry::GetSummonConditions()[cardInExtra.GetIntID()].special)
							{
								if (Runtime::Registry::GetSummonConditions()[cardInExtra.GetIntID()].special(localSide))
								{
									return 1;
								}
							}
						}
					}
				}
			}
			else if (selectedLocation == static_cast<uint8_t>(Location::GRAVE))
			{
				for (size_t i = 0; i < duel->players[localSide].cardsInGrave; i++)
				{
					if (CanActivateFromGrave(localSide, i))
					{
						return 2;
					}
				}
			}
			return 0;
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
			JZ hook_end
			CMP AL, 2
			JE hook_grave
		hook_extra:
			OR ESI, 0x400
			JMP hook_end
		hook_grave:
			OR ESI, 0x8
		hook_end:
			POP EAX
			MOV AX, SI
			PUSH 0x005a0160
			RET
		}
	}
}
