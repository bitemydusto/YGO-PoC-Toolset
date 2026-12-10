#include <Windows.h>
#include "Loader/ModLoader.h"
#ifndef NDEBUG
    #define DEBUG_ONLY(code) code
#else
    #define DEBUG_ONLY(code)
#endif


#pragma comment(linker, "/export:acmFormatSuggest=C:\\Windows\\System32\\msacm32.acmFormatSuggest")
#pragma comment(linker, "/export:acmStreamClose=C:\\Windows\\System32\\msacm32.acmStreamClose")
#pragma comment(linker, "/export:acmStreamConvert=C:\\Windows\\System32\\msacm32.acmStreamConvert")
#pragma comment(linker, "/export:acmStreamOpen=C:\\Windows\\System32\\msacm32.acmStreamOpen")
#pragma comment(linker, "/export:acmStreamPrepareHeader=C:\\Windows\\System32\\msacm32.acmStreamPrepareHeader")
#pragma comment(linker, "/export:acmStreamSize=C:\\Windows\\System32\\msacm32.acmStreamSize")
#pragma comment(linker, "/export:acmStreamUnprepareHeader=C:\\Windows\\System32\\msacm32.acmStreamUnprepareHeader")

DWORD WINAPI LoaderThread(LPVOID lpParam)
{
    DEBUG_ONLY(MessageBoxA(NULL, "PoCModLoader: Debug build loaded", "PoCModLoader", MB_OK | MB_ICONINFORMATION);)

    ModLoader::Initialize();

    return S_OK;
}
BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hinst);
        CreateThread(0, 0, &LoaderThread, 0, 0, NULL);
    }

    return TRUE;
}
