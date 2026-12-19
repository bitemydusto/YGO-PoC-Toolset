using Microsoft.Extensions.Options;
using PoCEndpoint.Lobby;

namespace PoCEndpoint
{
    public class Program
    {
        public static void Main(string[] args)
        {
            var builder = WebApplication.CreateBuilder(args);
            builder.Services.Configure<LobbyOptions>(builder.Configuration.GetSection(LobbyOptions.Section));
            builder.Services.AddSingleton<LobbyService>();

            var app = builder.Build();
            var options = app.Services.GetRequiredService<IOptions<LobbyOptions>>().Value;

            app.UseWebSockets(new WebSocketOptions
            {
                KeepAliveInterval = TimeSpan.FromSeconds(options.KeepAliveSeconds),
            });

            // Status and room list, readable in a browser
            app.MapGet("/", (LobbyService lobby) => Results.Json(lobby.GetStatus()));
            app.MapGet("/rooms", (LobbyService lobby) => Results.Json(lobby.GetRoomList()));

            // The game clients (PoCBrowser mod) connect here
            app.Map("/ws", async (HttpContext context, LobbyService lobby) =>
            {
                if (!context.WebSockets.IsWebSocketRequest)
                {
                    context.Response.StatusCode = StatusCodes.Status400BadRequest;
                    await context.Response.WriteAsync("WebSocket connections only");
                    return;
                }

                using var socket = await context.WebSockets.AcceptWebSocketAsync();
                var address = context.Connection.RemoteIpAddress?.ToString() ?? "unknown";
                await lobby.RunClientAsync(socket, address, context.RequestAborted);
            });

            app.Run();
        }
    }
}
