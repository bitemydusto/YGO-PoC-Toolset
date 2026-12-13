#pragma once

#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

class ModLoader
{
	const static std::string modFolder;

public:
	static bool Initialize();
private:
	static void LoadDLLs();
	static bool ReadModSdkVersion(const std::string& path, uint32_t& version);
	static bool IsGameReady();
	static bool WaitForGameReady();
};

