using System.Buffers;
using System.Net.WebSockets;
using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;
using Microsoft.Extensions.Options;

namespace PoCEndpoint.Lobby
{
    /// <summary>
    /// Keeps track of the connected games and their rooms, and relays between the two players of a room.
    /// The server never looks inside the game data: it forwards it to the other player of the room.
    /// All state is guarded by one lock; sending only queues, so nothing slow happens under it.
    /// </summary>
    public sealed class LobbyService
    {
        private readonly object _lock = new();
        private readonly Dictionary<int, LobbyClient> _clients = new();
        private readonly Dictionary<int, Room> _rooms = new();
        private readonly LobbyOptions _options;
        private readonly ILogger<LobbyService> _logger;
        private int _nextClientId;
        private int _nextRoomId;

        public LobbyService(IOptions<LobbyOptions> options, ILogger<LobbyService> logger)
        {
            _options = options.Value;
            _logger = logger;
        }

        public object GetStatus()
        {
            lock (_lock)
            {
                return new
                {
                    server = _options.ServerName,
                    protocol = Protocol.Version,
                    clients = _clients.Count,
                    rooms = _rooms.Count,
                };
            }
        }

        public object GetRoomList()
        {
            lock (_lock)
            {
                return _rooms.Values.Select(r => new
                {
                    id = r.Id,
                    name = r.Name,
                    players = r.Members.Count,
                    maxPlayers = Room.MaxPlayers,
                    started = r.Started,
                }).ToArray();
            }
        }

        public async Task RunClientAsync(WebSocket socket, string address, CancellationToken aborted)
        {
            LobbyClient client;
            lock (_lock)
            {
                if (_clients.Count >= _options.MaxClients)
                {
                    client = new LobbyClient(0, socket, address, 1);
                    client.Send(Protocol.Error("full", "The server is full"));
                    client.CompleteOutbox();
                }
                else
                {
                    client = new LobbyClient(++_nextClientId, socket, address, _options.SendQueueLength);
                    _clients[client.Id] = client;
                }
            }

            using var stop = CancellationTokenSource.CreateLinkedTokenSource(aborted);
            var sendLoop = client.RunSendLoopAsync(stop.Token);
            if (client.Id == 0)
            {
                await sendLoop;
                await CloseQuietly(socket, WebSocketCloseStatus.PolicyViolation, "full");
                return;
            }

            _logger.LogInformation("Client {Id} connected from {Address}", client.Id, address);
            try
            {
                await ReceiveLoopAsync(client, stop.Token);
            }
            catch (OperationCanceledException) { }
            catch (WebSocketException) { }
            catch (Exception ex)
            {
                _logger.LogWarning(ex, "Client {Id} failed", client.Id);
            }
            finally
            {
                Disconnect(client);
                client.CompleteOutbox();
                // Let queued messages (like a final error) go out, but don't wait forever
                await Task.WhenAny(sendLoop, Task.Delay(TimeSpan.FromSeconds(2)));
                stop.Cancel();
                await CloseQuietly(socket, WebSocketCloseStatus.NormalClosure, "bye");
                _logger.LogInformation("Client {Id} disconnected", client.Id);
            }
        }

        private async Task ReceiveLoopAsync(LobbyClient client, CancellationToken token)
        {
            var buffer = new byte[8192];
            var message = new ArrayBufferWriter<byte>();

            while (client.Socket.State == WebSocketState.Open && !client.Overflowed)
            {
                message.Clear();
                WebSocketReceiveResult result;
                do
                {
                    result = await client.Socket.ReceiveAsync(new ArraySegment<byte>(buffer), token);
                    if (result.MessageType == WebSocketMessageType.Close) return;
                    if (message.WrittenCount + result.Count > _options.MaxMessageBytes)
                    {
                        client.Send(Protocol.Error("tooLarge", "Message too large"));
                        return;
                    }
                    message.Write(buffer.AsSpan(0, result.Count));
                }
                while (!result.EndOfMessage);

                if (result.MessageType == WebSocketMessageType.Binary)
                {
                    HandleData(client, message.WrittenSpan.ToArray());
                    continue;
                }

                JsonNode? json;
                try
                {
                    json = JsonNode.Parse(Encoding.UTF8.GetString(message.WrittenSpan));
                }
                catch (JsonException)
                {
                    client.Send(Protocol.Error("badJson", "Message is not valid JSON"));
                    continue;
                }
                if (json is not JsonObject obj)
                {
                    client.Send(Protocol.Error("badJson", "Message must be a JSON object"));
                    continue;
                }
                if (!HandleMessage(client, obj)) return;
            }
        }

        /// <summary>Returns false to drop the connection.</summary>
        private bool HandleMessage(LobbyClient client, JsonObject message)
        {
            var type = Protocol.GetString(message, "type");
            lock (_lock)
            {
                if (!client.Greeted && type != "hello")
                {
                    client.Send(Protocol.Error("noHello", "Send hello first"));
                    return false;
                }

                switch (type)
                {
                    case "hello": return Hello(client, message);
                    case "listRooms": ListRooms(client); break;
                    case "createRoom": CreateRoom(client, Protocol.GetString(message, "name")); break;
                    case "joinRoom": JoinRoom(client, Protocol.GetInt(message, "id")); break;
                    case "joinOrCreate": JoinOrCreate(client, Protocol.GetString(message, "name")); break;
                    case "leaveRoom": LeaveRoom(client); SendRoomState(client); break;
                    case "ready": SetReady(client, Protocol.GetBool(message, "ready") ?? true); break;
                    case "chat": Chat(client, Protocol.GetString(message, "text")); break;
                    case "start": Start(client); break;
                    case "endMatch": EndMatch(client); break;
                    case "relay": Relay(client, message["data"]); break;
                    default: client.Send(Protocol.Error("unknownType", $"Unknown message type '{type}'")); break;
                }
                return true;
            }
        }

        private bool Hello(LobbyClient client, JsonObject message)
        {
            if (client.Greeted)
            {
                client.Send(Protocol.Error("alreadyGreeted", "hello was already sent"));
                return true;
            }
            var protocol = Protocol.GetInt(message, "protocol");
            if (protocol != Protocol.Version)
            {
                client.Send(Protocol.Error("protocol", $"This server speaks protocol {Protocol.Version}, the mod speaks {protocol}. Update the mod or the server."));
                return false;
            }

            client.Greeted = true;
            client.Name = Protocol.CleanText(Protocol.GetString(message, "name"), _options.MaxNameLength) ?? $"Player {client.Id}";
            client.Fingerprint = Protocol.GetString(message, "fingerprint") ?? "";

            var welcome = Protocol.Message("welcome");
            welcome["id"] = client.Id;
            welcome["name"] = client.Name;
            welcome["serverName"] = _options.ServerName;
            welcome["protocol"] = Protocol.Version;
            client.Send(welcome);
            return true;
        }

        private void ListRooms(LobbyClient client)
        {
            var reply = Protocol.Message("rooms");
            reply["rooms"] = new JsonArray(_rooms.Values.Select(r => (JsonNode)r.ToSummary(client)).ToArray());
            client.Send(reply);
        }

        private void CreateRoom(LobbyClient client, string? name)
        {
            LeaveRoom(client);
            var room = new Room(++_nextRoomId, Protocol.CleanText(name, _options.MaxRoomNameLength) ?? $"{client.Name}'s room", client);
            _rooms[room.Id] = room;
            client.Room = room;
            client.Ready = false;
            _logger.LogInformation("Client {Id} created room {Room} '{Name}'", client.Id, room.Id, room.Name);
            BroadcastRoomState(room);
            BroadcastRooms();
        }

        private void JoinRoom(LobbyClient client, int? id)
        {
            if (id is null || !_rooms.TryGetValue(id.Value, out var room))
            {
                client.Send(Protocol.Error("noRoom", "That room doesn't exist"));
                return;
            }
            if (room == client.Room)
            {
                SendRoomState(client);
                return;
            }
            if (!CanJoin(client, room, out var error))
            {
                client.Send(error);
                return;
            }
            LeaveRoom(client);
            AddToRoom(client, room);
        }

        private void JoinOrCreate(LobbyClient client, string? name)
        {
            var cleaned = Protocol.CleanText(name, _options.MaxRoomNameLength);
            if (cleaned is not null)
            {
                var room = _rooms.Values.FirstOrDefault(r => string.Equals(r.Name, cleaned, StringComparison.OrdinalIgnoreCase));
                if (room is not null)
                {
                    if (room == client.Room)
                    {
                        SendRoomState(client);
                        return;
                    }
                    if (!CanJoin(client, room, out var error))
                    {
                        client.Send(error);
                        return;
                    }
                    LeaveRoom(client);
                    AddToRoom(client, room);
                    return;
                }
            }
            CreateRoom(client, cleaned);
        }

        private static bool CanJoin(LobbyClient client, Room room, out JsonObject error)
        {
            error = null!;
            if (room.IsFull) error = Protocol.Error("roomFull", "That room is full");
            else if (room.Started) error = Protocol.Error("roomStarted", "That room's duel already started");
            else if (room.Fingerprint != client.Fingerprint) error = Protocol.Error("incompatible", "Your card library is different from the host's (different mods or card data)");
            return error is null;
        }

        private void AddToRoom(LobbyClient client, Room room)
        {
            room.Members.Add(client);
            client.Room = room;
            client.Ready = false;
            // A new player resets everyone's ready state
            foreach (var member in room.Members) member.Ready = false;
            _logger.LogInformation("Client {Id} joined room {Room}", client.Id, room.Id);
            BroadcastRoomState(room);
            BroadcastRooms();
        }

        private void LeaveRoom(LobbyClient client)
        {
            var room = client.Room;
            if (room is null) return;

            room.Members.Remove(client);
            client.Room = null;
            client.Ready = false;

            if (room.Members.Count == 0)
            {
                _rooms.Remove(room.Id);
                _logger.LogInformation("Room {Room} closed", room.Id);
                BroadcastRooms();
                return;
            }

            if (room.HostId == client.Id) room.HostId = room.Members[0].Id;
            // The duel can't continue with one player
            room.Started = false;
            foreach (var member in room.Members)
            {
                member.Ready = false;
                var left = Protocol.Message("peerLeft");
                left["id"] = client.Id;
                member.Send(left);
            }
            BroadcastRoomState(room);
            BroadcastRooms();
        }

        private void SetReady(LobbyClient client, bool ready)
        {
            var room = client.Room;
            if (room is null)
            {
                client.Send(Protocol.Error("noRoom", "You're not in a room"));
                return;
            }
            if (room.Started) return;
            client.Ready = ready;
            BroadcastRoomState(room);
            BroadcastRooms();
        }

        private void Chat(LobbyClient client, string? text)
        {
            var room = client.Room;
            var cleaned = Protocol.CleanText(text, _options.MaxChatLength);
            if (room is null || cleaned is null) return;
            if (!client.AllowChat(_options.ChatMessagesPerWindow, TimeSpan.FromSeconds(_options.ChatWindowSeconds)))
            {
                client.Send(Protocol.Error("slowDown", "You're sending messages too fast"));
                return;
            }
            var chat = Protocol.Message("chat");
            chat["from"] = client.Id;
            chat["name"] = client.Name;
            chat["text"] = cleaned;
            foreach (var member in room.Members) member.Send(chat);
        }

        private void Start(LobbyClient client)
        {
            var room = client.Room;
            if (room is null)
            {
                client.Send(Protocol.Error("noRoom", "You're not in a room"));
                return;
            }
            if (room.HostId != client.Id)
            {
                client.Send(Protocol.Error("notHost", "Only the host can start the duel"));
                return;
            }
            if (!room.AllReady)
            {
                client.Send(Protocol.Error("notReady", "Both players must be ready"));
                return;
            }

            room.Started = true;
            _logger.LogInformation("Room {Room} started", room.Id);
            var start = Protocol.Message("start");
            start["hostId"] = room.HostId;
            foreach (var member in room.Members) member.Send(start);
            BroadcastRoomState(room);
        }

        private void Relay(LobbyClient client, JsonNode? data)
        {
            var room = client.Room;
            if (room is null || data is not JsonObject) return;
            var relay = Protocol.Message("relay");
            relay["from"] = client.Id;
            relay["data"] = data.DeepClone();
            foreach (var other in room.Others(client)) other.Send(relay);
        }

        private void HandleData(LobbyClient client, byte[] data)
        {
            lock (_lock)
            {
                if (!client.Greeted) return;
                var room = client.Room;
                if (room is null) return;
                foreach (var other in room.Others(client)) other.SendBinary(data);
            }
        }

        private void Disconnect(LobbyClient client)
        {
            lock (_lock)
            {
                LeaveRoom(client);
                _clients.Remove(client.Id);
            }
        }

        private void SendRoomState(LobbyClient client)
        {
            var state = Protocol.Message("roomState");
            state["room"] = client.Room?.ToJson();
            client.Send(state);
        }

        private void BroadcastRoomState(Room room)
        {
            foreach (var member in room.Members) SendRoomState(member);
        }

        private static async Task CloseQuietly(WebSocket socket, WebSocketCloseStatus status, string reason)
        {
            try
            {
                if (socket.State == WebSocketState.Open || socket.State == WebSocketState.CloseReceived)
                {
                    using var timeout = new CancellationTokenSource(TimeSpan.FromSeconds(2));
                    await socket.CloseAsync(status, reason, timeout.Token);
                }
            }
            catch { }
        }
        /// <summary>
        /// Either player's duel session closed: the room waits for both players to be ready again.
        /// </summary>
        private void EndMatch(LobbyClient client)
        {
            var room = client.Room;
            if (room is null || !room.Started) return;

            room.Started = false;
            foreach (var member in room.Members) member.Ready = false;
            _logger.LogInformation("Room {Room} finished its duel", room.Id);
            BroadcastRoomState(room);
            BroadcastRooms();
        }
        /// <summary>
        /// Sends the room list to everyone, so the browsers stay current without refreshing.
        /// Each client gets its own copy: "compatible" depends on its card library.
        /// </summary>
        private void BroadcastRooms()
        {
            foreach (var client in _clients.Values)
            {
                if (client.Greeted) ListRooms(client);
            }
        }
    }
}
