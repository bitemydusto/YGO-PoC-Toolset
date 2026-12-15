#include "RandomCards.h"

DWORD WINAPI MainThread(LPVOID lpParam)
{
    Sleep(500);
    Start();

    return 0;
}
BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        DisableThreadLibraryCalls(hinst);
        CreateThread(0, 0, &MainThread, 0, 0, NULL);
    }

    return TRUE;
}
void Start()
{
    Install_PlagueSpreaderZombie();
    Install_LADD();
    Install_JunkSynchron();
    Install_StardustDragon();
    Install_DDCrow();
    Install_Ash();
    Install_Trishula();
    Install_EffectVeiler();
}
