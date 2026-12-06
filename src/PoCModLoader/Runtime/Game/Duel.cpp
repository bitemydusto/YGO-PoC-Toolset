#include "../../SDK/Game/Duel.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"

namespace YGO
{
	Player Duel::turnPlayer()
	{
		auto turnInfo = Engine::Addresses::Data::GameState::TURN_INFO;
		return getPlayer(*(uint8_t*)turnInfo & 1);
	}
	Shared::Types::Phase Duel::currentPhase()
	{
		auto turnInfo = Engine::Addresses::Data::GameState::TURN_INFO;
		return (Shared::Types::Phase)(*(uint8_t*)turnInfo >> 1);
	}
	Player Duel::getPlayer(uint8_t index)
	{
		return Player(index);
	}

	void Duel::ShowDialog(const char* dlgText, Shared::Types::DialogMode mode, uint16_t cardID)
	{
		using namespace Engine::Functions;
		Action::ShowDialog(dlgText);
		if (mode != DialogMode::OK)
		{
			if (mode == DialogMode::YESNO)
			{
				Action::ShowDialogOptions(1, 0);
			}
			else
			{
				Action::SetupSelector((uint8_t)mode, cardID);
				Action::InitiateSelector();
			}
		}
	}
	uint32_t Duel::IsCardFaceUpOnTheField(uint16_t cardID)
	{
		return Engine::Functions::GameState::IsCardFaceUpOnField(cardID);
	}
	bool Duel::UsedCardEffectThisTurn(uint8_t player, uint16_t cardID)
	{
		for (uint16_t id : Duel::cardEffectsUsedThisTurn[player])
		{
			if (id == cardID) return true;
		}
		return false;
	}
	void Duel::ClearHardOncePerTurnFlags()
	{
		Duel::cardEffectsUsedThisTurn[0].clear();
		Duel::cardEffectsUsedThisTurn[1].clear();
	}
}