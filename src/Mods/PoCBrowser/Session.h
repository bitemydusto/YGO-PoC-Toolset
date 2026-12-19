#pragma once

// Runs one DirectPlay session over the lobby server. The fake peer calls in from the game, the lobby
// connection calls in when relayed messages arrive, and every DirectPlay message for the game is
// delivered through the game's own message handler.
//
// Mapping:
//   Host()       -> the room peer is told a session exists ("host" advert)
//   EnumHosts()  -> asks the room peer for its advert, answers the game with ENUM_HOSTS_RESPONSE
//   Connect()    -> "connect" to the room peer, which answers "accept" or "reject"
//   SendTo()     -> binary WebSocket message, relayed to the room peer, delivered as RECEIVE

#include "DPlay8.h"
#include "Json.h"

#include <cstdint>
#include <vector>

namespace Browser::DPlay
{
	class FakePeer;
}

namespace Browser::Session
{
	using namespace Browser::DPlay;

	void Start();
	void Stop();

	// What the game's network menu is doing, shown in the lobby room
	enum class PlayerState
	{
		// Not in the network menu, or in it without hosting or searching
		Idle,
		// The game is hosting and waiting for the other player
		Hosting,
		// The game is in the Join list, but the other player's game isn't listed (yet)
		Searching,
		// The game is in the Join list and the other player's game is listed: it can join
		CanJoin,
		// Both games are connected
		Playing,
	};
	PlayerState GetPlayerState();

	// Called by FakePeer (game threads)
	HRESULT Initialize(FakePeer* peer, PVOID context, PFNDPNMESSAGEHANDLER handler);
	HRESULT Host(const DPN_APPLICATION_DESC* desc);
	HRESULT EnumHosts(const DPN_APPLICATION_DESC* filter, DPNHANDLE* handle);
	HRESULT Connect(const DPN_APPLICATION_DESC* desc, DPNHANDLE* handle);
	HRESULT Cancel(DPNHANDLE handle);
	HRESULT SendTo(DPNID target, const DPN_BUFFER_DESC* buffers, DWORD count, DPNHANDLE* handle, DWORD flags);
	HRESULT SetLocalInfo(const DPN_PLAYER_INFO* info);
	HRESULT GetPlayerInfo(DPNID id, DPN_PLAYER_INFO* info, DWORD* size);
	HRESULT GetApplicationDesc(DPN_APPLICATION_DESC* desc, DWORD* size);
	HRESULT EnumPlayers(DPNID* ids, DWORD* count);
	HRESULT Close(FakePeer* peer);
	HRESULT ReturnBuffer(DPNHANDLE handle);
	// The peer is being destroyed (last Release)
	void Detach(FakePeer* peer);

	// Called by the lobby connection (network thread)
	void OnRelay(uint32_t from, const Json::Value& message);
	void OnData(std::vector<uint8_t>&& data);
	void OnPeerLeft(uint32_t clientId);
	void OnLobbyLost();
}
