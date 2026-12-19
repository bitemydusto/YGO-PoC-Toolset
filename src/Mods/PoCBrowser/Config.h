#pragma once

#include <string>

namespace Browser
{
	// mods\PoCBrowser.ini, created with defaults on the first start.
	// The browser window saves the server and name here when you connect.
	struct Config
	{
		std::string server = "wss://eu.poclobby.com/ws";
		std::string playerName = "Player";
		// Connect to the server when the game starts, without pressing Connect
		bool autoConnect = false;
		// Open the browser window when the game starts
		bool showWindow = true;
	};

	const Config& GetConfig();
	void LoadConfig();
	// Remembers the server and name for the next start
	void SaveConnection(const std::string& server, const std::string& playerName);
}