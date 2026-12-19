#pragma once

namespace Browser::Window
{
	// Opens the lobby browser window on its own thread (with its own message loop, separate from the game's)
	void Start();
}
