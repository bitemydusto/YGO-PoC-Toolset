#include "Event.h"

namespace Runtime::Patch::Event
{
	void __cdecl AddMovedCard(uint32_t side, uint32_t location, uint32_t flags, uint32_t* card)
	{
		// The last argument of the command being processed. 0x100 = remove the card from the duel
		if (*(uint16_t*)0x00a550a6 & 0x100) return;

		reinterpret_cast<void(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t*)>(0x00570820)(side, location, flags, card);
	}

	namespace
	{
		// Returns false if the card should move as usual
		bool __stdcall RemoveCardFromView(void* fieldView)
		{
			uint16_t command = *(uint16_t*)0x00a550a0 & 0xfff;
			uint16_t flags = *(uint16_t*)0x00a550a6;
			// Only move commands that remove the card from the duel (see AddMovedCard)
			if (command != 0x8E || !(flags & 0x100)) return false;

			// Deletes the displayed card at the source of the animation. The game does this to tokens
			reinterpret_cast<void(__thiscall*)(void*, uint16_t*)>(0x0041d710)(fieldView, (uint16_t*)0x00a55070);
			return true;
		}
	}

	__declspec(naked) void MoveAnimation()
	{
		__asm
		{
			PUSH ESI // Field view
			CALL RemoveCardFromView
			TEST AL, AL
			JZ normal_move
			PUSH 0x0040d46d // End the animation
			RET
		normal_move:
			PUSH EBP // Original code: gets the id of the card
			MOV EAX, 0x004022e0
			CALL EAX
			PUSH 0x0040d38e
			RET
		}
	}
}
