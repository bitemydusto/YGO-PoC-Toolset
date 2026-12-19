#include "Lobby.h"
#include "Config.h"
#include "Session.h"
#include "Util.h"
#include "WebSocket.h"

#include <Windows.h>
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <mutex>
#include <thread>

namespace Browser::Lobby
{
	namespace
	{
		WebSocket gSocket;
		std::thread gThread;
		std::atomic<bool> gRunning = false;
		std::atomic<bool> gConnected = false;
		std::atomic<uint32_t> gSelfId = 0;

		std::mutex gRoomMutex;
		RoomInfo gRoom;

		// FNV-1a over the card data files, so only players with the same card library can play together
		std::string ComputeFingerprint()
		{
			uint64_t hash = 14695981039346656037ull;
			auto mix = [&hash](const void* data, size_t size)
				{
					const uint8_t* bytes = (const uint8_t*)data;
					for (size_t i = 0; i < size; i++) { hash ^= bytes[i]; hash *= 1099511628211ull; }
				};

			std::vector<std::string> files;
			WIN32_FIND_DATAA find;
			HANDLE handle = FindFirstFileA("data\\bin\\CARD_*.bin", &find);
			if (handle != INVALID_HANDLE_VALUE)
			{
				do
				{
					if (!(find.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) files.push_back(find.cFileName);
				} while (FindNextFileA(handle, &find));
				FindClose(handle);
			}
			std::sort(files.begin(), files.end(), [](const std::string& a, const std::string& b) { return _stricmp(a.c_str(), b.c_str()) < 0; });

			std::vector<char> buffer(64 * 1024);
			for (const auto& name : files)
			{
				mix(name.data(), name.size());
				FILE* file = nullptr;
				if (fopen_s(&file, ("data\\bin\\" + name).c_str(), "rb") != 0 || !file) continue;
				size_t read;
				while ((read = fread(buffer.data(), 1, buffer.size(), file)) > 0) mix(buffer.data(), read);
				fclose(file);
			}
			if (files.empty()) Log("Warning: no data\\bin\\CARD_*.bin files found for the library fingerprint");
			return std::format("{:016x}", hash);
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
					member.ready = player["ready"].AsBool();
					info.members.push_back(member);
				}
			}
			std::lock_guard lock(gRoomMutex);
			gRoom = std::move(info);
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
				Logf("Lobby: connected as client {} to '{}'", gSelfId.load(), message["serverName"].AsString());
				const Config& config = GetConfig();
				if (config.autoJoin && !config.room.empty()) JoinOrCreate(config.room);
			}
			else if (type == "roomState")
			{
				ReadRoom(message["room"]);
				RoomInfo room = GetRoom();
				if (room.id) Logf("Lobby: room '{}' ({} player(s), host {})", room.name, room.members.size(), room.hostId);
				else Log("Lobby: not in a room");
			}
			else if (type == "relay")
			{
				Session::OnRelay((uint32_t)message["from"].AsInt(), message["data"]);
			}
			else if (type == "peerLeft")
			{
				Session::OnPeerLeft((uint32_t)message["id"].AsInt());
			}
			else if (type == "chat")
			{
				Logf("Chat: {}: {}", message["name"].AsString(), message["text"].AsString());
			}
			else if (type == "start")
			{
				Log("Lobby: the host started the match");
				// TODO: move the game into the network duel automatically
			}
			else if (type == "error")
			{
				Logf("Lobby error ({}): {}", message["code"].AsString(), message["message"].AsString());
			}
		}

		void Run()
		{
			const Config& config = GetConfig();
			while (gRunning)
			{
				std::string error;
				Logf("Lobby: connecting to {}", config.server);
				if (!gSocket.Connect(config.server, error))
				{
					Logf("Lobby: {}", error);
					for (int i = 0; i < 50 && gRunning; i++) Sleep(100);
					continue;
				}
				gConnected = true;

				Json::Value hello = Json::Value::MakeObject();
				hello.Set("type", "hello");
				hello.Set("protocol", ProtocolVersion);
				hello.Set("name", config.playerName);
				hello.Set("fingerprint", ComputeFingerprint());
				gSocket.SendText(hello.Dump());

				std::vector<uint8_t> data;
				bool isBinary = false;
				while (gRunning && gSocket.Receive(data, isBinary))
				{
					if (isBinary) Session::OnData(std::move(data));
					else HandleText(std::string(data.begin(), data.end()));
				}

				gSocket.Close();
				gConnected = false;
				gSelfId = 0;
				{
					std::lock_guard lock(gRoomMutex);
					gRoom = {};
				}
				Session::OnLobbyLost();
				Log("Lobby: disconnected");
				for (int i = 0; i < 30 && gRunning; i++) Sleep(100);
			}
		}

		Json::Value Make(const char* type)
		{
			Json::Value message = Json::Value::MakeObject();
			message.Set("type", type);
			return message;
		}
	}

	void Start()
	{
		if (gRunning) return;
		gRunning = true;
		gThread = std::thread(Run);
	}
	void Stop()
	{
		gRunning = false;
		gSocket.Close();
		if (gThread.joinable()) gThread.join();
	}

	bool IsConnected() { return gConnected; }
	uint32_t SelfId() { return gSelfId; }
	uint32_t PeerId()
	{
		std::lock_guard lock(gRoomMutex);
		for (const auto& member : gRoom.members)
		{
			if (member.id != gSelfId) return member.id;
		}
		return 0;
	}
	RoomInfo GetRoom()
	{
		std::lock_guard lock(gRoomMutex);
		return gRoom;
	}

	bool Send(const Json::Value& message)
	{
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
		return gSocket.SendBinary(data, size);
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
	bool SetReady(bool ready)
	{
		Json::Value message = Make("ready");
		message.Set("ready", ready);
		return Send(message);
	}
	bool Chat(const std::string& text)
	{
		Json::Value message = Make("chat");
		message.Set("text", text);
		return Send(message);
	}
	bool StartMatch()
	{
		return Send(Make("start"));
	}
}
