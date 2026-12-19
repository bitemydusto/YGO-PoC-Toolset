#include "Session.h"
#include "FakeAddress.h"
#include "FakePeer.h"
#include "Lobby.h"
#include "Util.h"

#include <objbase.h>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <thread>

namespace Browser::Session
{
	namespace
	{
		// How long a host advert stays valid without being refreshed
		constexpr DWORD AdvertLifetimeMs = 5000;
		// While the game searches: how often the host is asked for its advert, and how often the game gets a response
		constexpr DWORD EnumRequestIntervalMs = 2000;
		constexpr DWORD EnumResponseIntervalMs = 1000;
		constexpr DWORD ConnectTimeoutMs = 10000;

		struct Advert
		{
			bool valid = false;
			uint32_t from = 0;
			std::wstring sessionName;
			std::wstring hostName;
			GUID instance = {};
			GUID application = {};
			DWORD maxPlayers = 2;
			DWORD lastSeen = 0;
		};

		struct State
		{
			FakePeer* peer = nullptr;
			PVOID context = nullptr;
			PFNDPNMESSAGEHANDLER handler = nullptr;

			std::wstring localName;
			DPNID localId = 0;

			// Hosting
			bool hosting = false;
			std::wstring sessionName;
			GUID instance = {};
			GUID application = {};
			DWORD maxPlayers = 2;

			// The other player, once connected
			bool connected = false;
			uint32_t remoteClient = 0;
			DPNID remoteId = 0;
			std::wstring remoteName;
			bool remoteIsHost = false;

			// Searching
			bool enumActive = false;
			DPNHANDLE enumHandle = 0;
			GUID enumApplication = {};
			bool enumFilter = false;
			DWORD lastEnumRequest = 0;
			DWORD lastEnumResponse = 0;
			Advert advert;

			// Joining
			bool connecting = false;
			DPNHANDLE connectHandle = 0;
			DWORD connectStarted = 0;

			DPNHANDLE nextHandle = 1;
			std::map<DPNHANDLE, std::vector<uint8_t>> heldBuffers;
		};

		std::mutex gMutex;
		State gState;

		// All asynchronous DirectPlay messages are delivered from this one thread, in order
		std::mutex gQueueMutex;
		std::condition_variable gQueueSignal;
		std::deque<std::function<void()>> gQueue;
		std::thread gDispatcher;
		bool gRunning = false;

		DPNID IdFor(uint32_t clientId)
		{
			return 0x00010000u | clientId;
		}
		DPNHANDLE NewHandle()
		{
			DPNHANDLE handle = gState.nextHandle++;
			if (gState.nextHandle == 0) gState.nextHandle = 1;
			return handle;
		}

		void Post(std::function<void()> work)
		{
			{
				std::lock_guard lock(gQueueMutex);
				gQueue.push_back(std::move(work));
			}
			gQueueSignal.notify_one();
		}

		// Calls the game's message handler. Never call with gMutex held: the game calls back into the peer.
		HRESULT Deliver(DWORD type, void* message)
		{
			PFNDPNMESSAGEHANDLER handler;
			PVOID context;
			{
				std::lock_guard lock(gMutex);
				handler = gState.handler;
				context = gState.context;
			}
			if (!handler) return S_OK;
			return handler(context, type, message);
		}

		void DeliverCreatePlayer(DPNID id)
		{
			DPNMSG_CREATE_PLAYER message = { sizeof(message), id, nullptr };
			Deliver(DPN_MSGID_CREATE_PLAYER, &message);
		}
		void DeliverDestroyPlayer(DPNID id, DWORD reason)
		{
			DPNMSG_DESTROY_PLAYER message = { sizeof(message), id, nullptr, reason };
			Deliver(DPN_MSGID_DESTROY_PLAYER, &message);
		}
		void DeliverConnectComplete(DPNHANDLE handle, HRESULT result, DPNID localId)
		{
			DPNMSG_CONNECT_COMPLETE message = {};
			message.dwSize = sizeof(message);
			message.hAsyncOp = handle;
			message.hResultCode = result;
			message.dpnidLocal = localId;
			Deliver(DPN_MSGID_CONNECT_COMPLETE, &message);
		}
		void DeliverAsyncOpComplete(DPNHANDLE handle, HRESULT result)
		{
			DPNMSG_ASYNC_OP_COMPLETE message = { sizeof(message), handle, nullptr, result };
			Deliver(DPN_MSGID_ASYNC_OP_COMPLETE, &message);
		}
		void DeliverTerminate(HRESULT result)
		{
			DPNMSG_TERMINATE_SESSION message = { sizeof(message), result, nullptr, 0 };
			Deliver(DPN_MSGID_TERMINATE_SESSION, &message);
		}

		// Tells the game about the host in the room (the advert), as if it answered the search
		void DeliverEnumResponse()
		{
			Advert advert;
			{
				std::lock_guard lock(gMutex);
				if (!gState.enumActive || !gState.advert.valid) return;
				if (gState.enumFilter && !IsEqualGUID(gState.enumApplication, gState.advert.application)) return;
				advert = gState.advert;
				gState.lastEnumResponse = GetTickCount();
			}

			std::wstring sessionName = advert.sessionName;
			DPN_APPLICATION_DESC desc = {};
			desc.dwSize = sizeof(desc);
			desc.guidInstance = advert.instance;
			desc.guidApplication = advert.application;
			desc.dwMaxPlayers = advert.maxPlayers;
			desc.dwCurrentPlayers = 1;
			desc.pwszSessionName = sessionName.data();

			// The game duplicates both addresses and keeps the copies
			DPlay::FakeAddress* sender = new DPlay::FakeAddress();
			DPlay::FakeAddress* device = new DPlay::FakeAddress();
			sender->SetSP(&CLSID_DP8SP_TCPIP);
			device->SetSP(&CLSID_DP8SP_TCPIP);
			std::wstring host = L"lobby-" + std::to_wstring(advert.from);
			sender->AddComponent(L"hostname", host.c_str(), (DWORD)((host.size() + 1) * sizeof(WCHAR)), DPNA_DATATYPE_STRING);

			DPNMSG_ENUM_HOSTS_RESPONSE message = {};
			message.dwSize = sizeof(message);
			message.pAddressSender = sender;
			message.pAddressDevice = device;
			message.pApplicationDescription = &desc;
			message.dwRoundTripLatencyMS = 50;
			Deliver(DPN_MSGID_ENUM_HOSTS_RESPONSE, &message);

			sender->Release();
			device->Release();
		}

		Json::Value MakeRelay(const char* op)
		{
			Json::Value message = Json::Value::MakeObject();
			message.Set("op", op);
			return message;
		}
		void SendAdvert()
		{
			Json::Value message = MakeRelay("host");
			{
				std::lock_guard lock(gMutex);
				if (!gState.hosting || gState.connected) return;
				message.Set("session", Narrow(gState.sessionName));
				message.Set("name", Narrow(gState.localName));
				message.Set("instance", GuidToString(gState.instance));
				message.Set("application", GuidToString(gState.application));
				message.Set("maxPlayers", gState.maxPlayers);
			}
			Lobby::SendRelay(message);
		}

		// The other player is gone: tell the game the way DirectPlay would
		void RemoteGone(DWORD reason)
		{
			DPNID remoteId;
			bool wasHost;
			{
				std::lock_guard lock(gMutex);
				if (!gState.connected) return;
				remoteId = gState.remoteId;
				wasHost = gState.remoteIsHost;
				gState.connected = false;
				gState.remoteClient = 0;
				gState.remoteId = 0;
				gState.remoteName.clear();
				gState.remoteIsHost = false;
			}
			Logf("Session: the other player left (reason {})", reason);
			DeliverDestroyPlayer(remoteId, reason);
			// Sessions don't migrate the host: when the host leaves, the session ends for the guest
			if (wasHost) DeliverTerminate(DPNERR_CONNECTIONLOST);
		}

		void FailConnect(HRESULT result)
		{
			DPNHANDLE handle;
			{
				std::lock_guard lock(gMutex);
				if (!gState.connecting) return;
				gState.connecting = false;
				handle = gState.connectHandle;
			}
			Logf("Session: joining failed (0x{:08X})", (uint32_t)result);
			DeliverConnectComplete(handle, result, 0);
		}

		void Tick()
		{
			DWORD now = GetTickCount();
			bool requestAdvert = false;
			bool respond = false;
			bool connectTimedOut = false;
			{
				std::lock_guard lock(gMutex);
				if (gState.advert.valid && now - gState.advert.lastSeen > AdvertLifetimeMs) gState.advert.valid = false;
				if (gState.enumActive)
				{
					if (now - gState.lastEnumRequest >= EnumRequestIntervalMs)
					{
						gState.lastEnumRequest = now;
						requestAdvert = true;
					}
					respond = gState.advert.valid && now - gState.lastEnumResponse >= EnumResponseIntervalMs;
				}
				connectTimedOut = gState.connecting && now - gState.connectStarted > ConnectTimeoutMs;
			}
			if (requestAdvert) Lobby::SendRelay(MakeRelay("enum"));
			if (respond) DeliverEnumResponse();
			if (connectTimedOut) FailConnect(DPNERR_NOCONNECTION);
		}

		void DispatcherLoop()
		{
			while (true)
			{
				std::function<void()> work;
				{
					std::unique_lock lock(gQueueMutex);
					gQueueSignal.wait_for(lock, std::chrono::milliseconds(250), [] { return !gQueue.empty() || !gRunning; });
					if (!gRunning) return;
					if (!gQueue.empty())
					{
						work = std::move(gQueue.front());
						gQueue.pop_front();
					}
				}
				if (work) work();
				Tick();
				// Keeps this player's state in the lobby room up to date (sends only when it changed)
				Lobby::ReportSessionState();
			}
		}

		// Relayed session messages, on the dispatcher thread
		void HandleRelay(uint32_t from, const Json::Value& message)
		{
			const std::string& op = message["op"].AsString();

			if (op == "host")
			{
				Advert advert;
				advert.valid = true;
				advert.from = from;
				advert.sessionName = Widen(message["session"].AsString());
				advert.hostName = Widen(message["name"].AsString());
				advert.maxPlayers = (DWORD)message["maxPlayers"].AsInt(2);
				advert.lastSeen = GetTickCount();
				if (!GuidFromString(message["instance"].AsString(), advert.instance) ||
					!GuidFromString(message["application"].AsString(), advert.application)) return;

				bool respond;
				{
					std::lock_guard lock(gMutex);
					gState.advert = advert;
					respond = gState.enumActive;
				}
				if (respond) DeliverEnumResponse();
			}
			else if (op == "unhost")
			{
				std::lock_guard lock(gMutex);
				if (gState.advert.from == from) gState.advert.valid = false;
			}
			else if (op == "enum")
			{
				SendAdvert();
			}
			else if (op == "connect")
			{
				DPNID remoteId = 0;
				bool accept = false;
				std::wstring localName;
				{
					std::lock_guard lock(gMutex);
					if (gState.hosting && !gState.connected)
					{
						accept = true;
						gState.connected = true;
						gState.remoteClient = from;
						gState.remoteId = remoteId = IdFor(from);
						gState.remoteName = Widen(message["name"].AsString());
						gState.remoteIsHost = false;
						localName = gState.localName;
					}
				}
				Json::Value reply = MakeRelay(accept ? "accept" : "reject");
				if (accept) reply.Set("name", Narrow(localName));
				Lobby::SendRelay(reply);

				if (accept)
				{
					Logf("Session: player {} joined", from);
					DeliverCreatePlayer(remoteId);
				}
			}
			else if (op == "accept")
			{
				DPNHANDLE handle;
				DPNID localId, remoteId;
				{
					std::lock_guard lock(gMutex);
					if (!gState.connecting) return;
					gState.connecting = false;
					handle = gState.connectHandle;
					gState.connected = true;
					gState.remoteClient = from;
					gState.remoteId = remoteId = IdFor(from);
					gState.remoteName = Widen(message["name"].AsString());
					gState.remoteIsHost = true;
					gState.localId = localId = IdFor(Lobby::SelfId());
					gState.sessionName = gState.advert.sessionName;
					gState.instance = gState.advert.instance;
					gState.application = gState.advert.application;
					gState.maxPlayers = gState.advert.maxPlayers;
				}
				Logf("Session: joined player {}", from);
				DeliverCreatePlayer(localId);
				DeliverCreatePlayer(remoteId);
				DeliverConnectComplete(handle, S_OK, localId);
			}
			else if (op == "reject")
			{
				FailConnect(DPNERR_HOSTREJECTEDCONNECTION);
			}
			else if (op == "info")
			{
				DPNID remoteId = 0;
				{
					std::lock_guard lock(gMutex);
					if (!gState.connected || gState.remoteClient != from) return;
					gState.remoteName = Widen(message["name"].AsString());
					remoteId = gState.remoteId;
				}
				DPNMSG_PEER_INFO info = { sizeof(info), remoteId, nullptr };
				Deliver(DPN_MSGID_PEER_INFO, &info);
			}
			else if (op == "close")
			{
				bool fromRemote;
				{
					std::lock_guard lock(gMutex);
					fromRemote = gState.connected && gState.remoteClient == from;
				}
				if (fromRemote) RemoteGone(DPNDESTROYPLAYERREASON_NORMAL);
			}
		}

		std::wstring InfoName(const DPN_PLAYER_INFO* info)
		{
			if (!(info->dwInfoFlags & DPNINFO_NAME) || !info->pwszName) return {};
			return info->pwszName;
		}
	}

	void Start()
	{
		if (gRunning) return;
		gRunning = true;
		gDispatcher = std::thread(DispatcherLoop);
	}
	void Stop()
	{
		{
			std::lock_guard lock(gQueueMutex);
			gRunning = false;
		}
		gQueueSignal.notify_all();
		if (gDispatcher.joinable()) gDispatcher.join();
	}

	PlayerState GetPlayerState()
	{
		std::lock_guard lock(gMutex);
		if (gState.connected) return PlayerState::Playing;
		if (gState.hosting) return PlayerState::Hosting;
		if (gState.enumActive)
		{
			bool listed = gState.advert.valid &&
				(!gState.enumFilter || IsEqualGUID(gState.enumApplication, gState.advert.application));
			return listed ? PlayerState::CanJoin : PlayerState::Searching;
		}
		return PlayerState::Idle;
	}

	HRESULT Initialize(FakePeer* peer, PVOID context, PFNDPNMESSAGEHANDLER handler)
	{
		std::lock_guard lock(gMutex);
		gState = State{};
		gState.peer = peer;
		gState.context = context;
		gState.handler = handler;
		Log("Session: initialized");
		return S_OK;
	}

	HRESULT Host(const DPN_APPLICATION_DESC* desc)
	{
		DPNID localId;
		{
			std::lock_guard lock(gMutex);
			if (gState.hosting || gState.connected) return DPNERR_GENERIC;
			gState.hosting = true;
			gState.sessionName = desc->pwszSessionName ? desc->pwszSessionName : L"";
			gState.application = desc->guidApplication;
			gState.maxPlayers = desc->dwMaxPlayers ? desc->dwMaxPlayers : 2;
			CoCreateGuid(&gState.instance);
			gState.localId = localId = IdFor(Lobby::SelfId());
		}
		if (!Lobby::IsConnected()) Log("Session: hosting, but not connected to the lobby server: nobody can join");
		else if (Lobby::GetRoom().id == 0) Log("Session: hosting, but not in a lobby room: nobody can join");
		else Log("Session: hosting");

		SendAdvert();
		// DirectPlay creates the host's own player before Host returns
		DeliverCreatePlayer(localId);
		return S_OK;
	}

	HRESULT EnumHosts(const DPN_APPLICATION_DESC* filter, DPNHANDLE* handle)
	{
		DPNHANDLE newHandle;
		bool respond;
		{
			std::lock_guard lock(gMutex);
			if (gState.enumActive) return DPNERR_GENERIC;
			gState.enumActive = true;
			gState.enumHandle = newHandle = NewHandle();
			gState.enumFilter = filter && !IsEqualGUID(filter->guidApplication, GUID{});
			if (gState.enumFilter) gState.enumApplication = filter->guidApplication;
			gState.lastEnumRequest = GetTickCount();
			gState.lastEnumResponse = 0;
			respond = gState.advert.valid;
		}
		if (handle) *handle = newHandle;
		Log("Session: searching for the host in the room");
		Lobby::SendRelay(MakeRelay("enum"));
		if (respond) Post(DeliverEnumResponse);
		return DPNSUCCESS_PENDING;
	}

	HRESULT Connect(const DPN_APPLICATION_DESC*, DPNHANDLE* handle)
	{
		DPNHANDLE newHandle;
		std::wstring localName;
		bool haveHost;
		{
			std::lock_guard lock(gMutex);
			if (gState.connecting || gState.connected || gState.hosting) return DPNERR_GENERIC;
			gState.connecting = true;
			gState.connectHandle = newHandle = NewHandle();
			gState.connectStarted = GetTickCount();
			localName = gState.localName;
			haveHost = gState.advert.valid;
		}
		if (handle) *handle = newHandle;

		if (!haveHost)
		{
			Post([] { FailConnect(DPNERR_NOCONNECTION); });
			return DPNSUCCESS_PENDING;
		}
		Log("Session: joining the host in the room");
		Json::Value message = MakeRelay("connect");
		message.Set("name", Narrow(localName));
		Lobby::SendRelay(message);
		return DPNSUCCESS_PENDING;
	}

	HRESULT Cancel(DPNHANDLE handle)
	{
		bool cancelEnum = false;
		bool cancelConnect = false;
		DPNHANDLE enumHandle = 0;
		{
			std::lock_guard lock(gMutex);
			if (gState.enumActive && (handle == 0 || handle == gState.enumHandle))
			{
				gState.enumActive = false;
				enumHandle = gState.enumHandle;
				cancelEnum = true;
			}
			if (gState.connecting && (handle == 0 || handle == gState.connectHandle)) cancelConnect = true;
		}
		if (!cancelEnum && !cancelConnect) return DPNERR_INVALIDHANDLE;
		// DirectPlay reports cancelled operations through the handler, not from inside CancelAsyncOperation
		if (cancelEnum) Post([enumHandle] { DeliverAsyncOpComplete(enumHandle, DPNERR_USERCANCEL); });
		if (cancelConnect) Post([] { FailConnect(DPNERR_USERCANCEL); });
		return S_OK;
	}

	HRESULT SendTo(DPNID target, const DPN_BUFFER_DESC* buffers, DWORD count, DPNHANDLE* handle, DWORD flags)
	{
		bool toRemote;
		{
			std::lock_guard lock(gMutex);
			if (!gState.connected) return DPNERR_NOCONNECTION;
			// 0 is DPNID_ALL_PLAYERS_GROUP
			toRemote = target == gState.remoteId || target == 0;
			if (target != gState.remoteId && target != gState.localId && target != 0) return DPNERR_INVALIDPLAYER;
			if (handle) *handle = NewHandle();
		}
		if (toRemote)
		{
			std::vector<uint8_t> data;
			for (DWORD i = 0; i < count; i++)
			{
				data.insert(data.end(), buffers[i].pBufferData, buffers[i].pBufferData + buffers[i].dwBufferSize);
			}
			if (!Lobby::SendData(data.data(), data.size())) return DPNERR_CONNECTIONLOST;
		}
		// DPNSEND_SYNC
		return (flags & 0x80000000) ? S_OK : DPNSUCCESS_PENDING;
	}

	HRESULT SetLocalInfo(const DPN_PLAYER_INFO* info)
	{
		bool notify;
		std::wstring name = InfoName(info);
		{
			std::lock_guard lock(gMutex);
			if (!(info->dwInfoFlags & DPNINFO_NAME)) return S_OK;
			gState.localName = name;
			notify = gState.connected;
		}
		if (notify)
		{
			Json::Value message = MakeRelay("info");
			message.Set("name", Narrow(name));
			Lobby::SendRelay(message);
		}
		return S_OK;
	}

	HRESULT GetPlayerInfo(DPNID id, DPN_PLAYER_INFO* info, DWORD* size)
	{
		if (!size) return DPNERR_INVALIDPARAM;

		std::wstring name;
		DWORD flags = 0;
		{
			std::lock_guard lock(gMutex);
			if (id == gState.localId)
			{
				name = gState.localName;
				flags = DPNPLAYER_LOCAL | (gState.hosting ? DPNPLAYER_HOST : 0);
			}
			else if (gState.connected && id == gState.remoteId)
			{
				name = gState.remoteName;
				flags = gState.remoteIsHost ? DPNPLAYER_HOST : 0;
			}
			else return DPNERR_INVALIDPLAYER;
		}

		DWORD needed = (DWORD)(sizeof(DPN_PLAYER_INFO) + (name.size() + 1) * sizeof(WCHAR));
		if (!info || *size < needed)
		{
			*size = needed;
			return DPNERR_BUFFERTOOSMALL;
		}
		WCHAR* nameCopy = (WCHAR*)(info + 1);
		memcpy(nameCopy, name.c_str(), (name.size() + 1) * sizeof(WCHAR));
		info->dwInfoFlags = DPNINFO_NAME;
		info->pwszName = nameCopy;
		info->pvData = nullptr;
		info->dwDataSize = 0;
		info->dwPlayerFlags = flags;
		*size = needed;
		return S_OK;
	}

	HRESULT GetApplicationDesc(DPN_APPLICATION_DESC* desc, DWORD* size)
	{
		if (!size) return DPNERR_INVALIDPARAM;
		std::wstring name;
		DPN_APPLICATION_DESC result = {};
		{
			std::lock_guard lock(gMutex);
			if (!gState.hosting && !gState.connected) return DPNERR_NOCONNECTION;
			name = gState.sessionName;
			result.dwSize = sizeof(result);
			result.guidInstance = gState.instance;
			result.guidApplication = gState.application;
			result.dwMaxPlayers = gState.maxPlayers;
			result.dwCurrentPlayers = gState.connected ? 2 : 1;
		}
		DWORD needed = (DWORD)(sizeof(DPN_APPLICATION_DESC) + (name.size() + 1) * sizeof(WCHAR));
		if (!desc || *size < needed)
		{
			*size = needed;
			return DPNERR_BUFFERTOOSMALL;
		}
		WCHAR* nameCopy = (WCHAR*)(desc + 1);
		memcpy(nameCopy, name.c_str(), (name.size() + 1) * sizeof(WCHAR));
		result.pwszSessionName = nameCopy;
		*desc = result;
		*size = needed;
		return S_OK;
	}

	HRESULT EnumPlayers(DPNID* ids, DWORD* count)
	{
		if (!count) return DPNERR_INVALIDPARAM;
		std::vector<DPNID> players;
		{
			std::lock_guard lock(gMutex);
			if (gState.hosting || gState.connected) players.push_back(gState.localId);
			if (gState.connected) players.push_back(gState.remoteId);
		}
		if (!ids || *count < players.size())
		{
			*count = (DWORD)players.size();
			return DPNERR_BUFFERTOOSMALL;
		}
		for (size_t i = 0; i < players.size(); i++) ids[i] = players[i];
		*count = (DWORD)players.size();
		return S_OK;
	}

	HRESULT Close(FakePeer* peer)
	{
		bool wasConnected, wasHosting, hadSession;
		DPNID localId, remoteId;
		{
			std::lock_guard lock(gMutex);
			if (gState.peer != peer) return S_OK;
			wasConnected = gState.connected;
			wasHosting = gState.hosting;
			hadSession = wasConnected || wasHosting;
			localId = gState.localId;
			remoteId = gState.remoteId;
		}
		if (wasConnected) Lobby::SendRelay(MakeRelay("close"));
		if (wasHosting) Lobby::SendRelay(MakeRelay("unhost"));

		// Like DirectPlay: every player is destroyed before Close returns, then nothing more is delivered
		if (wasConnected) DeliverDestroyPlayer(remoteId, DPNDESTROYPLAYERREASON_NORMAL);
		if (hadSession) DeliverDestroyPlayer(localId, DPNDESTROYPLAYERREASON_NORMAL);

		{
			std::lock_guard lock(gMutex);
			gState = State{};
		}
		{
			// Drop messages that were queued for the closed session
			std::lock_guard lock(gQueueMutex);
			gQueue.clear();
		}
		Log("Session: closed");
		return S_OK;
	}

	HRESULT ReturnBuffer(DPNHANDLE handle)
	{
		std::lock_guard lock(gMutex);
		return gState.heldBuffers.erase(handle) ? S_OK : DPNERR_INVALIDHANDLE;
	}

	void Detach(FakePeer* peer)
	{
		std::lock_guard lock(gMutex);
		if (gState.peer == peer) gState = State{};
	}

	void OnRelay(uint32_t from, const Json::Value& message)
	{
		Json::Value copy = message;
		Post([from, copy] { HandleRelay(from, copy); });
	}

	void OnData(std::vector<uint8_t>&& data)
	{
		Post([data = std::move(data)]() mutable
			{
				DPNID remoteId;
				DPNHANDLE handle;
				{
					std::lock_guard lock(gMutex);
					if (!gState.connected) return;
					remoteId = gState.remoteId;
					handle = NewHandle();
				}
				DPNMSG_RECEIVE message = {};
				message.dwSize = sizeof(message);
				message.dpnidSender = remoteId;
				message.pReceiveData = data.data();
				message.dwReceiveDataSize = (DWORD)data.size();
				message.hBufferHandle = handle;

				// The game copies the data and returns S_OK. If it ever keeps the buffer, it hands it back with ReturnBuffer.
				if (Deliver(DPN_MSGID_RECEIVE, &message) == DPNSUCCESS_PENDING)
				{
					std::lock_guard lock(gMutex);
					gState.heldBuffers[handle] = std::move(data);
				}
			});
	}

	void OnPeerLeft(uint32_t clientId)
	{
		Post([clientId]
			{
				bool isRemote, isAdvert, wasConnecting;
				{
					std::lock_guard lock(gMutex);
					isRemote = gState.connected && gState.remoteClient == clientId;
					isAdvert = gState.advert.valid && gState.advert.from == clientId;
					if (isAdvert) gState.advert.valid = false;
					wasConnecting = gState.connecting && isAdvert;
				}
				if (isRemote) RemoteGone(DPNDESTROYPLAYERREASON_CONNECTIONLOST);
				if (wasConnecting) FailConnect(DPNERR_NOCONNECTION);
			});
	}

	void OnLobbyLost()
	{
		Post([]
			{
				{
					std::lock_guard lock(gMutex);
					gState.advert.valid = false;
				}
				RemoteGone(DPNDESTROYPLAYERREASON_CONNECTIONLOST);
				FailConnect(DPNERR_NOCONNECTION);
			});
	}
}
