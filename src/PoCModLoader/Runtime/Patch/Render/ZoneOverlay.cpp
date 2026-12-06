#include "Render.h"
#include "../../../Engine/Functions/EffectInfo.h"
#include <fstream>
#include <string>

namespace Runtime::Patch::Render
{
	namespace
	{
		// Index of the spell counter sprite in the game's card sprite list, -1 if it couldn't be found
		int spellCounterSpriteIndex = -2;

		int FindSpellCounterSpriteIndex()
		{
			std::ifstream file("data/j/duel/card/card.txt");

			std::string line;
			int i = 0;
			while (std::getline(file, line))
			{
				std::size_t pos = line.find(".bmp");

				if (pos != std::string::npos)
				{
					line.erase(pos + 4);
					if (line == "spell_counter.bmp") return i;
					i++;
				}
			}
			return -1;
		}

		void __fastcall DrawSpellCounter(int actor, int renderer, int spriteIndex)
		{
			if (!actor) return;

			uint16_t loc = *(uint16_t*)(actor + 0x24);
			uint8_t  side = loc & 1;
			uint8_t  place = ((loc & 0x3E) >> 1) + ((loc >> 6) & 0xFF);

			if (place > 10) return;

			uint8_t* zone = (uint8_t*)(0x00A55D64 + side * 0xd44 + 0x10 + place * 0x90);
			uint16_t intId = *(uint16_t*)(zone) & 0xfff;
			uint16_t status = *(uint8_t*)(zone + 0x6);

			if (intId == 0 || (status & 2) == 0) return;

			uint8_t n = Engine::Functions::Effect::HasEffectEntry(side, place, 0x96);

			if (n < 1) return;

			int* atlas = *(int**)0x005F2FD8;
			if (!atlas) return;

			int x = *(int*)(actor + 0x30) - 15 * (1 - (2 * side));
			int y = *(int*)(actor + 0x34) + 65 * (1 - (2 * side));
			int local = *(uint8_t*)0x00A54E5C & 1;
			int flip = ((~local & 1) ^ (~side & 1)) * -2 + 1;
			y += flip * ((*(int*)0x005F3008) / 2 - 5);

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

		void __stdcall Dispatch_ZoneOverlay(int actor, int renderer)
		{
			if (spellCounterSpriteIndex == -2) spellCounterSpriteIndex = FindSpellCounterSpriteIndex();
			if (spellCounterSpriteIndex < 0) return;

			DrawSpellCounter(actor, renderer, spellCounterSpriteIndex);
		}
	}
	__declspec(naked) void ZoneOverlay()
	{
		__asm
		{
		hook:
			PUSH ESI
			PUSH EDI
			CALL Dispatch_ZoneOverlay
		hook_end:
			JMP[gZoneOverlayTrampoline]
		}
	}
}
