#include "BrowserWindow.h"
#include "BanLists.h"
#include "Config.h"
#include "Lobby.h"
#include "Util.h"

#include <Windows.h>
#include <CommCtrl.h>
#include <algorithm>
#include <ctime>
#include <thread>

#pragma comment(lib, "comctl32.lib")

// This DLL's own module handle, for the window class
extern "C" IMAGE_DOS_HEADER __ImageBase;

namespace Browser::Window
{
	namespace
	{
		constexpr UINT WM_LOBBY_CHANGED = WM_APP + 1;
		const wchar_t* ClassName = L"PoCBrowserWindow";

		// Control IDs. Kept away from IDOK/IDCANCEL (1/2), which IsDialogMessage sends for Enter/Escape.
		enum : int
		{
			ID_SERVER_LABEL = 100,
			ID_SERVER,
			ID_NAME_LABEL,
			ID_NAME,
			ID_CONNECT,
			ID_STATUS,
			ID_ROOMS_LABEL,
			ID_ROOMS,
			ID_ROOM_NAME,
			ID_CREATE,
			ID_JOIN,
			ID_REFRESH,
			ID_ROOM_TITLE,
			ID_MEMBERS,
			ID_HINT,
			ID_LEAVE,
			ID_CHAT_LABEL,
			ID_CHAT_LOG,
			ID_CHAT_INPUT,
			ID_SEND,
			ID_BANLIST_LABEL,
			ID_BANLIST,
		};

		HWND gWindow = nullptr;
		HFONT gFont = nullptr;
		uint64_t gLastChat = 0;

		HWND Item(int id) { return GetDlgItem(gWindow, id); }

		std::wstring GetText(int id)
		{
			HWND control = Item(id);
			int length = GetWindowTextLengthW(control);
			std::wstring text(length, L'\0');
			if (length > 0) GetWindowTextW(control, text.data(), length + 1);
			return text;
		}
		std::string GetTrimmedText(int id)
		{
			std::wstring text = GetText(id);
			size_t first = text.find_first_not_of(L" \t");
			if (first == std::wstring::npos) return {};
			size_t last = text.find_last_not_of(L" \t");
			return Narrow(text.substr(first, last - first + 1));
		}
		void SetText(int id, const std::string& text)
		{
			SetWindowTextW(Item(id), Widen(text).c_str());
		}
		void Enable(int id, bool enabled)
		{
			EnableWindow(Item(id), enabled ? TRUE : FALSE);
		}

		HWND Create(const wchar_t* className, const wchar_t* text, DWORD style, int id, DWORD exStyle = 0)
		{
			HWND control = CreateWindowExW(exStyle, className, text, WS_CHILD | WS_VISIBLE | style,
				0, 0, 10, 10, gWindow, (HMENU)(INT_PTR)id, GetModuleHandleW(nullptr), nullptr);
			SendMessageW(control, WM_SETFONT, (WPARAM)gFont, FALSE);
			return control;
		}

		void CreateControls()
		{
			const Config& config = GetConfig();

			Create(L"STATIC", L"Server", SS_LEFT | SS_CENTERIMAGE, ID_SERVER_LABEL);
			Create(L"EDIT", Widen(config.server).c_str(), WS_TABSTOP | ES_AUTOHSCROLL, ID_SERVER, WS_EX_CLIENTEDGE);
			Create(L"STATIC", L"Name", SS_LEFT | SS_CENTERIMAGE, ID_NAME_LABEL);
			HWND name = Create(L"EDIT", Widen(config.playerName).c_str(), WS_TABSTOP | ES_AUTOHSCROLL, ID_NAME, WS_EX_CLIENTEDGE);
			SendMessageW(name, EM_SETLIMITTEXT, 24, 0);
			Create(L"BUTTON", L"Connect", WS_TABSTOP | BS_PUSHBUTTON, ID_CONNECT);
			Create(L"STATIC", L"", SS_LEFT | SS_CENTERIMAGE | SS_ENDELLIPSIS, ID_STATUS);

			// Ban list: "Default" plus the lists from mods\banlists.json. Locked while in a room.
			Create(L"STATIC", L"Ban list", SS_LEFT | SS_CENTERIMAGE, ID_BANLIST_LABEL);
			HWND banList = Create(L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST, ID_BANLIST);
			for (const auto& name : BanLists::Names()) SendMessageW(banList, CB_ADDSTRING, 0, (LPARAM)Widen(name).c_str());
			SendMessageW(banList, CB_SETCURSEL, BanLists::Selected(), 0);

			Create(L"STATIC", L"Rooms", SS_LEFT, ID_ROOMS_LABEL);
			HWND rooms = Create(WC_LISTVIEWW, L"", WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | LVS_NOSORTHEADER, ID_ROOMS, WS_EX_CLIENTEDGE);
			ListView_SetExtendedListViewStyle(rooms, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
			const wchar_t* columns[] = { L"Room", L"Players", L"Status" };
			const int widths[] = { 180, 60, 110 };
			for (int i = 0; i < 3; i++)
			{
				LVCOLUMNW column = {};
				column.mask = LVCF_TEXT | LVCF_WIDTH;
				column.pszText = (LPWSTR)columns[i];
				column.cx = widths[i];
				ListView_InsertColumn(rooms, i, &column);
			}
			HWND roomName = Create(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, ID_ROOM_NAME, WS_EX_CLIENTEDGE);
			SendMessageW(roomName, EM_SETLIMITTEXT, 32, 0);
			SendMessageW(roomName, EM_SETCUEBANNER, TRUE, (LPARAM)L"New room name");
			Create(L"BUTTON", L"Create", WS_TABSTOP | BS_PUSHBUTTON, ID_CREATE);
			Create(L"BUTTON", L"Join", WS_TABSTOP | BS_PUSHBUTTON, ID_JOIN);
			Create(L"BUTTON", L"Refresh", WS_TABSTOP | BS_PUSHBUTTON, ID_REFRESH);

			Create(L"STATIC", L"", SS_LEFT | SS_ENDELLIPSIS, ID_ROOM_TITLE);
			Create(L"LISTBOX", L"", WS_VSCROLL | LBS_NOINTEGRALHEIGHT | LBS_NOSEL, ID_MEMBERS, WS_EX_CLIENTEDGE);
			Create(L"STATIC", L"", SS_LEFT, ID_HINT);
			Create(L"BUTTON", L"Leave room", WS_TABSTOP | BS_PUSHBUTTON, ID_LEAVE);

			Create(L"STATIC", L"Chat", SS_LEFT, ID_CHAT_LABEL);
			HWND log = Create(L"EDIT", L"", WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL, ID_CHAT_LOG, WS_EX_CLIENTEDGE);
			SendMessageW(log, EM_SETLIMITTEXT, 1024 * 1024, 0);
			HWND input = Create(L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL, ID_CHAT_INPUT, WS_EX_CLIENTEDGE);
			SendMessageW(input, EM_SETLIMITTEXT, 300, 0);
			Create(L"BUTTON", L"Send", WS_TABSTOP | BS_PUSHBUTTON, ID_SEND);
		}

		void Place(int id, int x, int y, int width, int height)
		{
			MoveWindow(Item(id), x, y, (std::max)(width, 0), (std::max)(height, 0), TRUE);
		}

		void Layout()
		{
			RECT client;
			GetClientRect(gWindow, &client);
			const int width = client.right;
			const int height = client.bottom;
			const int margin = 10;
			const int gap = 6;
			const int row = 24;
			const int label = 18;
			const int button = 80;

			// Connection row
			int y = margin;
			int x = margin;
			Place(ID_SERVER_LABEL, x, y, 42, row);
			x += 42;
			int nameWidth = 140;
			int serverWidth = width - margin - button - gap - nameWidth - gap - 38 - gap - x;
			Place(ID_SERVER, x, y, serverWidth, row);
			x += serverWidth + gap;
			Place(ID_NAME_LABEL, x, y, 38, row);
			x += 38;
			Place(ID_NAME, x, y, nameWidth, row);
			x += nameWidth + gap;
			Place(ID_CONNECT, x, y, button + 10, row);

			y += row + 2;
			const int banListLabel = 52;
			const int banListWidth = 180;
			Place(ID_STATUS, margin, y, width - 2 * margin - banListLabel - banListWidth - gap, row);
			Place(ID_BANLIST_LABEL, width - margin - banListWidth - banListLabel, y, banListLabel, row);
			// A drop-down list's height includes its open list
			Place(ID_BANLIST, width - margin - banListWidth, y, banListWidth, 240);
			y += row + gap;

			// Rooms (left) and current room (right)
			const int panelTop = y;
			const int panelBottom = panelTop + (height - panelTop - margin) / 2;
			const int leftWidth = (width - 3 * margin) * 11 / 20;
			const int rightX = margin + leftWidth + margin;
			const int rightWidth = width - rightX - margin;
			const int listTop = panelTop + label;
			const int buttonsY = panelBottom - row;

			Place(ID_ROOMS_LABEL, margin, panelTop, leftWidth, label);
			Place(ID_ROOMS, margin, listTop, leftWidth, buttonsY - gap - listTop);
			int roomNameWidth = leftWidth - 3 * (button - 10 + gap);
			Place(ID_ROOM_NAME, margin, buttonsY, roomNameWidth, row);
			x = margin + roomNameWidth + gap;
			Place(ID_CREATE, x, buttonsY, button - 10, row);
			x += button - 10 + gap;
			Place(ID_JOIN, x, buttonsY, button - 10, row);
			x += button - 10 + gap;
			Place(ID_REFRESH, x, buttonsY, button - 10, row);

			// What to do next, under the player list
			const int hintHeight = 3 * label;
			Place(ID_ROOM_TITLE, rightX, panelTop, rightWidth, label);
			Place(ID_MEMBERS, rightX, listTop, rightWidth, buttonsY - gap - hintHeight - gap - listTop);
			Place(ID_HINT, rightX, buttonsY - gap - hintHeight, rightWidth, hintHeight);
			Place(ID_LEAVE, rightX + rightWidth - button - 20, buttonsY, button + 20, row);

			// Chat
			const int chatTop = panelBottom + margin;
			const int inputY = height - margin - row;
			Place(ID_CHAT_LABEL, margin, chatTop, width - 2 * margin, label);
			Place(ID_CHAT_LOG, margin, chatTop + label, width - 2 * margin, inputY - gap - chatTop - label);
			Place(ID_CHAT_INPUT, margin, inputY, width - 2 * margin - button - gap, row);
			Place(ID_SEND, width - margin - button, inputY, button, row);

			// Let the room name column take the spare width
			HWND rooms = Item(ID_ROOMS);
			RECT listRect;
			GetClientRect(rooms, &listRect);
			int nameColumn = listRect.right - ListView_GetColumnWidth(rooms, 1) - ListView_GetColumnWidth(rooms, 2);
			ListView_SetColumnWidth(rooms, 0, (std::max)(nameColumn, 80));
		}

		uint32_t SelectedRoomId()
		{
			HWND rooms = Item(ID_ROOMS);
			int index = ListView_GetNextItem(rooms, -1, LVNI_SELECTED);
			if (index < 0) return 0;
			LVITEMW item = {};
			item.mask = LVIF_PARAM;
			item.iItem = index;
			ListView_GetItem(rooms, &item);
			return (uint32_t)item.lParam;
		}

		std::wstring RoomStatusText(const Lobby::RoomSummary& room)
		{
			if (!room.compatible) return L"Different cards/ban list";
			if (room.started) return L"In a duel";
			if (room.players >= room.maxPlayers) return L"Full";
			return L"Waiting";
		}

		void UpdateRooms()
		{
			HWND rooms = Item(ID_ROOMS);
			uint32_t selected = SelectedRoomId();
			auto list = Lobby::GetRooms();

			SendMessageW(rooms, WM_SETREDRAW, FALSE, 0);
			ListView_DeleteAllItems(rooms);
			for (int i = 0; i < (int)list.size(); i++)
			{
				const auto& room = list[i];
				std::wstring name = Widen(room.name);
				LVITEMW item = {};
				item.mask = LVIF_TEXT | LVIF_PARAM;
				item.iItem = i;
				item.pszText = name.data();
				item.lParam = (LPARAM)room.id;
				int index = ListView_InsertItem(rooms, &item);

				std::wstring players = std::format(L"{}/{}", room.players, room.maxPlayers);
				ListView_SetItemText(rooms, index, 1, players.data());
				std::wstring status = RoomStatusText(room);
				ListView_SetItemText(rooms, index, 2, status.data());

				if (room.id == selected) ListView_SetItemState(rooms, index, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
			}
			SendMessageW(rooms, WM_SETREDRAW, TRUE, 0);
			InvalidateRect(rooms, nullptr, TRUE);
		}

		std::string StateText(const std::string& state)
		{
			if (state == "hosting") return "hosting - ready";
			if (state == "canJoin") return "sees the host - ready";
			if (state == "searching") return "looking for the host's game";
			if (state == "playing") return "connected";
			return "not ready";
		}

		const Lobby::RoomMember* FindMember(const Lobby::RoomInfo& room, const char* state)
		{
			for (const auto& member : room.members)
			{
				if (member.state == state) return &member;
			}
			return nullptr;
		}

		// Tells the players what to do in the game's network duel menu
		std::string HintText(const Lobby::RoomInfo& room)
		{
			if (!room.id) return "Join a room from the list, or create one.";
			if (room.started) return "The games are connected.";
			if (room.members.size() < 2) return "Waiting for an opponent to join the room.";

			const auto* host = FindMember(room, "hosting");
			const auto* guest = FindMember(room, "canJoin");
			if (host && guest)
			{
				return guest->id == Lobby::SelfId()
					? std::format("Ready! Pick {}'s game in the game's Join list.", host->name)
					: std::format("Ready! {} can now join your game.", guest->name);
			}
			if (host)
			{
				const auto& other = room.members[0].id == host->id ? room.members[1] : room.members[0];
				if (other.state == "searching")
				{
					return other.id == Lobby::SelfId()
						? std::format("Waiting for {}'s game to show up in your Join list...", host->name)
						: std::format("Waiting for your game to show up in {}'s Join list...", other.name);
				}
				return other.id == Lobby::SelfId()
					? std::format("{} is hosting. In the game, open the network duel menu and choose Join.", host->name)
					: std::format("You're hosting. Waiting for {} to open Join in the game.", other.name);
			}
			if (FindMember(room, "searching") || FindMember(room, "canJoin"))
			{
				const auto* searching = FindMember(room, "searching");
				if (!searching) searching = FindMember(room, "canJoin");
				return searching->id == Lobby::SelfId()
					? "You're in the Join list. The other player has to choose Host in the game."
					: std::format("{} is waiting to join. In the game, open the network duel menu and choose Host.", searching->name);
			}
			return "In the game, open the network duel menu: one of you chooses Host, the other chooses Join.";
		}

		void UpdateRoom()
		{
			auto room = Lobby::GetRoom();
			uint32_t self = Lobby::SelfId();

			if (room.id) SetText(ID_ROOM_TITLE, std::format("Room: {}{}", room.name, room.started ? " (in a duel)" : ""));
			else SetText(ID_ROOM_TITLE, "Not in a room");

			HWND members = Item(ID_MEMBERS);
			SendMessageW(members, LB_RESETCONTENT, 0, 0);
			for (const auto& member : room.members)
			{
				std::string line = member.name;
				if (member.id == self) line += " (you)";
				line += " - " + StateText(member.state);
				SendMessageW(members, LB_ADDSTRING, 0, (LPARAM)Widen(line).c_str());
			}
			if (room.id && room.members.size() < 2) SendMessageW(members, LB_ADDSTRING, 0, (LPARAM)L"Waiting for an opponent...");

			SetText(ID_HINT, HintText(room));
		}

		void UpdateControls()
		{
			auto status = Lobby::GetStatus();
			bool connected = status == Lobby::Status::Connected;
			auto room = Lobby::GetRoom();
			bool inRoom = connected && room.id != 0;

			switch (status)
			{
			case Lobby::Status::Disconnected:
			{
				std::string error = Lobby::LastError();
				SetText(ID_STATUS, error.empty() ? "Not connected." : "Not connected: " + error);
			}break;
			case Lobby::Status::Connecting:
				SetText(ID_STATUS, "Connecting...");
				break;
			case Lobby::Status::Connected:
				SetText(ID_STATUS, std::format("Connected to {}.", Lobby::GetServerName()));
				break;
			case Lobby::Status::Reconnecting:
				SetText(ID_STATUS, "Couldn't connect (" + Lobby::LastError() + "), retrying...");
				break;
			}
			SetText(ID_CONNECT, status == Lobby::Status::Disconnected ? "Connect" : "Disconnect");
			Enable(ID_SERVER, status == Lobby::Status::Disconnected);
			Enable(ID_NAME, status == Lobby::Status::Disconnected);

			Enable(ID_ROOMS, connected);
			Enable(ID_ROOM_NAME, connected);
			Enable(ID_CREATE, connected);
			Enable(ID_REFRESH, connected);

			bool canJoin = false;
			if (uint32_t selected = connected ? SelectedRoomId() : 0; selected && selected != room.id)
			{
				for (const auto& summary : Lobby::GetRooms())
				{
					if (summary.id == selected) canJoin = summary.compatible && !summary.started && summary.players < summary.maxPlayers;
				}
			}
			Enable(ID_JOIN, canJoin);

			// The list can't change in a room: it's in the fingerprint the server matched the room on
			Enable(ID_BANLIST, room.id == 0);

			Enable(ID_LEAVE, inRoom);
			Enable(ID_CHAT_INPUT, inRoom);
			Enable(ID_SEND, inRoom);
		}

		void AppendChat()
		{
			HWND log = Item(ID_CHAT_LOG);
			std::wstring text;
			for (const auto& line : Lobby::GetChat(gLastChat))
			{
				gLastChat = line.sequence;
				time_t now = time(nullptr);
				tm local = {};
				localtime_s(&local, &now);
				std::string formatted = line.name.empty()
					? std::format("[{:02}:{:02}] * {}", local.tm_hour, local.tm_min, line.text)
					: std::format("[{:02}:{:02}] {}: {}", local.tm_hour, local.tm_min, line.name, line.text);
				text += Widen(formatted) + L"\r\n";
			}
			if (text.empty()) return;

			// Keep the log from growing forever
			int length = GetWindowTextLengthW(log);
			if (length > 200000)
			{
				SendMessageW(log, EM_SETSEL, 0, 100000);
				SendMessageW(log, EM_REPLACESEL, FALSE, (LPARAM)L"");
				length = GetWindowTextLengthW(log);
			}
			SendMessageW(log, EM_SETSEL, length, length);
			SendMessageW(log, EM_REPLACESEL, FALSE, (LPARAM)text.c_str());
			SendMessageW(log, EM_SCROLLCARET, 0, 0);
		}

		void ToggleConnection()
		{
			if (Lobby::GetStatus() != Lobby::Status::Disconnected)
			{
				Lobby::Disconnect();
				return;
			}
			std::string server = GetTrimmedText(ID_SERVER);
			std::string name = GetTrimmedText(ID_NAME);
			if (server.empty() || name.empty())
			{
				MessageBoxW(gWindow, L"Enter the server address and your name first.", L"PoC Lobby", MB_OK | MB_ICONINFORMATION);
				return;
			}
			if (server.rfind("ws://", 0) != 0 && server.rfind("wss://", 0) != 0)
			{
				// "1.2.3.4:5062" → "ws://1.2.3.4:5062/ws"
				server = "ws://" + server;
				if (server.find('/', 5) == std::string::npos) server += "/ws";
				SetText(ID_SERVER, server);
			}
			SaveConnection(server, name);
			Lobby::Connect(server, name);
		}

		void SendChat()
		{
			std::string text = GetTrimmedText(ID_CHAT_INPUT);
			if (text.empty()) return;
			if (Lobby::Chat(text)) SetWindowTextW(Item(ID_CHAT_INPUT), L"");
		}

		void CreateNamedRoom()
		{
			std::string name = GetTrimmedText(ID_ROOM_NAME);
			Lobby::CreateRoom(name);
			SetWindowTextW(Item(ID_ROOM_NAME), L"");
		}

		void OnBanListChanged()
		{
			HWND banList = Item(ID_BANLIST);
			int index = (int)SendMessageW(banList, CB_GETCURSEL, 0, 0);
			if (index < 0 || index == BanLists::Selected()) return;
			if (Lobby::GetRoom().id != 0 || !BanLists::Select(index))
			{
				SendMessageW(banList, CB_SETCURSEL, BanLists::Selected(), 0);
				return;
			}
			// The server got the old list in this connection's fingerprint: connect again with the new one
			if (Lobby::GetStatus() != Lobby::Status::Disconnected) Lobby::Reconnect();
		}

		void JoinSelected()
		{
			if (uint32_t id = SelectedRoomId()) Lobby::JoinRoom(id);
		}

		// Enter pressed (IsDialogMessage turns it into IDOK): act on the field that has the focus
		void OnEnter()
		{
			int focused = GetDlgCtrlID(GetFocus());
			switch (focused)
			{
			case ID_SERVER:
			case ID_NAME:
				if (Lobby::GetStatus() == Lobby::Status::Disconnected) ToggleConnection();
				break;
			case ID_ROOM_NAME: CreateNamedRoom(); break;
			case ID_ROOMS: JoinSelected(); break;
			case ID_CHAT_INPUT: SendChat(); break;
			}
		}

		LRESULT CALLBACK WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
		{
			switch (message)
			{
			case WM_CREATE:
				gWindow = window;
				CreateControls();
				return 0;

			case WM_SIZE:
				Layout();
				return 0;

			case WM_GETMINMAXINFO:
			{
				auto info = (MINMAXINFO*)lParam;
				info->ptMinTrackSize = { 640, 480 };
				return 0;
			}

			case WM_COMMAND:
			{
				int id = LOWORD(wParam);
				if (id == ID_BANLIST)
				{
					if (HIWORD(wParam) == CBN_SELCHANGE) OnBanListChanged();
					return 0;
				}
				if (HIWORD(wParam) != BN_CLICKED && id != IDOK) break;
				switch (id)
				{
				case IDOK: OnEnter(); break;
				case ID_CONNECT: ToggleConnection(); break;
				case ID_CREATE: CreateNamedRoom(); break;
				case ID_JOIN: JoinSelected(); break;
				case ID_REFRESH: Lobby::RefreshRooms(); break;
				case ID_LEAVE: Lobby::LeaveRoom(); break;
				case ID_SEND: SendChat(); break;
				}
				return 0;
			}

			case WM_NOTIFY:
			{
				auto header = (NMHDR*)lParam;
				if (header->idFrom == ID_ROOMS)
				{
					if (header->code == LVN_ITEMCHANGED) UpdateControls();
					else if (header->code == NM_DBLCLK) JoinSelected();
				}
				return 0;
			}

			case WM_LOBBY_CHANGED:
				if (wParam & Lobby::ChangedRooms) UpdateRooms();
				if (wParam & Lobby::ChangedRoom) UpdateRoom();
				if (wParam & Lobby::ChangedChat) AppendChat();
				UpdateControls();
				return 0;

			case WM_CTLCOLORSTATIC:
			{
				// Labels on the window background; the read-only chat log stays white
				HDC dc = (HDC)wParam;
				if ((HWND)lParam == Item(ID_CHAT_LOG))
				{
					SetBkColor(dc, GetSysColor(COLOR_WINDOW));
					return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
				}
				SetBkColor(dc, GetSysColor(COLOR_BTNFACE));
				return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
			}

			case WM_CLOSE:
				// The window lives as long as the game: closing only minimizes it
				ShowWindow(window, SW_MINIMIZE);
				return 0;
			}
			return DefWindowProcW(window, message, wParam, lParam);
		}

		void Run()
		{
			INITCOMMONCONTROLSEX controls = { sizeof(controls), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES };
			InitCommonControlsEx(&controls);

			NONCLIENTMETRICSW metrics = { sizeof(metrics) };
			if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) gFont = CreateFontIndirectW(&metrics.lfMessageFont);
			if (!gFont) gFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);

			WNDCLASSEXW windowClass = { sizeof(windowClass) };
			windowClass.lpfnWndProc = WindowProc;
			windowClass.hInstance = (HINSTANCE)&__ImageBase;
			windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
			windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
			windowClass.hbrBackground = GetSysColorBrush(COLOR_BTNFACE);
			windowClass.lpszClassName = ClassName;
			if (!RegisterClassExW(&windowClass))
			{
				Logf("Browser window: RegisterClassEx failed ({})", ::GetLastError());
				return;
			}

			HWND window = CreateWindowExW(0, ClassName, L"PoC Lobby", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
				CW_USEDEFAULT, CW_USEDEFAULT, 780, 600, nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
			if (!window)
			{
				Logf("Browser window: CreateWindowEx failed ({})", ::GetLastError());
				return;
			}

			Lobby::SetListener(window, WM_LOBBY_CHANGED);
			// Pick up anything that happened before the window existed
			PostMessageW(window, WM_LOBBY_CHANGED, Lobby::ChangedStatus | Lobby::ChangedRooms | Lobby::ChangedRoom | Lobby::ChangedChat, 0);

			// Don't steal the focus from the game while it starts
			ShowWindow(window, SW_SHOWNOACTIVATE);
			Log("Browser window opened");

			MSG message;
			while (GetMessageW(&message, nullptr, 0, 0) > 0)
			{
				// Tab between controls, Enter as IDOK
				if (IsDialogMessageW(window, &message)) continue;
				TranslateMessage(&message);
				DispatchMessageW(&message);
			}
			Lobby::SetListener(nullptr, 0);
		}
	}

	void Start()
	{
		std::thread(Run).detach();
	}
}
