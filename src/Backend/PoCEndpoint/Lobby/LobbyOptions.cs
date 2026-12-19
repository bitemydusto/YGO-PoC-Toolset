namespace PoCEndpoint.Lobby
{
    /// <summary>
    /// The "Lobby" section of appsettings.json.
    /// </summary>
    public sealed class LobbyOptions
    {
        public const string Section = "Lobby";

        /// <summary>Shown to the players when they connect.</summary>
        public string ServerName { get; set; } = "PoC Lobby";

        public int MaxClients { get; set; } = 500;

        /// <summary>Largest message (text or game data) a client may send.</summary>
        public int MaxMessageBytes { get; set; } = 64 * 1024;

        /// <summary>Messages waiting to be sent to one client before it is considered too slow and dropped.</summary>
        public int SendQueueLength { get; set; } = 1024;

        public int MaxNameLength { get; set; } = 24;
        public int MaxRoomNameLength { get; set; } = 32;
        public int MaxChatLength { get; set; } = 300;

        /// <summary>Chat rate limit: at most ChatMessagesPerWindow messages every ChatWindowSeconds.</summary>
        public int ChatMessagesPerWindow { get; set; } = 5;
        public int ChatWindowSeconds { get; set; } = 5;

        /// <summary>WebSocket ping interval, keeps connections alive through proxies and detects dead clients.</summary>
        public int KeepAliveSeconds { get; set; } = 20;
    }
}
