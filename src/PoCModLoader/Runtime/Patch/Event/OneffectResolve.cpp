#include "Event.h"
#include "../../../Shared/Structures/EffectBlock.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Event
{
    namespace
    {
        void __stdcall Dispatch_ApplyZoneNegation(Shared::Structures::EffectBlock* block)
        {
            uint8_t loc = block->GetLocation();
            if (loc > 10) return;

			auto zone = YGO::Duel::getPlayer(block->GetSide()).zone(loc);
            if (zone.isEmpty()) return;
            if (zone.card().instance() != block->GetInstance()) return;

            if (zone.IsNegated()) block->flags |= 4;
        }
    }
    __declspec(naked) void EffectResolve()
    {
        __asm
        {
        hook:
            PUSHAD
            PUSH DWORD PTR[ESP + 0x24]   // block: PUSHAD 0x20 + return address 4
            CALL Dispatch_ApplyZoneNegation
            POPAD
        hook_end:
            JMP[gEffectResolveTrampoline]
        }
    }
}