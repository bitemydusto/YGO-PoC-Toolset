#pragma once

#include "Player.h"
#include "../../Shared/Types/Types.h"
#include "../../Shared/Structures/EffectBlock.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"

namespace YGO
{
	inline Shared::Structures::EffectBlock emptyEffectBlock;
	inline Shared::Structures::EffectBlock* currentEffectBlock = &emptyEffectBlock;

	class Duel
	{
		using DialogMode = Shared::Types::DialogMode;
		using Phase = Shared::Types::Phase;

	public:
		static Player turnPlayer();
		static Phase currentPhase();
		static Player getPlayer(uint8_t index);
		static Shared::Structures::EffectBlock* getCurrentEffectBlock();

		static void ShowDialog(const char* dlgText, DialogMode mode, uint16_t cardID = 0);
		static uint32_t IsCardFaceUpOnTheField(uint16_t cardID);
	};
}