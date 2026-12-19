# PoC lobby protocol (version 2)

The game (PoCBrowser mod) connects to `ws://<server>:5062/ws` with a WebSocket.

- **Text frames** carry JSON objects with a `"type"` field (lobby messages).
- **Binary frames** carry raw duel data. The server forwards them unchanged to the other player in the sender's room. They are the game's own DirectPlay payloads.

`GET /` returns the server status and `GET /rooms` the room list, both as JSON. You can open them in a browser to check that the server works.

## Client → server

| type | fields | notes |
|---|---|---|
| `hello` | `protocol` (int), `name`, `fingerprint` | Must be the first message. A wrong protocol gets an `error` and the connection is closed. |
| `listRooms` | | Reply: `rooms`. |
| `createRoom` | `name` (optional) | Leaves the current room first. The creator is the host. |
| `joinRoom` | `id` | |
| `joinOrCreate` | `name` | Joins the room with that name (case-insensitive), otherwise creates it. |
| `leaveRoom` | | |
| `ready` | `ready` (bool, default true) | |
| `chat` | `text` | Rate limited (5 per 5 s by default). |
| `start` | | Host only. Both players must be ready. |
| `endMatch` | | The duel's session closed. The room stops being `started` and both players have to ready up again. The mod sends it when the game closes the network session. |
| `relay` | `data` (object) | Forwarded to the other player as a `relay` message. Used for the DirectPlay session messages, see below. |

## Server → client

| type | fields |
|---|---|
| `welcome` | `id` (your client id), `name` (cleaned), `serverName`, `protocol` |
| `rooms` | `rooms`: `[{id, name, players, maxPlayers, started, compatible}]`. The reply to `listRooms`, and also sent to every client whenever a room is created, closed, joined, left, started or finished. |
| `roomState` | `room`: `{id, name, hostId, started, players: [{id, name, ready}]}`, or `null` when not in a room. Sent whenever the room changes. |
| `peerLeft` | `id` |
| `chat` | `from`, `name`, `text` |
| `start` | `hostId` |
| `relay` | `from`, `data` |
| `error` | `code`, `message` |

Error codes: `full`, `tooLarge`, `badJson`, `noHello`, `alreadyGreeted`, `protocol`, `unknownType`, `noRoom`, `roomFull`, `roomStarted`, `incompatible`, `notHost`, `notReady`, `slowDown`.

Rules:

- A room holds 2 players.
- A player can join only if their `fingerprint` matches the room creator's. The mod computes it from `data\bin\CARD_*.bin`, so both players need the same card mods.
- Anyone joining resets both players' ready state.
- When the host leaves, the other player becomes the host, the room stops being `started`, and the remaining player gets `peerLeft`.
- A room is deleted when its last player leaves.

Version history:

- 2: `endMatch`; `rooms` is pushed on every room change.
- 1: first version.

## Relay data (session layer, used by the mod)

These go inside `relay.data`. The server doesn't read them.

| op | fields | meaning |
|---|---|---|
| `host` | `session`, `name`, `instance`, `application` (GUID strings), `maxPlayers` | The game started hosting (advert). |
| `unhost` | | The host stopped hosting. |
| `enum` | | The game is searching; the host answers with `host`. |
| `connect` | `name` | The guest joins the advertised session. |
| `accept` / `reject` | `name` (accept) | The host's answer. |
| `info` | `name` | The player's name changed. |
| `close` | | The player left the session. |
