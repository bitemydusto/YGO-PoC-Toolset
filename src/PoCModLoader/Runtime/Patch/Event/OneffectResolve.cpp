#include "Event.h"
#include "../../../Engine/Structures/EffectBlock.h"
#include "../../../SDK/Game/Duel.h"
#include "../../../Engine/Functions/Action.h"

namespace Runtime::Patch::Event
{
    namespace
    {
        void __stdcall Dispatch_ApplyZoneNegation(Engine::Structures::EffectBlock* block)
        {
            uint8_t loc = block->GetLocation();
            if (loc > 10) return;

			auto zone = YGO::Duel::getPlayer(block->GetSide()).zone(loc);
            if (zone.isEmpty()) return;
            if (zone.card().instance() != block->GetInstance()) return;

            if (zone.IsNegated())
            {
                uint16_t locWord = block->properties;
                uint16_t opcode = (uint16_t)((locWord << 15) | 0xB1);

                Engine::Functions::Action::QueueCommand(opcode, block->GetLocation(), 1, 0);
                block->flags |= 4;
            }
            if ((block->flags & 4) && loc < 5)
            {
                uint16_t opcode = (uint16_t)((block->properties << 15) | 0x94);
                Engine::Functions::Action::QueueCommand(opcode, loc, 0, 0);
            }
        }
    }
    __declspec(naked) void OnEffectResolve()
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