#pragma once

namespace Browser::Hooks
{
	// Replaces the game's CoCreateInstance import so DirectPlay8Peer and DirectPlay8Address
	// are created by this mod. Every other class goes to the real CoCreateInstance.
	void Install();
}
