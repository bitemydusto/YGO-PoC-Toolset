#include "Summon.h"
#include "../Input/Input.h"
#include "../../Registry/SummonRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Engine/Functions/Interaction.h"
#include "../../../Engine/Functions/Selection.h"
#include "../../../Engine/Addresses/Data/Misc.h"
#include "../../../Shared/Types/Types.h"
#include <vector>

namespace Runtime::Patch::Summon
{
	namespace
	{
		int innerExtraSummonState = 0;
		uint16_t selectedExtraMonster = 0;
	}

	uint32_t __stdcall ExtraSummonState()
	{
		using namespace Engine::Functions;

		switch (innerExtraSummonState)
		{
			case 0:
			{
				Action::InitiateSelectionList(Interaction::GetTurnPlayer(), 6, 0x1c1, static_cast<uint32_t>(Shared::Types::Location::EXTRA));

				innerExtraSummonState = 1;
			}break;
			case 1:
			{
				uint32_t count = Selection::GetSelectionListCount();
				if (count == 0) return 0;

				uint32_t* entry = Selection::GetSelectedItem();
				if (!entry || (*entry & 0xFFF) == 0) return 0;

				selectedExtraMonster = *entry & 0xFFF;

				innerExtraSummonState = 2;
			}break;
			case 2:
			{
				uint32_t result = 0;
				for (const auto& extraMonster : Runtime::Registry::GetExtraSummons())
				{
					if (selectedExtraMonster == extraMonster.cardIntID)
					{
						result = extraMonster.state();
						break;
					}
				}
				if (result != 0)
				{
					innerExtraSummonState = 0;
					Input::extraRunning = 0;
					uint32_t& runningFlag = *reinterpret_cast<uint32_t*>(Engine::Addresses::Data::Misc::SUMMON_RUNNING_FLAGS);
					runningFlag &= 0xfffffffd;

					return 1;
				}
			}break;
		}

		return 0;
	}
	void __stdcall LoadSelectionListExtra(uint32_t playerIdx)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		std::vector<uint32_t> extras;
		auto& player = duel->players[Engine::Functions::Interaction::GetTurnPlayer()];

		for (size_t i = 0; i < player.cardsInExtra; i++)
		{
			uint16_t cardInExtra = player.extra[i].GetIntID();
			for (const auto& extraMonster : Runtime::Registry::GetExtraSummons())
			{
				if (cardInExtra == extraMonster.cardIntID && extraMonster.condition(1))
				{
					extras.push_back(player.extra[i].fullValue);
				}
			}
		}

		Engine::Functions::Selection::SetSelectionList(extras, 8);
	}
}
