#include "Input.h"
#include "../../Registry/CardFlags.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Structures/Card.h"
#include "../../../Engine/Functions/Action.h"
#include "../../../Engine/Functions/Interaction.h"
#include "../../../Engine/Functions/Selection.h"
#include "../../../Shared/Types/Types.h"
#include <vector>

namespace Runtime::Patch::Input
{
	namespace
	{
		Engine::Structures::Card* selectedGraveCard = nullptr;
	}

	uint32_t __stdcall ActivatableGraveEffect()
	{
		using namespace Engine::Functions;
		constexpr auto grave = static_cast<uint32_t>(Shared::Types::Location::GRAVE);

		switch (graveRunning)
		{
			case 0:
			{
				Action::InitiateSelectionList(Interaction::GetTurnPlayer(), 6, 0x274, grave);
				graveRunning = 1;
			}break;
			case 1:
			{
				uint32_t count = Selection::GetSelectionListCount();
				if (count == 0) return 0;

				selectedGraveCard = reinterpret_cast<Engine::Structures::Card*>(Selection::GetSelectedItem());

				graveRunning = 2;
			}break;
			case 2:
			{
				uint32_t pack = selectedGraveCard->GetPack(Interaction::GetTurnPlayer(), grave);

				Action::QueueEffect(pack, selectedGraveCard->GetInstance(), 0);
				graveRunning = 0;

				return 1;
			}break;
		}

		return 0;
	}
	void __stdcall LoadSelectionListGrave(uint32_t playerIdx)
	{
		auto duel = Engine::Structures::Duel::getDuel();
		std::vector<uint32_t> graveCards;
		auto& player = duel->players[Engine::Functions::Interaction::GetTurnPlayer()];

		for (size_t i = 0; i < player.cardsInGrave; i++)
		{
			uint16_t cardIntID = player.grave[i].GetIntID();
			if (Runtime::Registry::GetActivatableGraveCards()[cardIntID])
			{
				graveCards.push_back(player.grave[i].fullValue);
			}
		}
		Engine::Functions::Selection::SetSelectionList(graveCards, 4);
	}
}
