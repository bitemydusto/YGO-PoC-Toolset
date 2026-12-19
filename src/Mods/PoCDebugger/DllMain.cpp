#include "Debugger.h"
#include "Menu.h"

std::vector<Command> commands;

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
uint32_t CallFunction(uintptr_t address, const std::vector<uint32_t>& args)
{
    switch (args.size())
    {
        case 0:
        {
            auto fn = reinterpret_cast<Fn0>(address);
            return fn();
        }
        case 1:
        {
            auto fn = reinterpret_cast<Fn1>(address);
            return fn(args[0]);
        }
        case 2:
        {
            auto fn = reinterpret_cast<Fn2>(address);
            return fn(args[0], args[1]);
        }
        case 3:
        {
            auto fn = reinterpret_cast<Fn3>(address);
            return fn(args[0], args[1], args[2]);
        }
        case 4:
        {
            auto fn = reinterpret_cast<Fn4>(address);
            return fn(args[0], args[1], args[2], args[3]);
        }
        case 5:
        {
            auto fn = reinterpret_cast<Fn5>(address);
            return fn(args[0], args[1], args[2], args[3], args[4]);
        }
        case 6:
        {
            auto fn = reinterpret_cast<Fn6>(address);
            return fn(args[0], args[1], args[2], args[3], args[4], args[5]);
        }
		default:
		{
			std::cout << "Error: Too many arguments for function call.\n";
			return 0;
		}
    }
}
void Start()
{
    AllocConsole();

    FILE* f;
    freopen_s(&f, "CONIN$", "r", stdin);
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONOUT$", "w", stderr);

    HWND console = GetConsoleWindow();
    MoveWindow(console, 50, 50, 700, 900, TRUE);

	std::cout << kBanner << "\n";
	std::cout << "Type 'help' for the list of commands.\n\n";

    commands.push_back({"help", "", 0, (uintptr_t)HelpCommand});
    commands.push_back({ "menu", "menu", 0, (uintptr_t)MenuCommand });
	commands.push_back({"call", "call <address> [arg0] [arg1] ... [arg5]", 2, (uintptr_t)CallCommand});
	commands.push_back({ "exit", "exit", 0, (uintptr_t)ExitCommand });

    std::string line;

    while (std::getline(std::cin, line))
    {
        std::stringstream ss(line);

        std::string command;
        ss >> command;

        if (command.empty()) continue;
		bool found = false;
        for (const auto& cmd : commands)
        {
            if (command == cmd.name)
            {
                found = true;

                vector<uint32_t> args;
                for (std::string argString; ss >> argString;)
                {
                    args.push_back(static_cast<uint32_t>(std::stoull(argString, nullptr, 0)));
                }
                if (args.size() < cmd.args) goto invalid_usage;
                if (cmd.name == "call")
                {
                    vector<uint32_t> argsNew, funArgs;
					argsNew.push_back(args[0]);
					for (size_t i = 1; i < args.size(); i++)
					{
						funArgs.push_back(args[i]);
					}
                    argsNew.push_back(reinterpret_cast<uint32_t>(&funArgs));
					args = argsNew;
                }
                if (args.size() > cmd.args)
                {
                invalid_usage:
                    std::cout << "Invalid use of command, usage: " << cmd.usage << "\n";
                    break;
                }

                CallFunction(cmd.fun, args);
                break;
            }
        }
        if (!found)
        {
            std::cout << "Unknown command. Type 'help' for usage.\n";
        }
    }
}
void HelpCommand()
{
    for (const auto& cmd : commands)
    {
		if (cmd.name == "help") continue;
        std::cout << cmd.usage << "\n";
    }
}
void MenuCommand()
{
	system("cls");
    DebugMenu::OpenMainMenu();
	system("cls");
	std::cout << kBanner << "\n";
    std::cout << "Type 'help' for the list of commands.\n\n";
}
void CallCommand(uintptr_t address, uint32_t argsAddress)
{
	const std::vector<uint32_t>& args = *reinterpret_cast<const std::vector<uint32_t>*>(argsAddress);

    uint32_t result = CallFunction(address, args);
    std::cout << "Return value: 0x"
        << std::hex << result
        << std::dec
        << " (" << result << ")\n";
}
void ExitCommand()
{
	std::cout << "Exiting...\n";
    fclose(stdin);
    fclose(stdout);
    fclose(stderr);
    FreeConsole();
}