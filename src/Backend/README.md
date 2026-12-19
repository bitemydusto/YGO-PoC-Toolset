# PoC lobby server (PoCEndpoint)

The server the PoCBrowser mod connects to. It lists rooms, handles ready/chat/start, and relays the duel between the two players of a room. It doesn't run any game logic, so it needs very little CPU or memory.

## Running it

Needs the [.NET 10 runtime](https://dotnet.microsoft.com/download/dotnet/10.0) (ASP.NET Core Runtime), or the SDK to build it.

From the repo:

```
dotnet run --project src/Backend/PoCEndpoint -c Release
```

Or publish once and copy the folder to the machine that hosts it:

```
dotnet publish src/Backend/PoCEndpoint -c Release -o publish
cd publish
dotnet PoCEndpoint.dll
```

It listens on port 5062 on every network interface. Open `http://<address>:5062/` in a browser: if it shows the server status, the players can reach it too.

Players put `<address>:5062` in the browser window's Server field (it becomes `ws://<address>:5062/ws`).

## Settings

In `appsettings.json` (next to `PoCEndpoint.dll` after publishing):

- `Urls`: the address and port to listen on. Default `http://0.0.0.0:5062`.
- `Lobby:ServerName`: shown to the players when they connect.
- `Lobby:MaxClients`, `MaxMessageBytes`, `SendQueueLength`: limits.
- `Lobby:MaxNameLength`, `MaxRoomNameLength`, `MaxChatLength`: text limits.
- `Lobby:ChatMessagesPerWindow`, `ChatWindowSeconds`: chat rate limit.
- `Lobby:KeepAliveSeconds`: WebSocket ping interval.

Any of them can also be set from the command line, e.g. `dotnet PoCEndpoint.dll --Urls http://0.0.0.0:6000 --Lobby:ServerName "My server"`.

## Playing over the internet

- **Port forwarding:** forward TCP port 5062 on the router to the server PC, and allow it through Windows Firewall.
- **Firewall rule:** on Windows, from an administrator command prompt:
  `netsh advfirewall firewall add rule name="PoC Lobby" dir=in action=allow protocol=TCP localport=5062`
- **wss:// (encrypted):** put the server behind a reverse proxy that handles HTTPS (Caddy, nginx, IIS), forward `/ws` with WebSocket upgrade enabled, and use `wss://your.domain/ws` in the game.

The players connect only to this server, never to each other, so only the server needs an open port.

## Docker

```
docker build -t poc-lobby -f src/Backend/PoCEndpoint/Dockerfile src/Backend/PoCEndpoint
docker run -d -p 5062:5062 --name poc-lobby poc-lobby
```

The message format is described in [PROTOCOL.md](PROTOCOL.md).
