#pragma once

#include <cstdint>
#include "../Addresses/Data/GameState.h"
#include "../Addresses/Data/Input.h"

// Small readers for the state of the turn and for what the local player has selected
namespace Engine::Functions::Interaction
{
	inline uint8_t GetTurnPlayer()
	{
		return *reinterpret_cast<uint8_t*>(Addresses::Data::GameState::TURN_INFO) & 1;
	}
	inline uint8_t GetLocalSide()
	{
		return *reinterpret_cast<uint8_t*>(Addresses::Data::GameState::SIDE_INFO) & 1;
	}
	// Returns the int ID of the card last used/summoned
	inline uint16_t GetLastCardUsed()
	{
		return *reinterpret_cast<uint16_t*>(Addresses::Data::GameState::LAST_CARD_USED) & 0xfff;
	}
	inline uint8_t GetSelectedSide()
	{
		return *reinterpret_cast<uint8_t*>(Addresses::Data::Input::SELECTED_SIDE);
	}
	inline uint8_t GetSelectedLocation()
	{
		return *reinterpret_cast<uint8_t*>(Addresses::Data::Input::SELECTED_LOCATION);
	}
	inline uint8_t GetSelectedColumn()
	{
		return *reinterpret_cast<uint8_t*>(Addresses::Data::Input::SELECTED_COLUMN);
	}
	// The index of the selected zone for the field locations, otherwise the location itself
	inline uint8_t GetSelectedZone()
	{
		uint8_t loc = GetSelectedLocation();

		if (loc > 9) return loc;
		return GetSelectedColumn() + loc;
	}
}
