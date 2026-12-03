#include "ModLoader.h"
#include "CRC.h"
#include "../Runtime/Patch/Patches.h"
#include "../Shared/Logger/Logger.h"

namespace logger = Shared::Logger;
const std::string ModLoader::modFolder = ".\\mods";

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

	for (auto file : fs::recursive_directory_iterator(modFolder))
	{
		if (file.is_regular_file() && file.path().extension() == ".dll")
		{
			logger::Log("Loading mod: " + file.path().filename().string());
			if (LoadLibraryA(file.path().string().c_str()))
			{
				logger::Log("Successfully loaded mod: " + file.path().filename().string());
			}
			else
			{
				logger::Log("Failed to load mod: " + file.path().filename().string());
			}
		}
	}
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