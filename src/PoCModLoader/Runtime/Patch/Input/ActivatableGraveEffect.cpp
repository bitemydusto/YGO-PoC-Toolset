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
		YGO::Card* selectedGraveCard = nullptr;
		auto turnPlayer = *(uint8_t*)Engine::Addresses::Data::GameState::TURN_INFO & 1;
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
				selectedGraveCard = &YGO::Duel::SelectedCards()[0];

				graveRunning = 2;
			}break;
			case 2:
			{
				auto duel = Engine::Structures::Duel::getDuel();
				auto idx = Runtime::Operations::Actions::GetCardIndexFromLocation(turnPlayer, *(*selectedGraveCard).dword(), Shared::Types::Location::GRAVE);
				auto card = duel->players[turnPlayer].grave[idx];
				uint32_t pack = card.GetPack(turnPlayer, (uint8_t)Shared::Types::Location::GRAVE);

				Action::QueueEffect(pack, card.GetInstance(), 0);
				graveRunning = 0;

				return 1;
			}break;
		}

		return 0;
	}
}
