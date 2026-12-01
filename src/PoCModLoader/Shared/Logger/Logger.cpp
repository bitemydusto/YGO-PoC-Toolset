#include "Logger.h"

namespace Shared::Logger
{
	const std::string logFolder = ".\\mods";

	void Log(const std::string& message, bool clearLog)
	{
		fs::create_directories(logFolder);

		std::ios::openmode mode = clearLog ? std::ios::trunc : std::ios::app;
		std::ofstream logFile(fs::path(logFolder) / "log.txt", mode);
		if (logFile.is_open())
		{
			logFile << message << '\n';
		}

	}
}