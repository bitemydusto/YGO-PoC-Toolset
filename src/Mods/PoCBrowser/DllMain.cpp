#include <Windows.h>

// YGO.h exports YGO_SdkVersion, which the mod loader checks before loading the mod
#include "YGO.h"

#include "BanLists.h"
#include "BrowserWindow.h"
#include "Config.h"
#include "Hooks.h"
#include "Lobby.h"
#include "Session.h"
#include "Util.h"

DWORD WINAPI MainThread(LPVOID)
{
	Browser::LoadConfig();
	// Before the lobby connects: the selected list is part of the fingerprint
	Browser::BanLists::Load();
	Browser::Session::Start();
	Browser::Lobby::Start();
	if (Browser::GetConfig().showWindow) Browser::Window::Start();
	return 0;
}

BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(hinst);
		// Right away: the game creates its DirectPlay objects only when the network menu opens,
		// but the import has to be replaced before that
		Browser::Hooks::Install();
		CreateThread(0, 0, &MainThread, 0, 0, NULL);
	}

	return TRUE;
}
