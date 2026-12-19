#include "Util.h"

#include <mutex>
#include <cstdio>
#include <objbase.h>

#pragma comment(lib, "ole32.lib")

namespace Browser
{
	namespace
	{
		std::mutex gLogMutex;
	}

	void Log(const std::string& text)
	{
		std::lock_guard lock(gLogMutex);

		SYSTEMTIME time;
		GetLocalTime(&time);

		FILE* file = nullptr;
		if (fopen_s(&file, "mods\\PoCBrowser.log", "a") != 0 || !file) return;
		fprintf(file, "[%02d:%02d:%02d.%03d] %s\n", time.wHour, time.wMinute, time.wSecond, time.wMilliseconds, text.c_str());
		fclose(file);
	}

	std::wstring Widen(const std::string& utf8)
	{
		if (utf8.empty()) return {};
		int size = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), nullptr, 0);
		std::wstring result(size, L'\0');
		MultiByteToWideChar(CP_UTF8, 0, utf8.data(), (int)utf8.size(), result.data(), size);
		return result;
	}
	std::string Narrow(const std::wstring& wide)
	{
		if (wide.empty()) return {};
		int size = WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), nullptr, 0, nullptr, nullptr);
		std::string result(size, '\0');
		WideCharToMultiByte(CP_UTF8, 0, wide.data(), (int)wide.size(), result.data(), size, nullptr, nullptr);
		return result;
	}

	std::string GuidToString(const GUID& guid)
	{
		wchar_t buffer[64] = {};
		StringFromGUID2(guid, buffer, 64);
		return Narrow(buffer);
	}
	bool GuidFromString(const std::string& text, GUID& guid)
	{
		std::wstring wide = Widen(text);
		return SUCCEEDED(CLSIDFromString(wide.c_str(), &guid));
	}

}
