using System.Text.Json.Nodes;

namespace PoCEndpoint.Lobby
{
    /// <summary>
    /// Message helpers. The messages are described in src/Backend/PROTOCOL.md.
    /// </summary>
    internal static class Protocol
    {
        /// <summary>Bump when the messages change in a way older clients can't handle.</summary>
        public const int Version = 3;

        public static JsonObject Message(string type) => new() { ["type"] = type };

        public static JsonObject Error(string code, string text) => new()
        {
            ["type"] = "error",
            ["code"] = code,
            ["message"] = text,
        };

        public static string? GetString(JsonNode? node, string key) =>
            node?[key] is JsonValue value && value.TryGetValue(out string? text) ? text : null;

        public static int? GetInt(JsonNode? node, string key) =>
            node?[key] is JsonValue value && value.TryGetValue(out int number) ? number : null;

        public static bool? GetBool(JsonNode? node, string key) =>
            node?[key] is JsonValue value && value.TryGetValue(out bool flag) ? flag : null;

        /// <summary>Removes control characters, trims, and cuts to maxLength. Returns null when nothing is left.</summary>
        public static string? CleanText(string? text, int maxLength)
        {
            if (text is null) return null;
            var cleaned = new string(text.Where(c => !char.IsControl(c)).ToArray()).Trim();
            if (cleaned.Length > maxLength) cleaned = cleaned[..maxLength].TrimEnd();
            return cleaned.Length == 0 ? null : cleaned;
        }
    }

    /// <summary>
    /// The states a player's game can report with the "state" message.
    /// </summary>
    internal static class PlayerStates
    {
        public const string Idle = "idle";
        public const string Hosting = "hosting";
        public const string Searching = "searching";
        public const string CanJoin = "canJoin";
        public const string Playing = "playing";

        public static bool IsValid(string? state) =>
            state is Idle or Hosting or Searching or CanJoin or Playing;
    }
}
