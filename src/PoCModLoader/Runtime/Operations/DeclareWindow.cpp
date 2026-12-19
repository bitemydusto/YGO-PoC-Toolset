#include <windows.h>
#include <string>
#include <vector>
#include "Actions.h"

namespace Runtime::Operations::Actions
{
	namespace
	{
		struct InputBoxData { const wchar_t* prompt; std::wstring* result; };

		INT_PTR CALLBACK InputBoxProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
		{
			switch (msg)
			{
			case WM_INITDIALOG:
			{
				auto* data = (InputBoxData*)lp;
				SetWindowLongPtrW(dlg, DWLP_USER, (LONG_PTR)data);
				SetDlgItemTextW(dlg, 100, data->prompt);
				SetDlgItemTextW(dlg, 101, data->result->c_str());
				SendDlgItemMessageW(dlg, 101, EM_SETSEL, 0, -1);
				SetFocus(GetDlgItem(dlg, 101));
				return FALSE; // focus set manually
			}
			case WM_COMMAND:
				if (LOWORD(wp) == IDOK)
				{
					auto* data = (InputBoxData*)GetWindowLongPtrW(dlg, DWLP_USER);
					int len = GetWindowTextLengthW(GetDlgItem(dlg, 101));
					std::wstring text(len, L'\0');
					GetDlgItemTextW(dlg, 101, text.data(), len + 1);
					*data->result = text;
					EndDialog(dlg, IDOK);
					return TRUE;
				}
				if (LOWORD(wp) == IDCANCEL)
				{
					EndDialog(dlg, IDCANCEL);
					return TRUE;
				}
			}
			return FALSE;
		}

		void Align(std::vector<BYTE>& b, size_t a) { while (b.size() % a) b.push_back(0); }
		template<class T> void Put(std::vector<BYTE>& b, T v) { auto p = (BYTE*)&v; b.insert(b.end(), p, p + sizeof(T)); }
		void PutStr(std::vector<BYTE>& b, const wchar_t* s) { do { Put<WORD>(b, *s); } while (*s++); }

		void AddItem(std::vector<BYTE>& b, DWORD style, short x, short y, short cx, short cy, WORD id, WORD cls, const wchar_t* text)
		{
			Align(b, 4); // items must start on a DWORD boundary
			DLGITEMTEMPLATE it = { style | WS_CHILD | WS_VISIBLE, 0, x, y, cx, cy, id };
			Put(b, it);
			Put<WORD>(b, 0xFFFF); Put<WORD>(b, cls); // predefined class: 0x80 button, 0x81 edit, 0x82 static
			PutStr(b, text);
			Put<WORD>(b, 0); // no creation data
		}
		// Shows a modal text prompt. `text` is the initial value and receives the result.
		// Returns true on OK, false on Cancel/close.
		bool InputBox(HWND owner, const wchar_t* title, const wchar_t* prompt, std::wstring& text)
		{
			std::vector<BYTE> b;
			DLGTEMPLATE dt = { DS_MODALFRAME | DS_CENTER | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU, 0, 4, 0, 0, 240, 62 };
			Put(b, dt);
			Put<WORD>(b, 0);                         // no menu
			Put<WORD>(b, 0);                         // default dialog class
			PutStr(b, title);
			Put<WORD>(b, 9); PutStr(b, L"Segoe UI"); // font (DS_SETFONT)

			AddItem(b, SS_LEFT, 7, 7, 226, 10, 100, 0x0082, L"");
			AddItem(b, ES_AUTOHSCROLL | WS_BORDER | WS_TABSTOP, 7, 20, 226, 13, 101, 0x0081, L"");
			AddItem(b, BS_DEFPUSHBUTTON | WS_TABSTOP, 129, 40, 50, 14, IDOK, 0x0080, L"OK");
			AddItem(b, BS_PUSHBUTTON | WS_TABSTOP, 183, 40, 50, 14, IDCANCEL, 0x0080, L"Cancel");

			InputBoxData data{ prompt, &text };
			return DialogBoxIndirectParamW(GetModuleHandleW(nullptr), (LPCDLGTEMPLATEW)b.data(), owner,
				InputBoxProc, (LPARAM)&data) == IDOK;
		}
	}

	uint16_t DeclareCard()
	{
		std::wstring name = L"";
		if (InputBox(GetActiveWindow(), L"Prohibition", L"Declare a card name:", name))
		{
			int id = Runtime::Operations::Actions::GetCardIdByName(std::string(name.begin(), name.end()).c_str());
			if (id < 0) return 0xffff;
			return (uint16_t)id;
		}
		return 0xffff;
	}
}