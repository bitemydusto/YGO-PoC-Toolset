#include "Render.h"
#include "../../../Engine/Functions/EffectInfo.h"
#include "../../../Engine/Structures/Duel.h"
#include <fstream>
#include <string>
#include <vector>

namespace Runtime::Patch::Render
{
	namespace
	{
		struct CustomCounter
		{
			uint8_t spriteIndex;
			uint8_t count;
		};

		void __fastcall DrawSpellCounter(int actor, int renderer, int spriteIndex, int count, int slot)
		{
			if (!actor) return;

			uint16_t loc = *(uint16_t*)(actor + 0x24);
			uint8_t  side = loc & 1;
			uint8_t  place = ((loc & 0x3E) >> 1) + ((loc >> 6) & 0xFF);

			if (place > 10) return;

			// Reading the duel data uses the absolute side: only the screen is mirrored, not the data
			uint8_t* zone = (uint8_t*)(0x00A55D64 + side * 0xd44 + 0x10 + place * 0x90);
			uint16_t intId = *(uint16_t*)(zone) & 0xfff;
			uint16_t status = *(uint8_t*)(zone + 0x6);

			if (intId == 0 || (status & 2) == 0) return;

			uint8_t n = count;

			if (n < 1) return;

			int* atlas = *(int**)0x005F2FD8;
			if (!atlas) return;

			// Which way the zone faces on *this* screen: the local player's zones are at the bottom.
			// Single player: the local player is side 1. Online: it can be either side.
			int local = *(uint8_t*)0x00A54E5C & 1;
			int screenSide = side ^ local;      // 0 = bottom (own field), 1 = top (opponent's field)
			int dir = 2 * screenSide - 1;       // -1 for the own field, +1 for the opponent's

			int x = *(int*)(actor + 0x30) - 15 * dir;
			int y = *(int*)(actor + 0x34) + 65 * dir;

			constexpr int COLS = 3;       // counters per row
			constexpr int STEP_X = 24;    // distance between icons, tune in game
			constexpr int STEP_Y = 18;    // distance between rows

			x += (slot % COLS) * STEP_X * dir;
			y += (slot / COLS) * STEP_Y * dir;

			y -= dir * ((*(int*)0x005F3008) / 2 - 5);

			int id = spriteIndex;

			int* getter = (int*)atlas[0x14];
			auto select = *(void(__thiscall**)(int*, int*))(*getter);
			select(getter, &id);

			auto bind = *(void(__thiscall**)(int*, int, int))(*atlas + 8);
			bind(atlas, id, -1);

			int* flags = (int*)atlas[0x0A];
			if (flags) flags[id] = 0;

			int table = atlas[0x18];
			int spriteObj = table ? *(int*)(table + id * 8 + 4) : 0;
			if (!spriteObj) return;

			if (renderer) {
				int* rv = *(int**)renderer;
				auto blit = *(void(__thiscall**)(int, int, int, int, int, int))(rv + 0x50 / 4);
				blit(renderer, spriteObj, x, y, 0, 0x100);
			}

			if (actor == 0 || renderer == 0) return;

			if (n == 0) return;

			int fontBox = actor + 0xAC;

			int* fontAtlas = *(int**)0x005F33EC;
			auto pickStyle = (uint32_t(__thiscall*)(int*, int))0x0040EB30;
			*(uint32_t*)(fontBox + 4) = pickStyle(fontAtlas, 8);
			*(int*)(fontBox + 8) = 10;

			auto drawNum = (int(__thiscall*)(
				int /*this = fontBox*/,
				int /*renderer*/,
				int /*x, digits grow left*/,
				int /*y*/,
				uint32_t /*value*/,
				int /*color*/,
				int /*flag*/,
				int /*digitW, 0 = auto*/))0x00480470;

			drawNum(fontBox, renderer, x + 16, y - 5, n, 0xA0, 0, 0);
		}
		void AddCustomCounter(std::vector<CustomCounter>& list, CustomCounter counter)
		{
			for (auto& c : list)
			{
				if (c.spriteIndex == counter.spriteIndex)
				{
					c.count += counter.count;
					return;
				}
			}
			list.push_back(counter);
		}
		void __stdcall Dispatch_ZoneOverlay(int actor, int renderer)
		{
			if (!actor) return;
			uint16_t loc = *(uint16_t*)(actor + 0x24);
			if ((loc & 0x8000) == 0 || (loc & 0x3E) > 0x14) return;

			uint8_t  side = loc & 1;
			uint8_t  place = ((loc & 0x3E) >> 1) + ((loc >> 6) & 0xFF);
			if (place > 10) return;

			std::vector<CustomCounter> customCounters;

			auto duel = Engine::Structures::Duel::getDuel();
			for (size_t i = 0; i < duel->players[side].cardZones[place].effectCount; i++)
			{
				auto zoneEffect = duel->players[side].cardZones[place].zoneEffects[i];
				if ((zoneEffect.type & 0xf) == 0xe)
				{
					uint8_t spriteIndex = zoneEffect.value;
					AddCustomCounter(customCounters, { spriteIndex, 1 });
				}
			}
			for (size_t i = 0; i < customCounters.size(); i++)
			{
				DrawSpellCounter(actor, renderer, customCounters[i].spriteIndex, customCounters[i].count, i);
			}
		}
	}
	__declspec(naked) void ZoneOverlay()
	{
		__asm
		{
		hook:
			PUSHAD
			PUSH DWORD PTR[ESP + 0x54]   // renderer: 0x34 + 0x20 (PUSHAD)
			PUSH EDI                      // actor
			CALL Dispatch_ZoneOverlay
			POPAD
		hook_end :
			JMP[gZoneOverlayTrampoline]
		}
	}
}
