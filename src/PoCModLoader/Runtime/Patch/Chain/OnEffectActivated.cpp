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

			for (size_t i = 0; i < duel->players[respondingSide].cardsInHand; i++)
			{
				uint16_t cardIntID = duel->players[respondingSide].hand[i].GetIntID();
				if (Engine::Functions::Effect::GetSpellSpeed(cardIntID) > 1)
				{
					Engine::Structures::EffectBlock self;
					self.BuildId(cardIntID);
					self.BuildProperties(respondingSide, static_cast<uint8_t>(Shared::Types::Location::HAND), 0, 0, 0);
					self.BuildFlags(0, 0, duel->players[respondingSide].hand[i].GetInstance(), 0);
					if (Engine::Functions::Effect::CanCardRespond(&self, source))
					{
						skip = true;
					}
				}
			}
			if (YGO::Duel::IsLocalAuthority())
			{
				for (const auto& event : Runtime::Registry::GetEffectActivatedEvents())
				{
					YGO::EffectContext ctx(source);
					event(&ctx, respondingSide);
				}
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
