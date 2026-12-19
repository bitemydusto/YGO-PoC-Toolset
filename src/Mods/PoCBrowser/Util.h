#pragma once

#include <Windows.h>
#include <cstdint>
#include <string>
#include <format>

namespace Browser
{
	// Appends a line to mods\PoCBrowser.log (thread-safe)
	void Log(const std::string& text);

	template<class... Args>
	void Logf(std::format_string<Args...> fmt, Args&&... args)
	{
		Log(std::format(fmt, std::forward<Args>(args)...));
	}

	std::wstring Widen(const std::string& utf8);
	std::string Narrow(const std::wstring& wide);

	// "{XXXXXXXX-XXXX-XXXX-XXXX-XXXXXXXXXXXX}"
	std::string GuidToString(const GUID& guid);
	bool GuidFromString(const std::string& text, GUID& guid);

}
