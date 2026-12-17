#include "ModLoader.h"
#include "CRC.h"
#include "../Runtime/Patch/Patch.h"
#include "../Shared/Logger/Logger.h"
#include "../SDK/Version.h"
#include <format>
#include <vector>

namespace logger = Shared::Logger;
const std::string ModLoader::modFolder = ".\\mods";

namespace
{
	std::string VersionString(uint32_t version)
	{
		return std::format("{}.{}.{}", version >> 16, (version >> 8) & 0xFF, version & 0xFF);
	}
}

bool ModLoader::Initialize()
{
	if (!WaitForGameReady()) return false;
	CRC::CheckGameHash();
	Runtime::Patch::InstallAll();

	logger::Log("ModLoader initialized!");
	LoadDLLs();
	return true;
}
void ModLoader::LoadDLLs()
{
	// Load DLLs from the mod folder
	fs::create_directories(modFolder);

	std::vector<std::string> notLoaded;
	std::vector<std::string> mismatched;

	for (auto file : fs::recursive_directory_iterator(modFolder))
	{
		if (!file.is_regular_file() || file.path().extension() != ".dll") continue;

		std::string path = file.path().string();
		std::string name = file.path().filename().string();

		uint32_t modVersion = 0;
		if (!ReadModSdkVersion(path, modVersion))
		{
			logger::Log("Refused mod (no SDK version): " + name);
			notLoaded.push_back(name + " (no SDK version)");
			continue;
		}
		// Major/minor changes may break the SDK's signatures, so those mods are refused
		if ((modVersion >> 8) != (YGO_SDK_VERSION >> 8))
		{
			logger::Log("Refused mod (built for SDK " + VersionString(modVersion) + ", loader is " + VersionString(YGO_SDK_VERSION) + "): " + name);
			notLoaded.push_back(name + " (incompatible SDK " + VersionString(modVersion) + ")");
			continue;
		}
		// A newer patch may use SDK additions this loader doesn't have
		if (modVersion > YGO_SDK_VERSION)
		{
			logger::Log("Refused mod (built for newer SDK " + VersionString(modVersion) + ", loader is " + VersionString(YGO_SDK_VERSION) + "): " + name);
			notLoaded.push_back(name + " (needs SDK " + VersionString(modVersion) + " or newer, update the mod loader)");
			continue;
		}
		if (modVersion != YGO_SDK_VERSION)
		{
			logger::Log("Warning: " + name + " was built for SDK " + VersionString(modVersion) + ", loader is " + VersionString(YGO_SDK_VERSION));
			mismatched.push_back(name + " (SDK " + VersionString(modVersion) + ")");
		}

		if (LoadLibraryA(path.c_str()))
		{
			logger::Log("Successfully loaded mod: " + name);
		}
		else
		{
			logger::Log("Failed to load mod: " + name);
			notLoaded.push_back(name + " (failed to load, error " + std::to_string(GetLastError()) + ")");
		}
	}

	if (notLoaded.empty() && mismatched.empty()) return;

	std::string message;
	if (!notLoaded.empty())
	{
		message += "The following mods were not loaded (loader is SDK " + VersionString(YGO_SDK_VERSION) + "):\n";
		for (const auto& entry : notLoaded) message += "  - " + entry + "\n";
	}
	if (!mismatched.empty())
	{
		if (!message.empty()) message += "\n";
		message += "The following mods were built for a different SDK patch version (loader is " + VersionString(YGO_SDK_VERSION) + ")\n";
		for (const auto& entry : mismatched) message += "  - " + entry + "\n";
	}

	MessageBoxA(NULL, message.c_str(), "Warning", MB_OK | (notLoaded.empty() ? MB_ICONWARNING : MB_ICONERROR) | MB_TOPMOST | MB_SETFOREGROUND);
}
bool ModLoader::ReadModSdkVersion(const std::string& path, uint32_t& version)
{
	// Map the DLL as an image without running any of its code
	HMODULE module = LoadLibraryExA(path.c_str(), nullptr, LOAD_LIBRARY_AS_IMAGE_RESOURCE);
	if (!module) return false;

	// Handles returned for image resources have their low bits set
	auto base = reinterpret_cast<const uint8_t*>(reinterpret_cast<uintptr_t>(module) & ~uintptr_t(3));
	auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
	auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
	auto& exportDir = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];

	bool found = false;
	if (exportDir.VirtualAddress != 0)
	{
		auto exports = reinterpret_cast<const IMAGE_EXPORT_DIRECTORY*>(base + exportDir.VirtualAddress);
		auto names = reinterpret_cast<const DWORD*>(base + exports->AddressOfNames);
		auto ordinals = reinterpret_cast<const WORD*>(base + exports->AddressOfNameOrdinals);
		auto addresses = reinterpret_cast<const DWORD*>(base + exports->AddressOfFunctions);

		for (DWORD i = 0; i < exports->NumberOfNames; i++)
		{
			if (strcmp(reinterpret_cast<const char*>(base + names[i]), "YGO_SdkVersion") == 0)
			{
				version = *reinterpret_cast<const uint32_t*>(base + addresses[ordinals[i]]);
				found = true;
				break;
			}
		}
	}

	FreeLibrary(module);
	return found;
}
bool ModLoader::WaitForGameReady()
{
	logger::Log("Waiting for the game to be ready...", true);

	const int maxWaitTime = 5000; // Maximum wait time in milliseconds
	const int startTime = GetTickCount();

	while (!IsGameReady())
	{
		if (GetTickCount() - startTime > maxWaitTime)
		{
			logger::Log("Error: Mod loader timed out waiting for game to be ready.");
			return false;
		}
		Sleep(100);
	}
	logger::Log("Game was ready after " + std::to_string(GetTickCount() - startTime) + " ms.");
	Sleep(500); // Additional wait to ensure the game is fully initialized

	return true;
}
bool ModLoader::IsGameReady()
{
	const uintptr_t DLG_TEXT_LIST_ADDRESS = 0x05f24c0;

	if (*(uint32_t*)DLG_TEXT_LIST_ADDRESS == 0) return false;

	return true;
}