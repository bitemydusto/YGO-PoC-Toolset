#include "FakeAddress.h"
#include "Util.h"

#include <cstring>

namespace Browser::DPlay
{
	HRESULT STDMETHODCALLTYPE FakeAddress::QueryInterface(REFIID riid, void** ppv)
	{
		if (!ppv) return E_POINTER;
		if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDirectPlay8Address))
		{
			*ppv = static_cast<IDirectPlay8Address*>(this);
			AddRef();
			return S_OK;
		}
		*ppv = nullptr;
		return E_NOINTERFACE;
	}
	ULONG STDMETHODCALLTYPE FakeAddress::AddRef()
	{
		return ++refCount;
	}
	ULONG STDMETHODCALLTYPE FakeAddress::Release()
	{
		ULONG count = --refCount;
		if (count == 0) delete this;
		return count;
	}

	HRESULT STDMETHODCALLTYPE FakeAddress::BuildFromURLW(WCHAR* pwszSourceURL)
	{
		// Not used by the game; the URL is only kept as a component so GetURL gives it back
		if (!pwszSourceURL) return DPNERR_INVALIDPARAM;
		Clear();
		return AddComponent(L"url", pwszSourceURL, (DWORD)((wcslen(pwszSourceURL) + 1) * sizeof(WCHAR)), DPNA_DATATYPE_STRING);
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::BuildFromURLA(CHAR* pszSourceURL)
	{
		if (!pszSourceURL) return DPNERR_INVALIDPARAM;
		std::wstring wide = Widen(pszSourceURL);
		return BuildFromURLW(wide.data());
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::Duplicate(IDirectPlay8Address** ppdpaNewAddress)
	{
		if (!ppdpaNewAddress) return DPNERR_INVALIDPARAM;
		FakeAddress* copy = new FakeAddress();
		copy->sp = sp;
		copy->device = device;
		copy->hasSP = hasSP;
		copy->hasDevice = hasDevice;
		copy->userData = userData;
		copy->components = components;
		*ppdpaNewAddress = copy;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::SetEqual(IDirectPlay8Address* pdpaAddress)
	{
		FakeAddress* other = dynamic_cast<FakeAddress*>(pdpaAddress);
		if (!other) return DPNERR_INVALIDPARAM;
		sp = other->sp;
		device = other->device;
		hasSP = other->hasSP;
		hasDevice = other->hasDevice;
		userData = other->userData;
		components = other->components;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::IsEqual(IDirectPlay8Address* pdpaAddress)
	{
		FakeAddress* other = dynamic_cast<FakeAddress*>(pdpaAddress);
		if (!other) return S_FALSE;
		return BuildUrl() == other->BuildUrl() ? S_OK : S_FALSE;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::Clear()
	{
		sp = {};
		device = {};
		hasSP = false;
		hasDevice = false;
		userData.clear();
		components.clear();
		return S_OK;
	}

	std::wstring FakeAddress::BuildUrl() const
	{
		std::wstring url = L"x-directplay:/";
		bool first = true;
		auto add = [&](const std::wstring& key, const std::wstring& value)
			{
				if (!first) url += L";";
				first = false;
				url += key + L"=" + value;
			};
		if (hasSP) add(L"provider", Widen(GuidToString(sp)));
		if (hasDevice) add(L"device", Widen(GuidToString(device)));
		for (const auto& [name, component] : components)
		{
			switch (component.type)
			{
			case DPNA_DATATYPE_STRING:
				add(name, std::wstring((const WCHAR*)component.data.data(), wcsnlen((const WCHAR*)component.data.data(), component.data.size() / sizeof(WCHAR))));
				break;
			case DPNA_DATATYPE_STRING_ANSI:
				add(name, Widen(std::string((const char*)component.data.data(), strnlen((const char*)component.data.data(), component.data.size()))));
				break;
			case DPNA_DATATYPE_DWORD:
				if (component.data.size() >= 4) add(name, std::to_wstring(*(const DWORD*)component.data.data()));
				break;
			case DPNA_DATATYPE_GUID:
				if (component.data.size() >= sizeof(GUID)) add(name, Widen(GuidToString(*(const GUID*)component.data.data())));
				break;
			default:
				break;
			}
		}
		return url;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::GetURLW(WCHAR* pwszURL, DWORD* pdwNumChars)
	{
		if (!pdwNumChars) return DPNERR_INVALIDPARAM;
		std::wstring url = BuildUrl();
		DWORD needed = (DWORD)url.size() + 1;
		if (!pwszURL || *pdwNumChars < needed)
		{
			*pdwNumChars = needed;
			return DPNERR_BUFFERTOOSMALL;
		}
		memcpy(pwszURL, url.c_str(), needed * sizeof(WCHAR));
		*pdwNumChars = needed;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::GetURLA(CHAR* pszURL, DWORD* pdwNumChars)
	{
		if (!pdwNumChars) return DPNERR_INVALIDPARAM;
		std::string url = Narrow(BuildUrl());
		DWORD needed = (DWORD)url.size() + 1;
		if (!pszURL || *pdwNumChars < needed)
		{
			*pdwNumChars = needed;
			return DPNERR_BUFFERTOOSMALL;
		}
		memcpy(pszURL, url.c_str(), needed);
		*pdwNumChars = needed;
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakeAddress::GetSP(GUID* pguidSP)
	{
		if (!pguidSP) return DPNERR_INVALIDPARAM;
		if (!hasSP) return DPNERR_DOESNOTEXIST;
		*pguidSP = sp;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::SetSP(const GUID* pguidSP)
	{
		if (!pguidSP) return DPNERR_INVALIDPARAM;
		sp = *pguidSP;
		hasSP = true;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::GetUserData(void* pvUserData, DWORD* pdwBufferSize)
	{
		if (!pdwBufferSize) return DPNERR_INVALIDPARAM;
		if (userData.empty()) return DPNERR_DOESNOTEXIST;
		if (!pvUserData || *pdwBufferSize < userData.size())
		{
			*pdwBufferSize = (DWORD)userData.size();
			return DPNERR_BUFFERTOOSMALL;
		}
		memcpy(pvUserData, userData.data(), userData.size());
		*pdwBufferSize = (DWORD)userData.size();
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::SetUserData(const void* pvUserData, DWORD dwDataSize)
	{
		if (!pvUserData && dwDataSize) return DPNERR_INVALIDPARAM;
		userData.assign((const BYTE*)pvUserData, (const BYTE*)pvUserData + dwDataSize);
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakeAddress::GetNumComponents(DWORD* pdwNumComponents)
	{
		if (!pdwNumComponents) return DPNERR_INVALIDPARAM;
		*pdwNumComponents = (DWORD)components.size();
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::GetComponentByName(const WCHAR* pwszName, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType)
	{
		if (!pwszName || !pdwBufferSize || !pdwDataType) return DPNERR_INVALIDPARAM;
		for (const auto& [name, component] : components)
		{
			if (_wcsicmp(name.c_str(), pwszName) != 0) continue;
			*pdwDataType = component.type;
			if (!pvBuffer || *pdwBufferSize < component.data.size())
			{
				*pdwBufferSize = (DWORD)component.data.size();
				return DPNERR_BUFFERTOOSMALL;
			}
			memcpy(pvBuffer, component.data.data(), component.data.size());
			*pdwBufferSize = (DWORD)component.data.size();
			return S_OK;
		}
		return DPNERR_DOESNOTEXIST;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::GetComponentByIndex(DWORD dwComponentID, WCHAR* pwszName, DWORD* pdwNameLen, void* pvBuffer, DWORD* pdwBufferSize, DWORD* pdwDataType)
	{
		if (!pdwNameLen || !pdwBufferSize || !pdwDataType) return DPNERR_INVALIDPARAM;
		if (dwComponentID >= components.size()) return DPNERR_DOESNOTEXIST;
		const auto& [name, component] = components[dwComponentID];
		*pdwDataType = component.type;
		DWORD nameLen = (DWORD)name.size() + 1;
		if (!pwszName || !pvBuffer || *pdwNameLen < nameLen || *pdwBufferSize < component.data.size())
		{
			*pdwNameLen = nameLen;
			*pdwBufferSize = (DWORD)component.data.size();
			return DPNERR_BUFFERTOOSMALL;
		}
		memcpy(pwszName, name.c_str(), nameLen * sizeof(WCHAR));
		memcpy(pvBuffer, component.data.data(), component.data.size());
		*pdwNameLen = nameLen;
		*pdwBufferSize = (DWORD)component.data.size();
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::AddComponent(const WCHAR* pwszName, const void* lpvData, DWORD dwDataSize, DWORD dwDataType)
	{
		if (!pwszName || (!lpvData && dwDataSize)) return DPNERR_INVALIDPARAM;
		Component component;
		component.type = dwDataType;
		component.data.assign((const BYTE*)lpvData, (const BYTE*)lpvData + dwDataSize);
		for (auto& [name, existing] : components)
		{
			if (_wcsicmp(name.c_str(), pwszName) == 0)
			{
				existing = std::move(component);
				return S_OK;
			}
		}
		components.emplace_back(pwszName, std::move(component));
		return S_OK;
	}

	HRESULT STDMETHODCALLTYPE FakeAddress::GetDevice(GUID* pDevGuid)
	{
		if (!pDevGuid) return DPNERR_INVALIDPARAM;
		if (!hasDevice) return DPNERR_DOESNOTEXIST;
		*pDevGuid = device;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::SetDevice(const GUID* devGuid)
	{
		if (!devGuid) return DPNERR_INVALIDPARAM;
		device = *devGuid;
		hasDevice = true;
		return S_OK;
	}
	HRESULT STDMETHODCALLTYPE FakeAddress::BuildFromDirectPlay4Address(void*, DWORD)
	{
		return E_NOTIMPL;
	}
}
