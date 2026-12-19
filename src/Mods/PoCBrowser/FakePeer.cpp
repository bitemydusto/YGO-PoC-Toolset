#include "FakePeer.h"
#include "Session.h"
#include "Util.h"

#include <cstring>

namespace Browser::DPlay
{
	namespace
	{
		HRESULT NotUsed(const char* method)
		{
			Logf("DirectPlay8Peer::{} called but not implemented", method);
			return E_NOTIMPL;
		}
	}

	FakePeer::FakePeer()
	{
		Log("DirectPlay8Peer created");
	}
	FakePeer::~FakePeer()
	{
		Session::Detach(this);
		Log("DirectPlay8Peer destroyed");
	}

	HRESULT STDMETHODCALLTYPE FakePeer::QueryInterface(REFIID riid, void** ppv)
	{
		if (!ppv) return E_POINTER;
		if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectPlay8Peer))
		{
			*ppv = static_cast<IDirectPlay8Peer*>(this);
			AddRef();
			return S_OK;
		}
		*ppv = nullptr;
		return E_NOINTERFACE;
	}
	ULONG STDMETHODCALLTYPE FakePeer::AddRef()
	{
		return ++refCount;
	}
	ULONG STDMETHODCALLTYPE FakePeer::Release()
	{
		ULONG count = --refCount;
		if (count == 0) delete this;
		return count;
	}

	HRESULT STDMETHODCALLTYPE FakePeer::Initialize(PVOID pvUserContext, PFNDPNMESSAGEHANDLER pfn, DWORD)
	{
		if (!pfn) return DPNERR_INVALIDPARAM;
		initialized = true;
		return Session::Initialize(this, pvUserContext, pfn);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::EnumServiceProviders(const GUID* pguidServiceProvider, const GUID*, DPN_SERVICE_PROVIDER_INFO* pSPInfoBuffer, DWORD* pcbEnumData, DWORD* pcReturned, DWORD)
	{
		// Only TCP/IP exists
		if (!pcbEnumData || !pcReturned) return DPNERR_INVALIDPARAM;
		if (pguidServiceProvider && !IsEqualGUID(*pguidServiceProvider, CLSID_DP8SP_TCPIP))
		{
			*pcReturned = 0;
			return DPNERR_DOESNOTEXIST;
		}
		static const wchar_t name[] = L"DirectPlay8 TCP/IP Service Provider";
		DWORD needed = (DWORD)(sizeof(DPN_SERVICE_PROVIDER_INFO) + sizeof(name));
		if (!pSPInfoBuffer || *pcbEnumData < needed)
		{
			*pcbEnumData = needed;
			*pcReturned = 1;
			return DPNERR_BUFFERTOOSMALL;
		}
		WCHAR* nameCopy = (WCHAR*)(pSPInfoBuffer + 1);
		memcpy(nameCopy, name, sizeof(name));
		*pSPInfoBuffer = {};
		pSPInfoBuffer->guid = CLSID_DP8SP_TCPIP;
		pSPInfoBuffer->pwszName = nameCopy;
		*pcbEnumData = needed;
		*pcReturned = 1;
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakePeer::CancelAsyncOperation(DPNHANDLE hAsyncHandle, DWORD)
	{
		return Session::Cancel(hAsyncHandle);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::Connect(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address*, IDirectPlay8Address*, const void*, const void*, const void*, DWORD, void*, void*, DPNHANDLE* phAsyncHandle, DWORD)
	{
		if (!initialized) return DPNERR_GENERIC;
		return Session::Connect(pdnAppDesc, phAsyncHandle);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::SendTo(DPNID dpnid, const DPN_BUFFER_DESC* prgBufferDesc, DWORD cBufferDesc, DWORD, void*, DPNHANDLE* phAsyncHandle, DWORD dwFlags)
	{
		if (!initialized) return DPNERR_GENERIC;
		return Session::SendTo(dpnid, prgBufferDesc, cBufferDesc, phAsyncHandle, dwFlags);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::GetSendQueueInfo(DPNID, DWORD* pdwNumMsgs, DWORD* pdwNumBytes, DWORD)
	{
		// Messages go out immediately
		if (pdwNumMsgs) *pdwNumMsgs = 0;
		if (pdwNumBytes) *pdwNumBytes = 0;
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakePeer::Host(const DPN_APPLICATION_DESC* pdnAppDesc, IDirectPlay8Address**, DWORD, const void*, const void*, void*, DWORD)
	{
		if (!initialized) return DPNERR_GENERIC;
		if (!pdnAppDesc) return DPNERR_INVALIDPARAM;
		return Session::Host(pdnAppDesc);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::GetApplicationDesc(DPN_APPLICATION_DESC* pAppDescBuffer, DWORD* pcbDataSize, DWORD)
	{
		return Session::GetApplicationDesc(pAppDescBuffer, pcbDataSize);
	}
	HRESULT STDMETHODCALLTYPE FakePeer::SetApplicationDesc(const DPN_APPLICATION_DESC*, DWORD) { return NotUsed("SetApplicationDesc"); }
	HRESULT STDMETHODCALLTYPE FakePeer::CreateGroup(const void*, void*, void*, DPNHANDLE*, DWORD) { return NotUsed("CreateGroup"); }
	HRESULT STDMETHODCALLTYPE FakePeer::DestroyGroup(DPNID, void*, DPNHANDLE*, DWORD) { return NotUsed("DestroyGroup"); }
	HRESULT STDMETHODCALLTYPE FakePeer::AddPlayerToGroup(DPNID, DPNID, void*, DPNHANDLE*, DWORD) { return NotUsed("AddPlayerToGroup"); }
	HRESULT STDMETHODCALLTYPE FakePeer::RemovePlayerFromGroup(DPNID, DPNID, void*, DPNHANDLE*, DWORD) { return NotUsed("RemovePlayerFromGroup"); }
	HRESULT STDMETHODCALLTYPE FakePeer::SetGroupInfo(DPNID, void*, void*, DPNHANDLE*, DWORD) { return NotUsed("SetGroupInfo"); }
	HRESULT STDMETHODCALLTYPE FakePeer::GetGroupInfo(DPNID, void*, DWORD*, DWORD) { return NotUsed("GetGroupInfo"); }

	HRESULT STDMETHODCALLTYPE FakePeer::EnumPlayersAndGroups(DPNID* prgdpnid, DWORD* pcdpnid, DWORD)
	{
		return Session::EnumPlayers(prgdpnid, pcdpnid);
	}
	HRESULT STDMETHODCALLTYPE FakePeer::EnumGroupMembers(DPNID, DPNID*, DWORD*, DWORD) { return NotUsed("EnumGroupMembers"); }

	HRESULT STDMETHODCALLTYPE FakePeer::SetPeerInfo(const DPN_PLAYER_INFO* pdpnPlayerInfo, void*, DPNHANDLE* phAsyncHandle, DWORD)
	{
		if (!pdpnPlayerInfo) return DPNERR_INVALIDPARAM;
		// Always completes synchronously
		if (phAsyncHandle) *phAsyncHandle = 0;
		return Session::SetLocalInfo(pdpnPlayerInfo);
	}
	HRESULT STDMETHODCALLTYPE FakePeer::GetPeerInfo(DPNID dpnid, DPN_PLAYER_INFO* pdpnPlayerInfo, DWORD* pdwSize, DWORD)
	{
		return Session::GetPlayerInfo(dpnid, pdpnPlayerInfo, pdwSize);
	}
	HRESULT STDMETHODCALLTYPE FakePeer::GetPeerAddress(DPNID, IDirectPlay8Address**, DWORD) { return NotUsed("GetPeerAddress"); }
	HRESULT STDMETHODCALLTYPE FakePeer::GetLocalHostAddresses(IDirectPlay8Address**, DWORD*, DWORD) { return NotUsed("GetLocalHostAddresses"); }

	HRESULT STDMETHODCALLTYPE FakePeer::Close(DWORD)
	{
		HRESULT result = Session::Close(this);
		initialized = false;
		return result;
	}

	HRESULT STDMETHODCALLTYPE FakePeer::EnumHosts(DPN_APPLICATION_DESC* pApplicationDesc, IDirectPlay8Address*, IDirectPlay8Address*, void*, DWORD, DWORD, DWORD, DWORD, void*, DPNHANDLE* pAsyncHandle, DWORD)
	{
		if (!initialized) return DPNERR_GENERIC;
		return Session::EnumHosts(pApplicationDesc, pAsyncHandle);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::DestroyPeer(DPNID, const void*, DWORD, DWORD) { return NotUsed("DestroyPeer"); }

	HRESULT STDMETHODCALLTYPE FakePeer::ReturnBuffer(DPNHANDLE hBufferHandle, DWORD)
	{
		return Session::ReturnBuffer(hBufferHandle);
	}

	HRESULT STDMETHODCALLTYPE FakePeer::GetPlayerContext(DPNID, PVOID* ppvPlayerContext, DWORD)
	{
		// The game never sets player contexts
		if (!ppvPlayerContext) return DPNERR_INVALIDPARAM;
		*ppvPlayerContext = nullptr;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakePeer::GetGroupContext(DPNID, PVOID*, DWORD) { return NotUsed("GetGroupContext"); }
	HRESULT STDMETHODCALLTYPE FakePeer::GetCaps(void*, DWORD) { return NotUsed("GetCaps"); }
	HRESULT STDMETHODCALLTYPE FakePeer::SetCaps(const void*, DWORD) { return S_OK; }
	HRESULT STDMETHODCALLTYPE FakePeer::SetSPCaps(const GUID*, const DPN_SP_CAPS*, DWORD) { return S_OK; }

	HRESULT STDMETHODCALLTYPE FakePeer::GetSPCaps(const GUID*, DPN_SP_CAPS* pdpspCaps, DWORD)
	{
		if (!pdpspCaps || pdpspCaps->dwSize < sizeof(DPN_SP_CAPS)) return DPNERR_INVALIDPARAM;
		// The game keeps enumerated hosts for 3 x dwDefaultEnumRetryInterval ms without a new response
		pdpspCaps->dwFlags = 0;
		pdpspCaps->dwNumThreads = 3;
		pdpspCaps->dwDefaultEnumCount = 5;
		pdpspCaps->dwDefaultEnumRetryInterval = 1500;
		pdpspCaps->dwDefaultEnumTimeout = 1500;
		pdpspCaps->dwMaxEnumPayloadSize = 983;
		pdpspCaps->dwBuffersPerThread = 32;
		pdpspCaps->dwSystemBufferSize = 8192;
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakePeer::GetConnectionInfo(DPNID, void*, DWORD) { return NotUsed("GetConnectionInfo"); }
	HRESULT STDMETHODCALLTYPE FakePeer::RegisterLobby(void*, void*, DWORD) { return NotUsed("RegisterLobby"); }
	HRESULT STDMETHODCALLTYPE FakePeer::TerminateSession(void*, DWORD, DWORD) { return NotUsed("TerminateSession"); }
}
