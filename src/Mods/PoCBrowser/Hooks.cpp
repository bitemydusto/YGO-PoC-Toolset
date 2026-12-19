#include "Hooks.h"
#include "DPlay8.h"
#include "FakeAddress.h"
#include "FakePeer.h"
#include "Util.h"

#include "Patch.h"

namespace Browser::Hooks
{
	namespace
	{
		// Import address table slot of ole32!CoCreateInstance in Joey_PC.exe. Every call site uses it:
		// CALL [0x5da338] at 0x4439a2 (DirectPlay8Peer), 0x4019a1 (DirectPlay8Address), and MOV EDI,[0x5da338] at 0x4014ee.
		constexpr uintptr_t CO_CREATE_INSTANCE_IAT = 0x005da338;

		using CoCreateInstanceFn = HRESULT(WINAPI*)(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid, LPVOID* ppv);
		CoCreateInstanceFn gOriginal = nullptr;

		template<class T>
		HRESULT CreateObject(REFIID riid, LPVOID* ppv)
		{
			T* object = new T();
			HRESULT result = object->QueryInterface(riid, ppv);
			object->Release(); // QueryInterface holds the reference now
			return result;
		}

		HRESULT WINAPI HookedCoCreateInstance(REFCLSID rclsid, LPUNKNOWN pUnkOuter, DWORD dwClsContext, REFIID riid, LPVOID* ppv)
		{
			if (IsEqualCLSID(rclsid, DPlay::CLSID_DirectPlay8Peer))
			{
				if (!ppv) return E_POINTER;
				if (pUnkOuter) return CLASS_E_NOAGGREGATION;
				return CreateObject<DPlay::FakePeer>(riid, ppv);
			}
			if (IsEqualCLSID(rclsid, DPlay::CLSID_DirectPlay8Address))
			{
				if (!ppv) return E_POINTER;
				if (pUnkOuter) return CLASS_E_NOAGGREGATION;
				return CreateObject<DPlay::FakeAddress>(riid, ppv);
			}
			return gOriginal(rclsid, pUnkOuter, dwClsContext, riid, ppv);
		}
	}

	void Install()
	{
		gOriginal = *reinterpret_cast<CoCreateInstanceFn*>(CO_CREATE_INSTANCE_IAT);
		if (!gOriginal)
		{
			Log("CoCreateInstance import not found, DirectPlay is not replaced");
			return;
		}
		void* hook = reinterpret_cast<void*>(&HookedCoCreateInstance);
		Patch::PatchBytes(CO_CREATE_INSTANCE_IAT, &hook, sizeof(hook));
		Log("DirectPlay replaced");
	}
}
