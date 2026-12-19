#pragma once

#include "DPlay8.h"

#include <atomic>
#include <map>
#include <string>
#include <vector>

namespace Browser::DPlay
{
	// Stand-in for DirectPlay8Address. It only stores what the game puts into it (service provider, hostname, port...),
	// the lobby decides where a connection really goes.
	class FakeAddress final : public IDirectPlay8Address
	{
	public:
		FakeAddress() = default;

		// IUnknown
		HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override;
		ULONG STDMETHODCALLTYPE AddRef() override;
		ULONG STDMETHODCALLTYPE Release() override;

		// IDirectPlay8Address
		HRESULT STDMETHODCALLTYPE BuildFromURLW(WCHAR* pwszSourceURL) override;
		HRESULT STDMETHODCALLTYPE BuildFromURLA(CHAR* pszSourceURL) override;
		HRESULT STDMETHODCALLTYPE Duplicate(IDirectPlay8Address** ppdpaNewAddress) override;
		HRESULT STDMETHODCALLTYPE SetEqual(IDirectPlay8Address* pdpaAddress) override;
		HRESULT STDMETHODCALLTYPE IsEqual(IDirectPlay8Address* pdpaAddress) override;
		HRESULT STDMETHODCALLTYPE Clear() override;
		HRESULT STDMETHODCALLTYPE GetURLW(WCHAR* pwszURL, DWORD* pdwNumChars) override;
		HRESULT STDMETHODCALLTYPE GetURLA(CHAR* pszURL, DWORD* pdwNumChars) override;
		HRESULT STDMETHODCALLTYPE GetSP(GUID* pguidSP) override;
		HRESULT STDMETHODCALLTYPE GetUserData(void* pvUserData, DWORD* pdwBufferSize) override;
		HRESULT STDMETHODCALLTYPE SetSP(const GUID* pguidSP) override;
		HRESULT STDMETHODCALLTYPE SetUserData(const void* pvUserData, DWORD dwDataSize) override;
		HRESULT STDMETHODCALLTYPE GetNumComponents(DWORD* pdwNumComponents) override;
		HRESULT STDMETHODCALLTYPE GetComponentByName(const WCHAR* pwszName, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType) override;
		HRESULT STDMETHODCALLTYPE GetComponentByIndex(DWORD dwComponentID, WCHAR* pwszName, DWORD* pdwNameLen, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType) override;
		HRESULT STDMETHODCALLTYPE AddComponent(const WCHAR* pwszName, const void* lpvData, DWORD dwDataSize, DWORD dwDataType) override;
		HRESULT STDMETHODCALLTYPE GetDevice(GUID* pDevGuid) override;
		HRESULT STDMETHODCALLTYPE SetDevice(const GUID* devGuid) override;
		HRESULT STDMETHODCALLTYPE BuildFromDirectPlay4Address(void* pvAddress, DWORD dwDataSize) override;

	private:
		struct Component
		{
			DWORD type = 0;
			std::vector<BYTE> data;
		};
		std::wstring BuildUrl() const;

		std::atomic<ULONG> refCount = 1;
		GUID sp = {};
		GUID device = {};
		bool hasSP = false;
		bool hasDevice = false;
		std::vector<BYTE> userData;
		// Insertion order is kept for GetComponentByIndex
		std::vector<std::pair<std::wstring, Component>> components;
	};
}
