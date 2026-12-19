#pragma once

// Connection to the lobby server (PoCEndpoint). Runs on its own thread and reconnects when the connection drops.
// See src/Backend/PROTOCOL.md for the messages.

#include "Json.h"

#include <cstdint>
#include <string>
#include <vector>

namespace Browser::Lobby
{
	inline constexpr int ProtocolVersion = 1;

	struct RoomMember
	{
		uint32_t id = 0;
		std::string name;
		bool ready = false;
	};
	struct RoomInfo
	{
		uint32_t id = 0;
		std::string name;
		uint32_t hostId = 0;
		bool started = false;
		std::vector<RoomMember> members;
	};

	void Start();
	void Stop();

	bool IsConnected();
	// The client ID the server gave this player, 0 when not connected
	uint32_t SelfId();
	// The other player in the room, 0 when alone or not in a room
	uint32_t PeerId();
	RoomInfo GetRoom();

	bool Send(const Json::Value& message);
	// Sends a DirectPlay session message to the other player in the room
	bool SendRelay(Json::Value message);
	// Sends game data to the other player in the room
	bool SendData(const uint8_t* data, size_t size);

	// Lobby actions (also used by the auto-join from the config)
	bool JoinOrCreate(const std::string& roomName);
	bool LeaveRoom();
	bool SetReady(bool ready);
	bool Chat(const std::string& text);
	bool StartMatch();
}
