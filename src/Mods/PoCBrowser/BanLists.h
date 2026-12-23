#pragma once

// Ban lists for online duels: "Default" (the game's own list plus the limits set by mods)
// and the lists read from mods\banlists.json.
//
// The selected list is part of the lobby fingerprint, so the server only lets players with the
// same card library AND the same ban list into one room. The list is applied when joining a room;
// at start-up the game keeps its default list.

#include <string>
#include <vector>

namespace Browser::BanLists
{
	// Index of the built-in "Default" list
	inline constexpr int DefaultIndex = 0;

	// Reads mods\banlists.json (if it's there) and selects the list saved in the config.
	// Call once at start-up, before the lobby connects.
	void Load();

	// "Default" first, then the lists from the file in their order
	std::vector<std::string> Names();
	std::string Name(int index);

	int Selected();
	// Returns false if the index is out of range
	bool Select(int index);

	// Added to the library fingerprint: empty for "Default" (so older versions of the mod still match),
	// otherwise "-bl" and a hash of the list's name and contents
	std::string FingerprintSuffix(int index);

	// Puts the list into the loader's limit table. Returns a short summary for the chat.
	// The first call takes a copy of the current table as "Default", so it must not run before
	// every mod has registered its cards (it runs when joining a room, long after start-up).
	std::string Apply(int index);
	// The list that is in the limit table now
	int Applied();
}
