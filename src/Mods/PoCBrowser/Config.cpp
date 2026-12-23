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
		bool ReadBool(const char* section, const char* key, bool fallback)
		{
			return ReadString(section, key, fallback ? "1" : "0") != "0";
		}
		void WriteBool(const char* section, const char* key, bool value)
		{
			WritePrivateProfileStringA(section, key, value ? "1" : "0", ConfigPath);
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
			WriteBool("Lobby", "AutoConnect", gConfig.autoConnect);
			WriteBool("Window", "Show", gConfig.showWindow);
			WritePrivateProfileStringA("BanList", "Selected", gConfig.banList.c_str(), ConfigPath);
			Log("Created mods\\PoCBrowser.ini with the default settings");
		}

		gConfig.server = ReadString("Lobby", "Server", gConfig.server);
		gConfig.playerName = ReadString("Lobby", "Name", gConfig.playerName);
		gConfig.autoConnect = ReadBool("Lobby", "AutoConnect", gConfig.autoConnect);
		gConfig.showWindow = ReadBool("Window", "Show", gConfig.showWindow);
		gConfig.banList = ReadString("BanList", "Selected", gConfig.banList);
	}

	void SaveConnection(const std::string& server, const std::string& playerName)
	{
		gConfig.server = server;
		gConfig.playerName = playerName;
		WritePrivateProfileStringA("Lobby", "Server", server.c_str(), ConfigPath);
		WritePrivateProfileStringA("Lobby", "Name", playerName.c_str(), ConfigPath);
	}

	void SaveBanList(const std::string& name)
	{
		gConfig.banList = name;
		WritePrivateProfileStringA("BanList", "Selected", name.c_str(), ConfigPath);
	}
}