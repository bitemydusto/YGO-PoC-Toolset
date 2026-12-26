#include "Input.h"
#include "../../../SDK/Game/Duel.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Structures/Card.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Engine/Functions/Selection.h"
#include "../../../Engine/Addresses/Data/GameState.h"
#include "../../../Shared/Types/Types.h"
#include "../../Operations/Actions.h"
#include <vector>

namespace Runtime::Patch::Input
{
	namespace
	{
		YGO::Card selectedGraveCard = YGO::Card(nullptr, 0,Shared::Types::Location::GRAVE);

		// Tells the game that the input action is over, otherwise it keeps calling the state machine
		void FinishGraveAction()
		{
			*(uint32_t*)Engine::Addresses::Data::GameState::SUMMON_RUNNING_FLAGS &= 0xfffffffd;
			graveRunning = 0;
		}
	}

	uint32_t __stdcall ActivatableGraveEffect()
	{
		using namespace Engine::Functions;
		constexpr auto grave = static_cast<uint32_t>(Shared::Types::Location::GRAVE);

		switch (graveRunning)
		{
			case 0:
			{
				YGO::Duel::turnPlayer().OpenSelectionMenu(1, Shared::Types::Location::GRAVE, [](std::vector<YGO::Card>& list)
					{
						for (size_t i = 0; i < YGO::Duel::turnPlayer().cardsInGrave(); i++)
						{
							auto card = YGO::Duel::turnPlayer().grave(i);
							if (Runtime::Registry::GetActivatableGraveCards()[card.intId()])
							{
								list.push_back(card);
							}
						}
					});
				graveRunning = 1;
			}break;
			case 1:
			{
				auto selectedCards = YGO::Duel::SelectedCards();
				if (selectedCards.size() == 0)
				{
					FinishGraveAction();
					return 0;
				}

				selectedGraveCard = selectedCards[0];

				graveRunning = 2;
			}break;
			case 2:
			{
				auto duel = Engine::Structures::Duel::getDuel();
				auto idx = Runtime::Operations::Actions::GetCardIndexFromLocation(YGO::Duel::turnPlayer().playerIndex, *selectedGraveCard.dword(), Shared::Types::Location::GRAVE);
				auto card = duel->players[YGO::Duel::turnPlayer().playerIndex].grave[idx];
				uint32_t pack = card.GetPack(YGO::Duel::turnPlayer().playerIndex, (uint8_t)Shared::Types::Location::GRAVE);

				Action::QueueEffect(pack, card.GetInstance(), 0);
				FinishGraveAction();

				return 1;
			}break;
		}

		return 0;
	}
}
