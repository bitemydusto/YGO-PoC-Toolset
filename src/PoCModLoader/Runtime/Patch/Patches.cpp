#include "Patches.h"
#include "Library/Library.h"
#include "Predicate/Predicate.h"
#include "UI/UI.h"
#include "Summon/Summon.h"
#include "Input/Input.h"
#include "Event/Event.h"
#include "Battle/Battle.h"
#include "Chain/Chain.h"
#include "Effect/Effect.h"
#include "Render/Render.h"
#include "../../Shared/Logger/Logger.h"

namespace Runtime::Patch
{
	void InstallAll()
	{
        LoadDefaultData();

        Library::Install();
        Predicate::Install();
        UI::Install();
        Summon::Install();
        Input::Install();
        Event::Install();
        Battle::Install();
        Chain::Install();
        Effect::Install();
        Render::Install();
	}
    void PatchBytes(uintptr_t address, const void* data, size_t size)
    {
        DWORD old;
		auto dest = reinterpret_cast<void*>(address);

        if (!VirtualProtect(dest, size, PAGE_EXECUTE_READWRITE, &old))
        {
            Shared::Logger::Log(std::format("Failed to change memory at 0x{:X}", address));
            return;
        }

        memcpy(dest, data, size);

        VirtualProtect(dest, size, old, &old);
        FlushInstructionCache(GetCurrentProcess(), dest, size);
    }
    void PatchCall(uintptr_t address, void* target)
    {
        BYTE patch[5];
        patch[0] = 0xE8;

        *(int32_t*)&patch[1] = (int32_t)((uintptr_t)target - (address + 5));

        PatchBytes(address, patch, sizeof(patch));
    }
    void PatchJump(uintptr_t address, size_t length, void* dest)
    {
        if (length < 5)
        {
			Shared::Logger::Log(std::format("Failed to write jump at 0x{:X}: length is less than 5", address));
			return;
        }

        DWORD old;
        if (!VirtualProtect((void*)address, length, PAGE_EXECUTE_READWRITE, &old)) return;

        uintptr_t src_addr = reinterpret_cast<uintptr_t>(address);
        uintptr_t dst_addr = reinterpret_cast<uintptr_t>(dest);
        int32_t relative_offset = static_cast<int32_t>(dst_addr - (src_addr + 5));

        uint8_t jmp_patch[5];
        jmp_patch[0] = 0xE9;

        memcpy(&jmp_patch[1], &relative_offset, sizeof(relative_offset));
        memcpy((void*)address, jmp_patch, sizeof(jmp_patch));

        if (length > 5)
        {
            memset(reinterpret_cast<uint8_t*>(address) + 5, 0x90, length - 5);
        }

        if (!VirtualProtect((void*)address, length, old, &old)) return;
        FlushInstructionCache(GetCurrentProcess(), (void*)address, length);
    }
    void PatchFunction(uintptr_t address, void* newFunction)
    {
		PatchJump(address, 5, newFunction);
    }
	void* InstallHook(uintptr_t address, size_t length, void* hook)
	{
		if (length < 5 || length > 32)
		{
			Shared::Logger::Log(std::format("Failed to install hook at 0x{:X}: length is incorrect", address));
			return nullptr;
		}
		BYTE original[64];

		memcpy(original, (void*)address, length); // Save the original instructions

		BYTE* trampoline = (BYTE*)VirtualAlloc(nullptr, length + 5, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE); // Allocate memory for the trampoline

        if (!trampoline) return nullptr;
		memcpy(trampoline, original, length); // Copy the original instructions to the trampoline

        PatchJump(address, length, hook);
        PatchJump((uintptr_t)trampoline + length, 5, (BYTE*)address + length);

		return trampoline;
	}
}