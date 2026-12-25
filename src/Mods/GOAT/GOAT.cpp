#include "GOAT.h"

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
	Install_Breaker();
	Install_Tsukuyomi();
    Install_Chaos();
    Install_XYZ();
    Install_Metamorphosis();
    Install_LavaGolem();
    Install_Mirage();
    Install_Tribe();
    Install_Reasoning();
    Install_MonsterGate();
    Install_SakuretsuArmor();
    Install_DarkPaladin();
	Install_AirknightParshath();
	Install_MindCrush();
    Install_BookOfMoon();
	Install_DDWarriorLady();
    Install_ReturnFTDD();
    Install_DimensionFusion();
	Install_SpiritReaper();
	Install_Manju();
    Install_TrapDustshoot();
    Install_GravekeeperSpy();
    Install_AsuraPriest();
    Install_ExiledForce();
    Install_AbyssSoldier();
    Install_DDCapsule();
    Install_RaigekiBreak();
	Install_Yata();
}
