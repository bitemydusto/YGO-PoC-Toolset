#include "../../SDK/Game/Duel.h"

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
	Shared::Structures::EffectBlock* Duel::getCurrentEffectBlock()
	{
		return YGO::currentEffectBlock;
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
}