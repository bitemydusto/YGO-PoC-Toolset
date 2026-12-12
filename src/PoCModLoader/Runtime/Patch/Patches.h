#pragma once

#include <Windows.h>
#include <cstdint>
#include "../../SDK/Export.h"

namespace Runtime::Patch
{
	MOD_API void PatchBytes(uintptr_t address, const void* data, size_t size);
	MOD_API void PatchCall(uintptr_t address, void* newCall);
	MOD_API void PatchFunction(uintptr_t address, void* newFunction);
	MOD_API void PatchJump(uintptr_t address, size_t length, void* dest);
	MOD_API void* InstallHook(uintptr_t address, size_t length, void* hook);
}