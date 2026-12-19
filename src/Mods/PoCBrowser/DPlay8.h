#pragma once

// The parts of DirectPlay 8 (dplay8.h / dpaddr.h) the game uses. Those headers are no longer in the Windows SDK,
// so the types are declared here. Layouts are the 32-bit DirectX 8/9 ones, checked against Joey_PC.exe.

#include <Windows.h>
#include <cstdint>

namespace Browser::DPlay
{
	typedef DWORD DPNID;
	typedef DWORD DPNHANDLE;
	typedef HRESULT(WINAPI* PFNDPNMESSAGEHANDLER)(PVOID pvUserContext, DWORD dwMessageType, PVOID pMessage);

	// {286F484D-375E-4458-A272-B138E2F80A6A}
	inline constexpr GUID CLSID_DirectPlay8Peer = { 0x286f484d, 0x375e, 0x4458, { 0xa2, 0x72, 0xb1, 0x38, 0xe2, 0xf8, 0x0a, 0x6a } };
	// {5102DACF-241B-11D3-AEA7-006097B01411}
	inline constexpr GUID IID_IDirectPlay8Peer = { 0x5102dacf, 0x241b, 0x11d3, { 0xae, 0xa7, 0x00, 0x60, 0x97, 0xb0, 0x14, 0x11 } };
	// {934A9523-A3CA-4BC5-ADA0-D6D95D979421}
	inline constexpr GUID CLSID_DirectPlay8Address = { 0x934a9523, 0xa3ca, 0x4bc5, { 0xad, 0xa0, 0xd6, 0xd9, 0x5d, 0x97, 0x94, 0x21 } };
	// {83783300-4063-4C8A-9DB3-82830A7FEB31}
	inline constexpr GUID IID_IDirectPlay8Address = { 0x83783300, 0x4063, 0x4c8a, { 0x9d, 0xb3, 0x82, 0x83, 0x0a, 0x7f, 0xeb, 0x31 } };
	// {EBFE7BA0-628D-11D2-AE0F-006097B01411}
	inline constexpr GUID CLSID_DP8SP_TCPIP = { 0xebfe7ba0, 0x628d, 0x11d2, { 0xae, 0x0f, 0x00, 0x60, 0x97, 0xb0, 0x14, 0x11 } };

	// Message IDs
	inline constexpr DWORD DPN_MSGID_ASYNC_OP_COMPLETE = 0xFFFF0003;
	inline constexpr DWORD DPN_MSGID_CONNECT_COMPLETE = 0xFFFF0005;
	inline constexpr DWORD DPN_MSGID_CREATE_PLAYER = 0xFFFF0007;
	inline constexpr DWORD DPN_MSGID_DESTROY_PLAYER = 0xFFFF0009;
	inline constexpr DWORD DPN_MSGID_ENUM_HOSTS_RESPONSE = 0xFFFF000B;
	inline constexpr DWORD DPN_MSGID_PEER_INFO = 0xFFFF0010;
	inline constexpr DWORD DPN_MSGID_RECEIVE = 0xFFFF0011;
	inline constexpr DWORD DPN_MSGID_TERMINATE_SESSION = 0xFFFF0016;

	// Results
	inline constexpr HRESULT DPN_OK = S_OK;
	inline constexpr HRESULT DPNSUCCESS_PENDING = (HRESULT)0x0015800E;
	inline constexpr HRESULT DPNERR_GENERIC = E_FAIL;
	inline constexpr HRESULT DPNERR_INVALIDPARAM = E_INVALIDARG;
	inline constexpr HRESULT DPNERR_BUFFERTOOSMALL = (HRESULT)0x80158100;
	inline constexpr HRESULT DPNERR_CONNECTIONLOST = (HRESULT)0x80158160;
	inline constexpr HRESULT DPNERR_DOESNOTEXIST = (HRESULT)0x80158210;
	inline constexpr HRESULT DPNERR_HOSTREJECTEDCONNECTION = (HRESULT)0x80158260;
	inline constexpr HRESULT DPNERR_INVALIDHANDLE = (HRESULT)0x80158300;
	inline constexpr HRESULT DPNERR_INVALIDPLAYER = (HRESULT)0x80158370;
	inline constexpr HRESULT DPNERR_NOCONNECTION = (HRESULT)0x801583E0;
	inline constexpr HRESULT DPNERR_USERCANCEL = (HRESULT)0x80158530;

	// Flags
	inline constexpr DWORD DPNPLAYER_LOCAL = 0x0002;
	inline constexpr DWORD DPNPLAYER_HOST = 0x0004;
	inline constexpr DWORD DPNINFO_NAME = 0x0001;
	inline constexpr DWORD DPNENUM_PLAYERS = 0x0001;
	inline constexpr DWORD DPNDESTROYPLAYERREASON_NORMAL = 0x0001;
	inline constexpr DWORD DPNDESTROYPLAYERREASON_CONNECTIONLOST = 0x0002;
	inline constexpr DWORD DPNA_DATATYPE_STRING = 0x0001;
	inline constexpr DWORD DPNA_DATATYPE_DWORD = 0x0002;
	inline constexpr DWORD DPNA_DATATYPE_GUID = 0x0003;
	inline constexpr DWORD DPNA_DATATYPE_BINARY = 0x0004;
	inline constexpr DWORD DPNA_DATATYPE_STRING_ANSI = 0x0005;

#pragma pack(push, 4)
	struct DPN_BUFFER_DESC
	{
		DWORD dwBufferSize;
		BYTE* pBufferData;
	};
	struct DPN_APPLICATION_DESC
	{
		DWORD dwSize;
		DWORD dwFlags;
		GUID guidInstance;
		GUID guidApplication;
		DWORD dwMaxPlayers;
		DWORD dwCurrentPlayers;
		WCHAR* pwszSessionName;
		WCHAR* pwszPassword;
		PVOID pvReservedData;
		DWORD dwReservedDataSize;
		PVOID pvApplicationReservedData;
		DWORD dwApplicationReservedDataSize;
	};
	struct DPN_PLAYER_INFO
	{
		DWORD dwSize;
		DWORD dwInfoFlags;
		WCHAR* pwszName;
		PVOID pvData;
		DWORD dwDataSize;
		DWORD dwPlayerFlags;
	};
	struct DPN_SP_CAPS
	{
		DWORD dwSize;
		DWORD dwFlags;
		DWORD dwNumThreads;
		DWORD dwDefaultEnumCount;
		DWORD dwDefaultEnumRetryInterval;
		DWORD dwDefaultEnumTimeout;
		DWORD dwMaxEnumPayloadSize;
		DWORD dwBuffersPerThread;
		DWORD dwSystemBufferSize;
	};
	struct DPN_SERVICE_PROVIDER_INFO
	{
		DWORD dwFlags;
		GUID guid;
		WCHAR* pwszName;
		PVOID pvReserved;
		DWORD dwReserved;
	};

	struct DPNMSG_CREATE_PLAYER
	{
		DWORD dwSize;
		DPNID dpnidPlayer;
		PVOID pvPlayerContext;
	};
	struct DPNMSG_DESTROY_PLAYER
	{
		DWORD dwSize;
		DPNID dpnidPlayer;
		PVOID pvPlayerContext;
		DWORD dwReason;
	};
	struct DPNMSG_RECEIVE
	{
		DWORD dwSize;
		DPNID dpnidSender;
		PVOID pvPlayerContext;
		BYTE* pReceiveData;
		DWORD dwReceiveDataSize;
		DPNHANDLE hBufferHandle;
		DWORD dwReceiveFlags;
	};
	struct DPNMSG_CONNECT_COMPLETE
	{
		DWORD dwSize;
		DPNHANDLE hAsyncOp;
		PVOID pvUserContext;
		HRESULT hResultCode;
		PVOID pvApplicationReplyData;
		DWORD dwApplicationReplyDataSize;
		DPNID dpnidLocal;
	};
	struct DPNMSG_ASYNC_OP_COMPLETE
	{
		DWORD dwSize;
		DPNHANDLE hAsyncOp;
		PVOID pvUserContext;
		HRESULT hResultCode;
	};
	// Field order checked against the game (FUN_00401770 reads the application description at +0xc)
	struct DPNMSG_ENUM_HOSTS_RESPONSE
	{
		DWORD dwSize;
		IUnknown* pAddressSender;
		IUnknown* pAddressDevice;
		const DPN_APPLICATION_DESC* pApplicationDescription;
		PVOID pvResponseData;
		DWORD dwResponseDataSize;
		PVOID pvUserContext;
		DWORD dwRoundTripLatencyMS;
	};
	struct DPNMSG_PEER_INFO
	{
		DWORD dwSize;
		DPNID dpnidPeer;
		PVOID pvPlayerContext;
	};
	struct DPNMSG_TERMINATE_SESSION
	{
		DWORD dwSize;
		HRESULT hResultCode;
		PVOID pvTerminateData;
		DWORD dwTerminateDataSize;
	};
#pragma pack(pop)

	static_assert(sizeof(void*) != 4 || sizeof(DPN_APPLICATION_DESC) == 0x48, "DPN_APPLICATION_DESC must be 0x48 bytes");
	static_assert(sizeof(void*) != 4 || sizeof(DPN_PLAYER_INFO) == 0x18, "DPN_PLAYER_INFO must be 0x18 bytes");
	static_assert(sizeof(DPN_SP_CAPS) == 0x24, "DPN_SP_CAPS must be 0x24 bytes");

	// IDirectPlay8Address, in vtable order. Offsets used by the game: Duplicate 0x14, SetSP 0x34, AddComponent 0x48.
	struct IDirectPlay8Address : IUnknown
	{
		virtual HRESULT STDMETHODCALLTYPE BuildFromURLW(WCHAR* pwszSourceURL) = 0;
		virtual HRESULT STDMETHODCALLTYPE BuildFromURLA(CHAR* pszSourceURL) = 0;
		virtual HRESULT STDMETHODCALLTYPE Duplicate(IDirectPlay8Address** ppdpaNewAddress) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetEqual(IDirectPlay8Address* pdpaAddress) = 0;
		virtual HRESULT STDMETHODCALLTYPE IsEqual(IDirectPlay8Address* pdpaAddress) = 0;
		virtual HRESULT STDMETHODCALLTYPE Clear() = 0;
		virtual HRESULT STDMETHODCALLTYPE GetURLW(WCHAR* pwszURL, DWORD* pdwNumChars) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetURLA(CHAR* pszURL, DWORD* pdwNumChars) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetSP(GUID* pguidSP) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetUserData(void* pvUserData, DWORD* pdwBufferSize) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetSP(const GUID* pguidSP) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetUserData(const void* pvUserData, DWORD dwDataSize) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetNumComponents(DWORD* pdwNumComponents) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetComponentByName(const WCHAR* pwszName, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetComponentByIndex(DWORD dwComponentID, WCHAR* pwszName, DWORD* pdwNameLen, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType) = 0;
		virtual HRESULT STDMETHODCALLTYPE AddComponent(const WCHAR* pwszName, const void* lpvData, DWORD dwDataSize, DWORD dwDataType) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetDevice(GUID* pDevGuid) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetDevice(const GUID* devGuid) = 0;
		virtual HRESULT STDMETHODCALLTYPE BuildFromDirectPlay4Address(void* pvAddress, DWORD dwDataSize) = 0;
	};

	// IDirectPlay8Peer, in vtable order. Offsets used by the game: Initialize 0x0c, CancelAsyncOperation 0x14,
	// Connect 0x18, SendTo 0x1c, Host 0x24, SetPeerInfo 0x50, GetPeerInfo 0x54, Close 0x60, EnumHosts 0x64, GetSPCaps 0x84.
	struct IDirectPlay8Peer : IUnknown
	{
		virtual HRESULT STDMETHODCALLTYPE Initialize(PVOID pvUserContext, PFNDPNMESSAGEHANDLER pfn, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE EnumServiceProviders(const GUID* pguidServiceProvider, const GUID* pguidApplication, DPN_SERVICE_PROVIDER_INFO* pSPInfoBuffer, DWORD* pcbEnumData, DWORD* pcReturned, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE CancelAsyncOperation(DPNHANDLE hAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE Connect(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address* pHostAddr, IDirectPlay8Address* pDeviceInfo, const void* pdnSecurity, const void* pdnCredentials, const void* pvUserConnectData, DWORD dwUserConnectDataSize, void* pvPlayerContext, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SendTo(DPNID dpnid, const DPN_BUFFER_DESC* prgBufferDesc, DWORD cBufferDesc, DWORD dwTimeOut, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetSendQueueInfo(DPNID dpnid, DWORD* pdwNumMsgs, DWORD* pdwNumBytes, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE Host(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address** prgpDeviceInfo, DWORD cDeviceInfo, const void* pdnSecurity, const void* pdnCredentials, void* pvPlayerContext, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetApplicationDesc(DPN_APPLICATION_DESC* pAppDescBuffer, DWORD* pcbDataSize, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetApplicationDesc(const DPN_APPLICATION_DESC* pad, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE CreateGroup(const void* pdpnGroupInfo, void* pvGroupContext, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE DestroyGroup(DPNID idGroup, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE AddPlayerToGroup(DPNID idGroup, DPNID idClient, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE RemovePlayerFromGroup(DPNID idGroup, DPNID idClient, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetGroupInfo(DPNID dpnid, void* pdpnGroupInfo, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetGroupInfo(DPNID dpnid, void* pdpnGroupInfo, DWORD* pdwSize, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE EnumPlayersAndGroups(DPNID* prgdpnid, DWORD* pcdpnid, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE EnumGroupMembers(DPNID dpnid, DPNID* prgdpnid, DWORD* pcdpnid, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetPeerInfo(const DPN_PLAYER_INFO* pdpnPlayerInfo, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetPeerInfo(DPNID dpnid, DPN_PLAYER_INFO* pdpnPlayerInfo, DWORD* pdwSize, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetPeerAddress(DPNID dpnid, IDirectPlay8Address** pAddress, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetLocalHostAddresses(IDirectPlay8Address** prgpAddress, DWORD* pcAddress, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE Close(DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE EnumHosts(DPN_APPLICATION_DESC* pApplicationDesc, IDirectPlay8Address* pAddrHost, IDirectPlay8Address* pDeviceInfo, void* pUserEnumData, DWORD dwUserEnumDataSize, DWORD dwEnumCount, DWORD dwRetryInterval, DWORD dwTimeOut, void* pvUserContext, DPNHANDLE* pAsyncHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE DestroyPeer(DPNID dpnidClient, const void* pvDestroyData, DWORD dwDestroyDataSize, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE ReturnBuffer(DPNHANDLE hBufferHandle, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetPlayerContext(DPNID dpnid, PVOID* ppvPlayerContext, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetGroupContext(DPNID dpnid, PVOID* ppvGroupContext, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetCaps(void* pdpCaps, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetCaps(const void* pdpCaps, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE SetSPCaps(const GUID* pguidSP, const DPN_SP_CAPS* pdpspCaps, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetSPCaps(const GUID* pguidSP, DPN_SP_CAPS* pdpspCaps, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE GetConnectionInfo(DPNID dpnid, void* pdpConnectionInfo, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE RegisterLobby(void* dpnHandle, void* pIDP8LobbiedApplication, DWORD dwFlags) = 0;
		virtual HRESULT STDMETHODCALLTYPE TerminateSession(void* pvTerminateData, DWORD dwTerminateDataSize, DWORD dwFlags) = 0;
	};
}
