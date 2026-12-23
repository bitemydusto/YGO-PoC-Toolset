#include "Lobby.h"
#include "BanLists.h"
#include "Config.h"
#include "Session.h"
#include "Util.h"
#include "WebSocket.h"

#include <atomic>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>

namespace Browser::Lobby
{
	namespace
	{
		constexpr size_t MaxChatLines = 500;
		constexpr int RetryDelayMs = 5000;

		WebSocket gSocket;
		std::thread gThread;
		// Guards starting and stopping the connection thread
		std::mutex gControlMutex;
		std::atomic<bool> gRunning = false;
		std::atomic<bool> gConnected = false;
		std::atomic<uint32_t> gSelfId = 0;
		// Set when the server refused us for a reason retrying won't fix (protocol version)
		std::atomic<bool> gFatal = false;
		// The ban list in this connection's fingerprint, applied when joining a room
		std::atomic<int> gConnectionBanList = BanLists::DefaultIndex;

		// The last state sent to the server (ReportSessionState)
		std::mutex gReportMutex;
		std::string gLastSentState;
		DWORD gLastSentTime = 0;

		// Everything below is guarded by gStateMutex
		std::mutex gStateMutex;
		Status gStatus = Status::Disconnected;
		std::string gUrl;
		std::string gPlayerName;
		std::string gLastError;
		std::string gServerName;
		RoomInfo gRoom;
		std::vector<RoomSummary> gRooms;
		std::deque<ChatLine> gChat;
		uint64_t gChatSequence = 0;

		std::atomic<HWND> gListener = nullptr;
		std::atomic<UINT> gListenerMessage = 0;

		void Notify(WPARAM changes)
		{
			HWND window = gListener;
			if (window) PostMessageW(window, gListenerMessage, changes, 0);
		}

		void SetStatus(Status status, const std::string& error = {})
		{
			{
				std::lock_guard lock(gStateMutex);
				gStatus = status;
				if (!error.empty() || status == Status::Connected) gLastError = error;
			}
			Notify(ChangedStatus);
		}

		void AddChat(const std::string& name, const std::string& text)
		{
			{
				std::lock_guard lock(gStateMutex);
				gChat.push_back({ ++gChatSequence, name, text });
				while (gChat.size() > MaxChatLines) gChat.pop_front();
			}
			Notify(ChangedChat);
		}
		void AddSystemLine(const std::string& text)
		{
			AddChat({}, text);
		}

		// Fingerprint of the unmodified stock library (CARD_ID.bin / CARD_IntID.bin / CARD_Prop.bin from data.dat).
		// Players without an unpacked library use these stock cards, so they get this value.
		constexpr const char* StockFingerprint = "42b395587dbbe154";

		// FNV-1a over the card data the duel depends on, so only players with the same card library can play together.
		// Names and descriptions are left out: they differ by language.
		std::string ComputeLibraryFingerprint()
		{
			static const char* const Files[] = { "CARD_ID.bin", "CARD_IntID.bin", "CARD_Prop.bin" };

			// No (complete) unpacked library: the game uses the stock cards from data.dat
			for (const char* name : Files)
			{
				DWORD attributes = GetFileAttributesA((std::string("data\\bin#\\") + name).c_str());
				if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY))
				{
					Logf("No unpacked card library ({} missing in data\\bin#\\), using the stock fingerprint", name);
					return StockFingerprint;
				}
			}

			uint64_t hash = 14695981039346656037ull;
			auto mix = [&hash](const void* data, size_t size)
				{
					const uint8_t* bytes = (const uint8_t*)data;
					for (size_t i = 0; i < size; i++) { hash ^= bytes[i]; hash *= 1099511628211ull; }
				};

			std::vector<char> buffer(64 * 1024);
			for (const char* name : Files)
			{
				mix(name, strlen(name));
				FILE* file = nullptr;
				if (fopen_s(&file, (std::string("data\\bin#\\") + name).c_str(), "rb") != 0 || !file)
				{
					Logf("Warning: could not read data\\bin#\\{}, using the stock fingerprint", name);
					return StockFingerprint;
				}
				size_t read;
				while ((read = fread(buffer.data(), 1, buffer.size(), file)) > 0) mix(buffer.data(), read);
				fclose(file);
			}

			std::string fingerprint = std::format("{:016x}", hash);
			Logf("Library fingerprint: {}", fingerprint);
			return fingerprint;
		}

		// The library doesn't change while the game runs: hash it once
		const std::string& LibraryFingerprint()
		{
			static const std::string fingerprint = ComputeLibraryFingerprint();
			return fingerprint;
		}

		const char* StateName(Session::PlayerState state)
		{
			switch (state)
			{
			case Session::PlayerState::Hosting: return "hosting";
			case Session::PlayerState::Searching: return "searching";
			case Session::PlayerState::CanJoin: return "canJoin";
			case Session::PlayerState::Playing: return "playing";
			default: return "idle";
			}
		}

		// Both games are set up: one hosts, the other sees it in its Join list
		const RoomMember* FindState(const RoomInfo& room, const char* state)
		{
			for (const auto& member : room.members)
			{
				if (member.state == state) return &member;
			}
			return nullptr;
		}
		bool CanStart(const RoomInfo& room)
		{
			return room.members.size() == 2 && FindState(room, "hosting") && FindState(room, "canJoin");
		}

		std::string MemberName(const RoomInfo& room, uint32_t id)
		{
			for (const auto& member : room.members)
			{
				if (member.id == id) return member.name;
			}
			return std::format("Player {}", id);
		}

		void ReadRoom(const Json::Value& room)
		{
			RoomInfo info;
			if (room.IsObject())
			{
				info.id = (uint32_t)room["id"].AsInt();
				info.name = room["name"].AsString();
				info.hostId = (uint32_t)room["hostId"].AsInt();
				info.started = room["started"].AsBool();
				for (const auto& player : room["players"].Items())
				{
					RoomMember member;
					member.id = (uint32_t)player["id"].AsInt();
					member.name = player["name"].AsString();
					member.state = player["state"].AsString();
					if (member.state.empty()) member.state = "idle";
					member.ready = player["ready"].AsBool();
					info.members.push_back(member);
				}
			}

			RoomInfo previous;
			{
				std::lock_guard lock(gStateMutex);
				previous = gRoom;
				gRoom = info;
			}

			// Room changes worth a line in the chat
			if (info.id != previous.id)
			{
				if (info.id)
				{
					AddSystemLine(std::format("You joined the room '{}'.", info.name));
					// Everyone in the room has this list (it's in the fingerprint the server compared)
					AddSystemLine(BanLists::Apply(gConnectionBanList));
				}
				else if (previous.id) AddSystemLine("You left the room.");
			}
			else if (info.id)
			{
				for (const auto& member : info.members)
				{
					bool wasThere = false;
					for (const auto& old : previous.members) wasThere |= old.id == member.id;
					if (!wasThere) AddSystemLine(std::format("{} joined the room.", member.name));
				}

				if (CanStart(info) && !CanStart(previous))
				{
					uint32_t guest = FindState(info, "canJoin")->id;
					uint32_t host = FindState(info, "hosting")->id;
					AddSystemLine(guest == gSelfId
						? std::format("Ready: pick {}'s game in the Join list.", MemberName(info, host))
						: std::format("Ready: {} can now join your game.", MemberName(info, guest)));
				}
				if (info.started && !previous.started) AddSystemLine("The games are connected. Have a good duel!");
				else if (!info.started && previous.started) AddSystemLine("The games disconnected.");
			}

			if (info.id) Logf("Lobby: room '{}' ({} player(s), host {})", info.name, info.members.size(), info.hostId);
			else Log("Lobby: not in a room");
			Notify(ChangedRoom);
		}

		void ReadRooms(const Json::Value& rooms)
		{
			std::vector<RoomSummary> list;
			for (const auto& room : rooms.Items())
			{
				RoomSummary summary;
				summary.id = (uint32_t)room["id"].AsInt();
				summary.name = room["name"].AsString();
				summary.players = (int)room["players"].AsInt();
				summary.maxPlayers = (int)room["maxPlayers"].AsInt(2);
				summary.started = room["started"].AsBool();
				summary.compatible = room["compatible"].AsBool(true);
				list.push_back(summary);
			}
			{
				std::lock_guard lock(gStateMutex);
				gRooms = std::move(list);
			}
			Notify(ChangedRooms);
		}

		void HandleText(const std::string& text)
		{
			Json::Value message;
			if (!Json::Parse(text, message) || !message.IsObject())
			{
				Log("Lobby: invalid message from the server");
				return;
			}
			const std::string& type = message["type"].AsString();

			if (type == "welcome")
			{
				gSelfId = (uint32_t)message["id"].AsInt();
				{
					std::lock_guard lock(gStateMutex);
					gServerName = message["serverName"].AsString();
				}
				Logf("Lobby: connected as client {} to '{}'", gSelfId.load(), message["serverName"].AsString());
				gConnected = true;
				SetStatus(Status::Connected);
				AddSystemLine(std::format("Connected to {}.", message["serverName"].AsString()));

				RefreshRooms();
			}
			else if (type == "rooms")
			{
				ReadRooms(message["rooms"]);
			}
			else if (type == "roomState")
			{
				ReadRoom(message["room"]);
			}
			else if (type == "relay")
			{
				Session::OnRelay((uint32_t)message["from"].AsInt(), message["data"]);
			}
			else if (type == "peerLeft")
			{
				uint32_t id = (uint32_t)message["id"].AsInt();
				AddSystemLine(std::format("{} left the room.", MemberName(GetRoom(), id)));
				Session::OnPeerLeft(id);
			}
			else if (type == "chat")
			{
				AddChat(message["name"].AsString(), message["text"].AsString());
			}
			else if (type == "error")
			{
				Logf("Lobby error ({}): {}", message["code"].AsString(), message["message"].AsString());
				AddSystemLine("Error: " + message["message"].AsString());
				if (message["code"].AsString() == "protocol")
				{
					gFatal = true;
					std::lock_guard lock(gStateMutex);
					gLastError = message["message"].AsString();
				}
			}
		}

		void Run()
		{
			std::string url, name;
			{
				std::lock_guard lock(gStateMutex);
				url = gUrl;
				name = gPlayerName;
			}
			// The selected ban list goes into the fingerprint, so the server only matches players with the same list
			int banList = BanLists::Selected();
			gConnectionBanList = banList;
			std::string fingerprint = LibraryFingerprint() + BanLists::FingerprintSuffix(banList);
			Logf("Lobby: ban list '{}', fingerprint {}", BanLists::Name(banList), fingerprint);
			gFatal = false;

			while (gRunning)
			{
				SetStatus(Status::Connecting);
				std::string error;
				Logf("Lobby: connecting to {}", url);
				if (!gSocket.Connect(url, error))
				{
					if (!gRunning) break;
					Logf("Lobby: {}", error);
					SetStatus(Status::Reconnecting, error);
					for (int i = 0; i < RetryDelayMs / 100 && gRunning; i++) Sleep(100);
					continue;
				}

				Json::Value hello = Json::Value::MakeObject();
				hello.Set("type", "hello");
				hello.Set("protocol", ProtocolVersion);
				hello.Set("name", name);
				hello.Set("fingerprint", fingerprint);
				gSocket.SendText(hello.Dump());

				std::vector<uint8_t> data;
				bool isBinary = false;
				while (gRunning && gSocket.Receive(data, isBinary))
				{
					if (isBinary) Session::OnData(std::move(data));
					else HandleText(std::string(data.begin(), data.end()));
				}

				gSocket.Close();
				bool wasConnected = gConnected.exchange(false);
				gSelfId = 0;
				{
					std::lock_guard lock(gStateMutex);
					gRoom = {};
					gRooms.clear();
				}
				Notify(ChangedRoom | ChangedRooms);
				Session::OnLobbyLost();
				Log("Lobby: disconnected");
				if (!gRunning) break;
				if (gFatal)
				{
					gRunning = false;
					break;
				}

				if (wasConnected) AddSystemLine("Lost the connection to the server, reconnecting...");
				SetStatus(Status::Reconnecting, "the connection was closed");
				for (int i = 0; i < RetryDelayMs / 100 && gRunning; i++) Sleep(100);
			}
			SetStatus(Status::Disconnected);
		}

		Json::Value Make(const char* type)
		{
			Json::Value message = Json::Value::MakeObject();
			message.Set("type", type);
			return message;
		}

		void StopThread()
		{
			gRunning = false;
			gSocket.Close();
			if (gThread.joinable()) gThread.join();
			// Connect may have opened a socket after the Close above
			gSocket.Close();
		}
	}

	void Start()
	{
		const Config& config = GetConfig();
		if (config.autoConnect) Connect(config.server, config.playerName);
	}
	void Stop()
	{
		std::lock_guard control(gControlMutex);
		StopThread();
	}

	void Connect(const std::string& url, const std::string& playerName)
	{
		std::lock_guard control(gControlMutex);
		StopThread();
		{
			std::lock_guard lock(gStateMutex);
			gUrl = url;
			gPlayerName = playerName;
			gLastError.clear();
		}
		gRunning = true;
		gThread = std::thread(Run);
	}
	void Reconnect()
	{
		std::string url, name;
		{
			std::lock_guard lock(gStateMutex);
			url = gUrl;
			name = gPlayerName;
		}
		if (!gRunning || url.empty()) return;
		Connect(url, name);
	}
	void Disconnect()
	{
		std::lock_guard control(gControlMutex);
		bool wasRunning = gRunning;
		StopThread();
		if (wasRunning) AddSystemLine("Disconnected.");
	}

	void SetListener(HWND window, UINT message)
	{
		gListenerMessage = message;
		gListener = window;
	}

	Status GetStatus()
	{
		std::lock_guard lock(gStateMutex);
		return gStatus;
	}
	std::string LastError()
	{
		std::lock_guard lock(gStateMutex);
		return gLastError;
	}
	std::string GetServerName()
	{
		std::lock_guard lock(gStateMutex);
		return gServerName;
	}
	bool IsConnected() { return gConnected; }
	uint32_t SelfId() { return gSelfId; }
	uint32_t PeerId()
	{
		std::lock_guard lock(gStateMutex);
		for (const auto& member : gRoom.members)
		{
			if (member.id != gSelfId) return member.id;
		}
		return 0;
	}
	RoomInfo GetRoom()
	{
		std::lock_guard lock(gStateMutex);
		return gRoom;
	}
	std::vector<RoomSummary> GetRooms()
	{
		std::lock_guard lock(gStateMutex);
		return gRooms;
	}
	std::vector<ChatLine> GetChat(uint64_t after)
	{
		std::lock_guard lock(gStateMutex);
		std::vector<ChatLine> lines;
		for (const auto& line : gChat)
		{
			if (line.sequence > after) lines.push_back(line);
		}
		return lines;
	}

	bool Send(const Json::Value& message)
	{
		if (!gConnected) return false;
		return gSocket.SendText(message.Dump());
	}
	bool SendRelay(Json::Value message)
	{
		Json::Value relay = Make("relay");
		relay.Set("data", std::move(message));
		return Send(relay);
	}
	bool SendData(const uint8_t* data, size_t size)
	{
		if (!gConnected) return false;
		return gSocket.SendBinary(data, size);
	}

	bool RefreshRooms()
	{
		return Send(Make("listRooms"));
	}
	bool CreateRoom(const std::string& roomName)
	{
		Json::Value message = Make("createRoom");
		message.Set("name", roomName);
		return Send(message);
	}
	bool JoinRoom(uint32_t roomId)
	{
		Json::Value message = Make("joinRoom");
		message.Set("id", roomId);
		return Send(message);
	}
	bool JoinOrCreate(const std::string& roomName)
	{
		Json::Value message = Make("joinOrCreate");
		message.Set("name", roomName);
		return Send(message);
	}
	bool LeaveRoom()
	{
		return Send(Make("leaveRoom"));
	}
	bool Chat(const std::string& text)
	{
		Json::Value message = Make("chat");
		message.Set("text", text);
		return Send(message);
	}

	void ReportSessionState()
	{
		if (!gConnected) return;

		uint32_t self = gSelfId;
		uint32_t roomId;
		std::string onServer;
		{
			std::lock_guard lock(gStateMutex);
			roomId = gRoom.id;
			for (const auto& member : gRoom.members)
			{
				if (member.id == self) onServer = member.state;
			}
		}

		std::lock_guard lock(gReportMutex);
		if (!roomId)
		{
			// The server starts every player that joins a room as "idle"
			gLastSentState.clear();
			return;
		}

		std::string state = StateName(Session::GetPlayerState());
		if (state == onServer)
		{
			gLastSentState = state;
			return;
		}
		// Not on the server yet: send it when it changed, or again after a while in case the update got lost
		DWORD now = GetTickCount();
		if (state == gLastSentState && now - gLastSentTime < 3000) return;

		gLastSentState = state;
		gLastSentTime = now;
		Json::Value message = Make("state");
		message.Set("state", state);
		Send(message);
	}
}