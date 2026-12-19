# PoC lobby protocol (version 3)

The game (PoCBrowser mod) connects to `ws://<server>:5062/ws` with a WebSocket.

- **Text frames** carry JSON objects with a `"type"` field (lobby messages).
- **Binary frames** carry raw duel data. The server forwards them unchanged to the other player in the sender's room. They are the game's own DirectPlay payloads.

`GET /` returns the server status and `GET /rooms` the room list, both as JSON. You can open them in a browser to check that the server works.

## Client → server

| type | fields | notes |
|---|---|---|
| `hello` | `protocol` (int), `name`, `fingerprint` | Must be the first message. A wrong protocol gets an `error` and the connection is closed. |
| `listRooms` | | Reply: `rooms`. |
| `createRoom` | `name` (optional) | Leaves the current room first. The creator owns the room (`hostId`). |
| `joinRoom` | `id` | |
| `joinOrCreate` | `name` | Joins the room with that name (case-insensitive), otherwise creates it. |
| `leaveRoom` | | |
| `state` | `state`: `idle`, `hosting`, `searching`, `canJoin` or `playing` | What the player's game is doing in its network duel menu. The mod sends it whenever it changes. See "Player states". |
| `chat` | `text` | Rate limited (5 per 5 s by default). |
| `relay` | `data` (object) | Forwarded to the other player as a `relay` message. Used for the DirectPlay session messages, see below. |

## Server → client

| type | fields |
|---|---|
| `welcome` | `id` (your client id), `name` (cleaned), `serverName`, `protocol` |
| `rooms` | `rooms`: `[{id, name, players, maxPlayers, started, compatible}]`. The reply to `listRooms`, and also sent to every client whenever a room is created, closed, joined, left, starts a duel or finishes one. |
| `roomState` | `room`: `{id, name, hostId, started, players: [{id, name, state, ready}]}`, or `null` when not in a room. Sent whenever the room changes. |
| `peerLeft` | `id` |
| `chat` | `from`, `name`, `text` |
| `relay` | `from`, `data` |
| `error` | `code`, `message` |

Error codes: `full`, `tooLarge`, `badJson`, `noHello`, `alreadyGreeted`, `protocol`, `unknownType`, `noRoom`, `roomFull`, `roomStarted`, `incompatible`, `badState`, `slowDown`.

Rules:

- A room holds 2 players.
- A player can join only if their `fingerprint` matches the room creator's. The mod computes it from `data\bin#\CARD_ID.bin`, `CARD_IntID.bin` and `CARD_Prop.bin`, so both players need the same card data (names and descriptions are left out, so different languages still match).
- A player who joins or leaves a room starts as `idle`.
- When the room's owner leaves, the other player becomes the owner, and the remaining player gets `peerLeft`.
- A room is deleted when its last player leaves.

## Player states

The duel itself is started from the game's own network duel menu: one player chooses Host, the other Join. The lobby only shows how far each game got.

| state | meaning | ready |
|---|---|---|
| `idle` | Not hosting or searching (not in the network menu, or in it without picking Host or Join). | no |
| `hosting` | The game is hosting and waiting for the other player. | yes |
| `searching` | The game is in the Join list, but the other player's game isn't listed. | no |
| `canJoin` | The game is in the Join list and the other player's game is listed: the player can join. | yes |
| `playing` | The two games are connected. | – |

- `ready` in `roomState` is derived by the server: `hosting` or `canJoin`.
- A room is `started` while any of its players is `playing`. Nobody can join a started room.

Version history:

- 3: `state` replaces `ready`, `start` and `endMatch`; ready and started are derived from the players' states.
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
