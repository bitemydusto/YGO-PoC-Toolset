#pragma once

// WebSocket client on top of WinHTTP (Windows 8 or newer). One thread may receive while others send.

#include <Windows.h>
#include <winhttp.h>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace Browser
{
	class WebSocket
	{
	public:
		WebSocket() = default;
		~WebSocket();
		WebSocket(const WebSocket&) = delete;
		WebSocket& operator=(const WebSocket&) = delete;

		// url: ws://host:port/path or wss://host:port/path
		bool Connect(const std::string& url, std::string& error);
		bool SendText(const std::string& text);
		bool SendBinary(const uint8_t* data, size_t size);
		// Blocks until a whole message arrives. Returns false when the connection is closed or broken.
		bool Receive(std::vector<uint8_t>& message, bool& isBinary);
		// Safe to call from another thread, unblocks Receive
		void Close();
		bool IsOpen() const { return socket != nullptr; }

	private:
		bool Send(WINHTTP_WEB_SOCKET_BUFFER_TYPE type, const void* data, size_t size);
		void CloseHandles();

		HINTERNET session = nullptr;
		HINTERNET connection = nullptr;
		HINTERNET socket = nullptr;
		std::mutex sendMutex;
		std::mutex closeMutex;

		static constexpr size_t MaxMessageSize = 256 * 1024;
	};
}
