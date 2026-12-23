#pragma once

// Connection to the lobby server (PoCEndpoint). Runs on its own thread and reconnects when the connection drops.
// See src/Backend/PROTOCOL.md for the messages.

#include "Json.h"

#include <Windows.h>
#include <cstdint>
#include <string>
#include <vector>

namespace Browser::Lobby
{
	inline constexpr int ProtocolVersion = 3;

	enum class Status
	{
		Disconnected,
		Connecting,
		Connected,
		// The connection dropped or failed, retrying in a few seconds
		Reconnecting,
	};

	struct RoomMember
	{
		uint32_t id = 0;
		std::string name;
		// What the player's game is doing: "idle", "hosting", "searching", "canJoin" or "playing"
		std::string state = "idle";
		// Hosting, or can see the other player's game in the Join list
		bool ready = false;
	};
	struct RoomInfo
	{
		uint32_t id = 0;
		std::string name;
		// The room's owner (who created it, or the remaining player)
		uint32_t hostId = 0;
		// The two games are connected
		bool started = false;
		std::vector<RoomMember> members;
	};
	struct RoomSummary
	{
		uint32_t id = 0;
		std::string name;
		int players = 0;
		int maxPlayers = 2;
		bool started = false;
		// Same card library as this player
		bool compatible = true;
	};
	struct ChatLine
	{
		uint64_t sequence = 0;
		// Empty for lines from the browser itself (joins, errors...)
		std::string name;
		std::string text;
	};

	// What changed, passed as WPARAM of the listener message
	enum Change : WPARAM
	{
		ChangedStatus = 1,
		ChangedRooms = 2,
		ChangedRoom = 4,
		ChangedChat = 8,
	};

	void Start();
	void Stop();

	// Connects (or reconnects) to a server. Returns at once; the status changes as it goes.
	void Connect(const std::string& url, const std::string& playerName);
	void Disconnect();
	// Connects again to the same server with a fresh fingerprint (after the ban list changed).
	// Does nothing when not connected or connecting.
	void Reconnect();

	// The window that gets PostMessage(window, message, Change flags, 0) when something changes
	void SetListener(HWND window, UINT message);

	Status GetStatus();
	// Why the last connection failed or ended, empty if it didn't
	std::string LastError();
	std::string GetServerName();
	bool IsConnected();
	// The client ID the server gave this player, 0 when not connected
	uint32_t SelfId();
	// The other player in the room, 0 when alone or not in a room
	uint32_t PeerId();
	RoomInfo GetRoom();
	std::vector<RoomSummary> GetRooms();
	// Chat lines with a sequence number above `after`
	std::vector<ChatLine> GetChat(uint64_t after);

	bool Send(const Json::Value& message);
	// Sends a DirectPlay session message to the other player in the room
	bool SendRelay(Json::Value message);
	// Sends game data to the other player in the room
	bool SendData(const uint8_t* data, size_t size);

	// Lobby actions
	bool RefreshRooms();
	bool CreateRoom(const std::string& roomName);
	bool JoinRoom(uint32_t roomId);
	bool JoinOrCreate(const std::string& roomName);
	bool LeaveRoom();
	bool Chat(const std::string& text);

	// Sends this player's network menu state (Session::GetPlayerState) to the room when it changed.
	// Called regularly by the session thread; "ready" follows from it, there's no ready button.
	void ReportSessionState();
}