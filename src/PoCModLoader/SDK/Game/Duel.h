#pragma once

#include <functional>
#include "Player.h"
#include "../../Shared/Types/Types.h"
#include "../../Shared/Structures/EffectBlock.h"
#include "../../Engine/Addresses/Data/GameState.h"
#include "../../Engine/Functions/Action.h"
#include "../../Engine/Functions/GameState.h"

#ifdef MODLOADER_EXPORTS
	#define MOD_API __declspec(dllexport)
#else
	#define MOD_API __declspec(dllimport)
#endif


namespace YGO
{
	class MOD_API Duel
	{
		using DialogMode = Shared::Types::DialogMode;
		using Phase = Shared::Types::Phase;
		using EffectBlock = Shared::Structures::EffectBlock;

	public:
		inline static EffectBlock* currentEffectBlock = nullptr;
		inline static std::function<void()> selectionListPopulationFunction = nullptr;

		static Player turnPlayer();
		static Phase currentPhase();
		static Player getPlayer(uint8_t index);

		static void ShowDialog(const char* dlgText, DialogMode mode, uint16_t cardID = 0);
		static uint32_t IsCardFaceUpOnTheField(uint16_t cardID);
	};
}