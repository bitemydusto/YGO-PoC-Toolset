#include "Chain.h"
#include "../../../SDK/Game/Duel.h"
#include "../../Registry/EventRegistry.h"
#include "../../../Engine/Structures/Duel.h"
#include "../../../Engine/Functions/EffectInfo.h"
#include "../../../Engine/Structures/EffectBlock.h"
#include "../../../Shared/Types/Types.h"
#include "../../../SDK/Effect/EffectContext.h"

namespace Runtime::Patch::Chain
{
	namespace
	{
		// Returns true if the responding side has a card that can respond to the activated effect
		bool __stdcall Dispatch_OnEffectActivated(Engine::Structures::EffectBlock* source, uint8_t respondingSide)
		{
			auto duel = Engine::Structures::Duel::getDuel();

			bool skip = false;

			for (size_t i = 0; i < duel->players[respondingSide].cardsInHand && !skip; i++)
			{
				uint16_t cardIntID = duel->players[respondingSide].hand[i].GetIntID();
				if (Engine::Functions::Effect::GetSpellSpeed(cardIntID) > 1)
				{
					skip = Engine::Functions::Effect::CanHandCardRespond(source, respondingSide, i) != 0;
				}
			}
			for (const auto& event : Runtime::Registry::GetEffectActivatedEvents())
			{
				YGO::EffectContext ctx(source);
				event(&ctx, respondingSide);
			}

			return skip;
		}
	}
	__declspec(naked) void OnEffectActivated()
	{
		__asm
		{
		hook:
			PUSH EAX
			PUSH DWORD PTR DS : [ESP + 0xc]
			PUSH DWORD PTR DS : [ESP + 0xc]
			CALL Dispatch_OnEffectActivated
			TEST AL, AL
			POP EAX
			JZ hook_end
			MOV EAX, 1
			PUSH 0x0057f094
			RET
		hook_end:
			JMP[gOnEffectActivatedTrampoline]
		}
	}
}
