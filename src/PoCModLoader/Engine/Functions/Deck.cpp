#include "Deck.h"
#include "../Addresses/Functions/Deck.h"

namespace Engine::Functions::Deck
{
	int GetThisPack()
	{
		return reinterpret_cast<int(__cdecl*)()>(Addresses::Functions::Deck::GET_THIS_PACK)();
	}
	int GetVersionMask()
	{
		return reinterpret_cast<int(__cdecl*)()>(Addresses::Functions::Deck::GET_VERSION_MASK)();
	}
	int GetLimitedStatus(uint16_t cardIntID)
	{
		return reinterpret_cast<int(__cdecl*)(uint16_t)>(Addresses::Functions::Deck::GET_LIMITED_STATUS)(cardIntID);
	}
	bool CanAddToDeck(uint16_t cardIntID)
	{
		return reinterpret_cast<bool(__cdecl*)(uint16_t)>(Addresses::Functions::Deck::CAN_ADD_TO_DECK)(cardIntID);
	}
}
