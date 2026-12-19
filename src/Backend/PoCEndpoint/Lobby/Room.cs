using System.Text.Json.Nodes;

namespace PoCEndpoint.Lobby
{
    /// <summary>
    /// A room for one duel. Only touched while holding the LobbyService lock.
    /// </summary>
    public sealed class Room
    {
        public const int MaxPlayers = 2;

        public Room(int id, string name, LobbyClient host)
        {
            Id = id;
            Name = name;
            // Everyone in the room must have the host's card library
            Fingerprint = host.Fingerprint;
            HostId = host.Id;
            Members.Add(host);
        }

        public int Id { get; }
        public string Name { get; }
        public string Fingerprint { get; }
        public int HostId { get; set; }
        /// <summary>The two games are connected (a player reported "playing").</summary>
        public bool Started => Members.Any(m => m.State == PlayerStates.Playing);
        public List<LobbyClient> Members { get; } = new();

        public bool IsFull => Members.Count >= MaxPlayers;

        public IEnumerable<LobbyClient> Others(LobbyClient client) => Members.Where(m => m != client);

        public JsonObject ToJson() => new()
        {
            ["id"] = Id,
            ["name"] = Name,
            ["hostId"] = HostId,
            ["started"] = Started,
            ["players"] = new JsonArray(Members.Select(m => (JsonNode)new JsonObject
            {
                ["id"] = m.Id,
                ["name"] = m.Name,
                ["state"] = m.State,
                ["ready"] = m.Ready,
            }).ToArray()),
        };

        public JsonObject ToSummary(LobbyClient viewer) => new()
        {
            ["id"] = Id,
            ["name"] = Name,
            ["players"] = Members.Count,
            ["maxPlayers"] = MaxPlayers,
            ["started"] = Started,
            ["compatible"] = Fingerprint == viewer.Fingerprint,
        };
    }
}
