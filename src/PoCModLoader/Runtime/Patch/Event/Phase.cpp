#include "Event.h"
#include "../../Registry/EventRegistry.h"
#include "../../../SDK/Game/Duel.h"

namespace Runtime::Patch::Event
{
	namespace
	{
		void __stdcall Dispatch_Phase(uint32_t phase)
		{
			auto& hooks = Runtime::Registry::GetPhaseHooks();
			// Entering a phase re-arms the events of all other phases
			for (auto& hook : hooks)
			{
				if (static_cast<uint32_t>(hook.phase) != phase) hook.resolved = false;
			}

			for (auto& hook : hooks)
			{
				if (hook.onBothComputers || YGO::Duel::IsLocalAuthority())
				{
					if (static_cast<uint32_t>(hook.phase) == phase && !hook.resolved)
					{
						hook.resolved = true;
						hook.event();
					}
				}
			}
		}
	}
	__declspec(naked) void Phase()
	{
		__asm
		{
		hook:
			PUSH DWORD PTR DS : [ESP + 4]
			CALL Dispatch_Phase
		hook_end :
			JMP[gPhaseTrampoline]
		}
	}
}
