#pragma once

#include <Windows.h>
#include <cstdint>

namespace Runtime::Patch
{
	void LoadDefaultData();
	void InstallAll();

	void PatchBytes(uintptr_t address, const void* data, size_t size);
	void PatchCall(uintptr_t address, void* newCall);
	void PatchFunction(uintptr_t address, void* newFunction);
	void PatchJump(uintptr_t address, size_t length, void* dest);
	void* InstallHook(uintptr_t address, size_t length, void* hook);
}