#pragma once

#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

namespace Shared::Logger
{
	void Log(const std::string& message, bool clearLog = false);
}