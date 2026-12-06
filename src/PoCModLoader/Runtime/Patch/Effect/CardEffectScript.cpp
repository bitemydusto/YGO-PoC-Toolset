#include "Effect.h"
#include "../../Registry/EffectScripts.h"

namespace Runtime::Patch::Effect
{
	// Returns the index of the card's effect script, -1 if the card doesn't have one
	int __cdecl GetEffectScriptIndex(uint32_t cardIntID)
	{
		uint16_t index = cardIntID & 0xFFF;
		if (Runtime::Registry::GetEffectScripts()[index].cardID == 0)
		{
			return -1;
		}

		return index;
	}
	__declspec(naked) void CardEffectScript1()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [ECX * 0x8 + EDX + 0x8]
			POP EDX
			PUSH 0x0059dc1a
			RET
		}
	}
	__declspec(naked) void CardEffectScript2()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EDI, DWORD PTR DS : [ECX * 0x8 + EDX + 0x8]
			POP EDX
			PUSH 0x0059dc69
			RET
		}
	}
	__declspec(naked) void CardEffectScript3()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV ESI, DWORD PTR DS : [ECX * 0x8 + EDX + 0x8]
			POP EDX
			PUSH 0x0059dce9
			RET
		}
	}
	__declspec(naked) void CardEffectScript4()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV ECX, DWORD PTR DS : [EAX + EDX + 0xC]
			MOV EDI, DWORD PTR DS : [EAX + EDX + 0x8]
			POP EDX
			PUSH 0x0059dd5b
			RET
		}
	}
	__declspec(naked) void CardEffectScript5()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [ECX * 0x8 + EDX + 0x10]
			POP EDX
			PUSH 0x0059ddf6
			RET
		}
	}
	__declspec(naked) void CardEffectScript6()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [ECX * 0x8 + EDX + 0x14]
			POP EDX
			PUSH 0x0059de36
			RET
		}
	}
	__declspec(naked) void CardEffectScript7()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [ECX * 0x8 + EDX + 0x4]
			POP EDX
			PUSH 0x0059de73
			RET
		}
	}
	__declspec(naked) void CardEffectScript8()
	{
		__asm
		{
		hook:
			PUSH EDX
			MOV EDX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [EAX * 0x8 + EDX + 0x8]
			POP EDX
			PUSH 0x005b3e53
			RET
		}
	}
	__declspec(naked) void CardEffectScript9()
	{
		__asm
		{
		hook:
			PUSH ECX
			MOV ECX, DWORD PTR DS : [0x5ed0a8]
			MOV EDX, DWORD PTR DS : [EAX * 0x8 + ECX + 0x10]
			POP ECX
			PUSH 0x005bb1f8
			RET
		}
	}
	__declspec(naked) void CardEffectScript10()
	{
		__asm
		{
		hook:
			PUSH ECX
			MOV ECX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [EDX * 0x8 + ECX + 0x14]
			POP ECX
			PUSH 0x005bb31d
			RET
		}
	}
	__declspec(naked) void CardEffectScript11()
	{
		__asm
		{
		hook:
			PUSH ECX
			MOV ECX, DWORD PTR DS : [0x5ed0a8]
			MOV EAX, DWORD PTR DS : [EDX * 0x8 + ECX + 0x4]
			POP ECX
			PUSH 0x005bba28
			RET
		}
	}
}
