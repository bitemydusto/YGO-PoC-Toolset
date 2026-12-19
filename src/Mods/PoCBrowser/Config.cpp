#include "Config.h"
#include "Util.h"

#include <Windows.h>

namespace Browser
{
	namespace
	{
		Config gConfig;
		const char* ConfigPath = ".\\mods\\PoCBrowser.ini";

		std::string ReadString(const char* section, const char* key, const std::string& fallback)
		{
			char buffer[512] = {};
			GetPrivateProfileStringA(section, key, fallback.c_str(), buffer, sizeof(buffer), ConfigPath);
			return buffer;
		}
	}

	const Config& GetConfig()
	{
		return gConfig;
	}

	void LoadConfig()
	{
		if (GetFileAttributesA(ConfigPath) == INVALID_FILE_ATTRIBUTES)
		{
			WritePrivateProfileStringA("Lobby", "Server", gConfig.server.c_str(), ConfigPath);
			WritePrivateProfileStringA("Lobby", "Name", gConfig.playerName.c_str(), ConfigPath);
			WritePrivateProfileStringA("Lobby", "Room", gConfig.room.c_str(), ConfigPath);
			WritePrivateProfileStringA("Lobby", "AutoJoin", gConfig.autoJoin ? "1" : "0", ConfigPath);
			Log("Created mods\\PoCBrowser.ini with the default settings");
		}

		gConfig.server = ReadString("Lobby", "Server", gConfig.server);
		gConfig.playerName = ReadString("Lobby", "Name", gConfig.playerName);
		gConfig.room = ReadString("Lobby", "Room", gConfig.room);
		gConfig.autoJoin = ReadString("Lobby", "AutoJoin", "1") != "0";
	}
}
