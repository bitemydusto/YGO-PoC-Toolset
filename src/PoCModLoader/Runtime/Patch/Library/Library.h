#pragma once

#include <cstdint>
#include <cstddef>

// Patches that extend the card library: card ID tables, album, deck builder, deck validation and limit status
namespace Runtime::Patch::Library
{
	void Install();
	// Redirects every access of the stock collection to gCollection. Must run before the other hooks are installed.
	void InstallCollectionPatches();

	// The player's collection. The low byte is the amount owned, the upper byte holds the number of copies used in the main (bits 8-9), side (bits 10-11) and extra (bits 12-13) decks.
	inline uint16_t gCollection[4096] = {};
	inline uint16_t gCollectionSize = 1115;
	// Used by the patches written in assembly
	inline uint32_t collectionStart = 0;
	inline uint32_t collectionEnd = 0;

	void GetCardIntID();
	void GetCardID();
	void LoadAlbum();
	void RebuildDeck();
	void LoadDeckBuilder1();
	void LoadDeckBuilder2();

	inline void* gCanAddToDeckTrampoline = nullptr;
	void CanAddToDeck();

	void LimitStatus();
}