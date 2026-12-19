using System.Net.WebSockets;
using System.Text;
using System.Text.Json.Nodes;
using System.Threading.Channels;

namespace PoCEndpoint.Lobby
{
    /// <summary>
    /// One connected game. Everything sent to it goes through a queue with a single writer,
    /// because a WebSocket allows only one send at a time.
    /// </summary>
    public sealed class LobbyClient
    {
        private readonly Channel<OutgoingMessage> _outbox;
        private readonly Queue<DateTime> _chatTimes = new();

        public LobbyClient(int id, WebSocket socket, string address, int queueLength)
        {
            Id = id;
            Socket = socket;
            Address = address;
            _outbox = Channel.CreateBounded<OutgoingMessage>(new BoundedChannelOptions(queueLength)
            {
                SingleReader = true,
                FullMode = BoundedChannelFullMode.Wait,
            });
        }

        public int Id { get; }
        public WebSocket Socket { get; }
        public string Address { get; }

        // The fields below are only touched while holding the LobbyService lock
        public bool Greeted { get; set; }
        public string Name { get; set; } = "";
        public string Fingerprint { get; set; } = "";
        public Room? Room { get; set; }
        /// <summary>What the player's game is doing, reported by the mod (see PlayerStates).</summary>
        public string State { get; set; } = PlayerStates.Idle;

        /// <summary>Hosting, or the host's game shows up in this player's Join list.</summary>
        public bool Ready => State == PlayerStates.Hosting || State == PlayerStates.CanJoin;

        /// <summary>Set when the queue overflowed; the connection is closed.</summary>
        public bool Overflowed { get; private set; }

        public bool Send(JsonNode message) =>
            Enqueue(new OutgoingMessage(Encoding.UTF8.GetBytes(message.ToJsonString()), WebSocketMessageType.Text));

        public bool SendBinary(byte[] data) =>
            Enqueue(new OutgoingMessage(data, WebSocketMessageType.Binary));

        private bool Enqueue(OutgoingMessage message)
        {
            if (_outbox.Writer.TryWrite(message)) return true;
            // A client that can't keep up would desync anyway: drop it
            Overflowed = true;
            _outbox.Writer.TryComplete();
            return false;
        }

        public void CompleteOutbox() => _outbox.Writer.TryComplete();

        public async Task RunSendLoopAsync(CancellationToken token)
        {
            try
            {
                await foreach (var message in _outbox.Reader.ReadAllAsync(token))
                {
                    if (Socket.State != WebSocketState.Open && Socket.State != WebSocketState.CloseReceived) break;
                    await Socket.SendAsync(new ArraySegment<byte>(message.Data), message.Type, true, token);
                }
            }
            catch (OperationCanceledException) { }
            catch (WebSocketException) { }
        }

        /// <summary>Sliding window rate limit for chat.</summary>
        public bool AllowChat(int maxMessages, TimeSpan window)
        {
            var now = DateTime.UtcNow;
            while (_chatTimes.Count > 0 && now - _chatTimes.Peek() > window) _chatTimes.Dequeue();
            if (_chatTimes.Count >= maxMessages) return false;
            _chatTimes.Enqueue(now);
            return true;
        }
    }

    public readonly record struct OutgoingMessage(byte[] Data, WebSocketMessageType Type);
}
