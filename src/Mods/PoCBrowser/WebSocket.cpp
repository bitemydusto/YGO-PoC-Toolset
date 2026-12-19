#include "WebSocket.h"
#include "Util.h"

#pragma comment(lib, "winhttp.lib")

namespace Browser
{
	WebSocket::~WebSocket()
	{
		Close();
	}

	bool WebSocket::Connect(const std::string& url, std::string& error)
	{
		Close();

		// WinHttpCrackUrl only knows http/https
		std::wstring wide = Widen(url);
		bool secure = false;
		if (wide.rfind(L"wss://", 0) == 0) { wide = L"https://" + wide.substr(6); secure = true; }
		else if (wide.rfind(L"ws://", 0) == 0) { wide = L"http://" + wide.substr(5); }
		else if (wide.rfind(L"https://", 0) == 0) { secure = true; }
		else if (wide.rfind(L"http://", 0) != 0) { error = "the server URL must start with ws:// or wss://"; return false; }

		wchar_t host[256] = {};
		wchar_t path[1024] = {};
		URL_COMPONENTS parts = {};
		parts.dwStructSize = sizeof(parts);
		parts.lpszHostName = host;
		parts.dwHostNameLength = _countof(host);
		parts.lpszUrlPath = path;
		parts.dwUrlPathLength = _countof(path);
		if (!WinHttpCrackUrl(wide.c_str(), 0, 0, &parts))
		{
			error = "invalid server URL";
			return false;
		}
		std::wstring requestPath = path[0] ? path : L"/";

		session = WinHttpOpen(L"PoCBrowser/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY, WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
		if (!session) { error = std::format("WinHttpOpen failed ({})", GetLastError()); return false; }

		connection = WinHttpConnect(session, host, parts.nPort, 0);
		if (!connection) { error = std::format("WinHttpConnect failed ({})", GetLastError()); CloseHandles(); return false; }

		HINTERNET request = WinHttpOpenRequest(connection, L"GET", requestPath.c_str(), nullptr, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, secure ? WINHTTP_FLAG_SECURE : 0);
		if (!request) { error = std::format("WinHttpOpenRequest failed ({})", GetLastError()); CloseHandles(); return false; }

		bool ok = WinHttpSetOption(request, WINHTTP_OPTION_UPGRADE_TO_WEB_SOCKET, nullptr, 0)
			&& WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0)
			&& WinHttpReceiveResponse(request, nullptr);
		if (!ok)
		{
			error = std::format("could not reach the server ({})", GetLastError());
			WinHttpCloseHandle(request);
			CloseHandles();
			return false;
		}

		DWORD status = 0;
		DWORD statusSize = sizeof(status);
		WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize, WINHTTP_NO_HEADER_INDEX);
		if (status != 101)
		{
			error = std::format("the server refused the WebSocket connection (HTTP {})", status);
			WinHttpCloseHandle(request);
			CloseHandles();
			return false;
		}

		HINTERNET upgraded = WinHttpWebSocketCompleteUpgrade(request, 0);
		WinHttpCloseHandle(request);
		if (!upgraded) { error = std::format("WebSocket upgrade failed ({})", GetLastError()); CloseHandles(); return false; }

		std::lock_guard lock(closeMutex);
		socket = upgraded;
		return true;
	}

	bool WebSocket::Send(WINHTTP_WEB_SOCKET_BUFFER_TYPE type, const void* data, size_t size)
	{
		std::lock_guard lock(sendMutex);
		HINTERNET current = socket;
		if (!current) return false;
		return WinHttpWebSocketSend(current, type, (PVOID)data, (DWORD)size) == NO_ERROR;
	}
	bool WebSocket::SendText(const std::string& text)
	{
		return Send(WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE, text.data(), text.size());
	}
	bool WebSocket::SendBinary(const uint8_t* data, size_t size)
	{
		return Send(WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE, data, size);
	}

	bool WebSocket::Receive(std::vector<uint8_t>& message, bool& isBinary)
	{
		message.clear();
		uint8_t buffer[8192];
		while (true)
		{
			HINTERNET current = socket;
			if (!current) return false;

			DWORD read = 0;
			WINHTTP_WEB_SOCKET_BUFFER_TYPE type;
			DWORD result = WinHttpWebSocketReceive(current, buffer, sizeof(buffer), &read, &type);
			if (result != NO_ERROR || type == WINHTTP_WEB_SOCKET_CLOSE_BUFFER_TYPE) return false;

			message.insert(message.end(), buffer, buffer + read);
			if (message.size() > MaxMessageSize) return false;

			switch (type)
			{
			case WINHTTP_WEB_SOCKET_BINARY_MESSAGE_BUFFER_TYPE: isBinary = true; return true;
			case WINHTTP_WEB_SOCKET_UTF8_MESSAGE_BUFFER_TYPE: isBinary = false; return true;
			default: break; // fragment, keep reading
			}
		}
	}

	void WebSocket::Close()
	{
		std::lock_guard lock(closeMutex);
		if (socket)
		{
			{
				std::lock_guard sendLock(sendMutex);
				WinHttpWebSocketClose(socket, WINHTTP_WEB_SOCKET_SUCCESS_CLOSE_STATUS, nullptr, 0);
			}
			WinHttpCloseHandle(socket);
			socket = nullptr;
		}
		CloseHandles();
	}
	void WebSocket::CloseHandles()
	{
		if (connection) { WinHttpCloseHandle(connection); connection = nullptr; }
		if (session) { WinHttpCloseHandle(session); session = nullptr; }
	}
}
