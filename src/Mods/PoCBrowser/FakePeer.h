#pragma once

#include "DPlay8.h"

#include <atomic>

namespace Browser::DPlay
{
	// Stand-in for DirectPlay8Peer. Every method the game uses is forwarded to Session, which runs the
	// session over the lobby server. Methods the game never calls return E_NOTIMPL and are logged.
	class FakePeer final : public IDirectPlay8Peer
	{
	public:
		FakePeer();
		~FakePeer();

		// IUnknown
		HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override;
		ULONG STDMETHODCALLTYPE AddRef() override;
		ULONG STDMETHODCALLTYPE Release() override;

		// IDirectPlay8Peer
		HRESULT STDMETHODCALLTYPE Initialize(PVOID pvUserContext, PFNDPNMESSAGEHANDLER pfn, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE EnumServiceProviders(const GUID* pguidServiceProvider, const GUID* pguidApplication, DPN_SERVICE_PROVIDER_INFO* pSPInfoBuffer, DWORD* pcbEnumData, DWORD* pcReturned, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE CancelAsyncOperation(DPNHANDLE hAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE Connect(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address* pHostAddr, IDirectPlay8Address* pDeviceInfo, const void* pdnSecurity, const void* pdnCredentials, const void* pvUserConnectData, DWORD dwUserConnectDataSize, void* pvPlayerContext, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SendTo(DPNID dpnid, const DPN_BUFFER_DESC* prgBufferDesc, DWORD cBufferDesc, DWORD dwTimeOut, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetSendQueueInfo(DPNID dpnid, DWORD* pdwNumMsgs, DWORD* pdwNumBytes, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE Host(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address** prgpDeviceInfo, DWORD cDeviceInfo, const void* pdnSecurity, const void* pdnCredentials, void* pvPlayerContext, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetApplicationDesc(DPN_APPLICATION_DESC* pAppDescBuffer, DWORD* pcbDataSize, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SetApplicationDesc(const DPN_APPLICATION_DESC* pad, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE CreateGroup(const void* pdpnGroupInfo, void* pvGroupContext, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE DestroyGroup(DPNID idGroup, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE AddPlayerToGroup(DPNID idGroup, DPNID idClient, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE RemovePlayerFromGroup(DPNID idGroup, DPNID idClient, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SetGroupInfo(DPNID dpnid, void* pdpnGroupInfo, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetGroupInfo(DPNID dpnid, void* pdpnGroupInfo, DWORD* pdwSize, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE EnumPlayersAndGroups(DPNID* prgdpnid, DWORD* pcdpnid, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE EnumGroupMembers(DPNID dpnid, DPNID* prgdpnid, DWORD* pcdpnid, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SetPeerInfo(const DPN_PLAYER_INFO* pdpnPlayerInfo, void* pvAsyncContext, DPNHANDLE* phAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetPeerInfo(DPNID dpnid, DPN_PLAYER_INFO* pdpnPlayerInfo, DWORD* pdwSize, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetPeerAddress(DPNID dpnid, IDirectPlay8Address** pAddress, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetLocalHostAddresses(IDirectPlay8Address** prgpAddress, DWORD* pcAddress, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE Close(DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE EnumHosts(DPN_APPLICATION_DESC* pApplicationDesc, IDirectPlay8Address* pAddrHost, IDirectPlay8Address* pDeviceInfo, void* pUserEnumData, DWORD dwUserEnumDataSize, DWORD dwEnumCount, DWORD dwRetryInterval, DWORD dwTimeOut, void* pvUserContext, DPNHANDLE* pAsyncHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE DestroyPeer(DPNID dpnidClient, const void* pvDestroyData, DWORD dwDestroyDataSize, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE ReturnBuffer(DPNHANDLE hBufferHandle, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetPlayerContext(DPNID dpnid, PVOID* ppvPlayerContext, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetGroupContext(DPNID dpnid, PVOID* ppvGroupContext, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetCaps(void* pdpCaps, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SetCaps(const void* pdpCaps, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE SetSPCaps(const GUID* pguidSP, const DPN_SP_CAPS* pdpspCaps, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetSPCaps(const GUID* pguidSP, DPN_SP_CAPS* pdpspCaps, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE GetConnectionInfo(DPNID dpnid, void* pdpConnectionInfo, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE RegisterLobby(void* dpnHandle, void* pIDP8LobbiedApplication, DWORD dwFlags) override;
		HRESULT STDMETHODCALLTYPE TerminateSession(void* pvTerminateData, DWORD dwTerminateDataSize, DWORD dwFlags) override;

	private:
		std::atomic<ULONG> refCount = 1;
		bool initialized = false;
	};
}
