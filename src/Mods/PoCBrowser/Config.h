#pragma once

#include <string>

namespace Browser
{
	// mods\PoCBrowser.ini, created with defaults on the first start.
	// Until the browser window exists, this is how the server, name and room are chosen.
	struct Config
	{
		std::string server = "ws://127.0.0.1:5062/ws";
		std::string playerName = "Player";
		std::string room = "Test";
		bool autoJoin = true;
	};

	const Config& GetConfig();
	void LoadConfig();
}
