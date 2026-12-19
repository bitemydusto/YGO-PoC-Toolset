#pragma once

#include <Windows.h>
#include <cstdio>
#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <sstream>

#include "YGO.h"
#include "Command.h"


using Fn0 = uint32_t(__cdecl*)();
using Fn1 = uint32_t(__cdecl*)(uint32_t);
using Fn2 = uint32_t(__cdecl*)(uint32_t, uint32_t);
using Fn3 = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t);
using Fn4 = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t);
using Fn5 = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
using Fn6 = uint32_t(__cdecl*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

void Start();

uint32_t CallFunction(uintptr_t address, const std::vector<uint32_t>& args);

void HelpCommand();
void MenuCommand();
void CallCommand(uintptr_t address, uint32_t argsAddress);
void ExitCommand();

inline constexpr const char* kBanner = R"BANNER(
=========================================================================
 ____          ____  ____         _
|  _ \  ___   / ___||  _ \   ___ | |__   _   _   __ _   __ _   ___  _ __
| |_) |/ _ \ | |    | | | | / _ \| '_ \ | | | | / _` | / _` | / _ \| '__|
|  __/| (_) || |___ | |_| ||  __/| |_) || |_| || (_| || (_| ||  __/| |
|_|    \___/  \____||____/  \___||_.__/  \__,_| \__, | \__, | \___||_|
                                                |___/  |___/
                                                              by Kekhan
=========================================================================
)BANNER";