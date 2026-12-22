# network: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

9 machines, 41 states, 95 transitions. 14 of 14 source files ruled on.

## Hierarchy

- [Network overview](network-overview.md) (dispatcher, level 1, 5 states)
  - [Client TCP connection to the server](net-client-connection.md) (lifecycle, level 2, 3 states)
    - [Client command receive (nt_Recv)](net-client-recv.md) (fsm, level 3, 6 states)
    - [Client command send (nt_FlushSend)](net-client-send.md) (fsm, level 3, 3 states)
    - [nt_ConnectTcp connect sequence](net-connect-tcp.md) (sequence, level 3, 9 states)
    - [Client packet statistics counters](net-packet-stats.md) (fsm, level 4, 2 states)
  - [Client UDP broadcast socket](net-broadcast-socket.md) (lifecycle, level 2, 2 states)
  - [LAN server discovery](net-server-discovery.md) (protocol, level 2, 6 states)
  - [Server download state (DOWNLOAD_STATE)](net-download-state.md) (lifecycle, level 2, 5 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Client command receive (nt_Recv)](net-client-recv.md) | fsm | 3 | 6 | 18 | native | Reads one command from the server into the buffer the command layer provides. The first 3 bytes give type and total length, then the rest is read. A complete command is checked against the expected sequence number, counted in the statistics and handed over by clearing nt_RecvBuffer. |
| [Client command send (nt_FlushSend)](net-client-send.md) | fsm | 3 | 3 | 6 | source | Sends the command that nt_SendBuffer points to. A partial send keeps the buffer and the offset, a complete send counts the command and clears nt_SendBuffer so that the command layer can hand over the next one. |
| [Client packet statistics counters](net-packet-stats.md) | fsm | 4 | 2 | 6 | source | Per command type counters of received and sent packets and bytes. They are cleared when a connection attempt starts and again at every round start, and updated for each complete command. main_RundenBeginn formats them with nt_FormatPacketStats just before clearing them, so each set covers one round. |
| [Client TCP connection to the server](net-client-connection.md) | lifecycle | 2 | 3 | 11 | native | The game client's single TCP connection to the game server. nt_ConnectTcp opens it at game start, nt_Recv and nt_FlushSend close it on a socket error or when the server closes, and nt_CloseClientConnection closes it at shutdown. The command layer tests nt_ClientSocket and nt_ConnectionClosed to tell single player, connected and lost. |
| [Client UDP broadcast socket](net-broadcast-socket.md) | lifecycle | 2 | 2 | 7 | source | A UDP socket the client opens once when it hosts a network session. The game uses it to broadcast leaderboard records on port 0x3039 (12345). It is closed at game shutdown. |
| [LAN server discovery](net-server-discovery.md) | protocol | 2 | 6 | 14 | source | How a client finds servers on the local network. A server in its lobby broadcasts a 0x6a byte session record to UDP port 0x3039 every 3 seconds. The server browser listens on that port for 3000 ms, keeps one entry per sender address and stops early when its list of 8 is full. |
| [Network overview](network-overview.md) | dispatcher | 1 | 5 | 8 | source | Connections between client and server, the search for servers on the local network and the buffer that moves the savegame. |
| [nt_ConnectTcp connect sequence](net-connect-tcp.md) | sequence | 3 | 9 | 14 | source | Opens the non blocking TCP socket to the server: reset state, start winsock, create the socket, set five options, resolve the host, start the connect and wait for it with up to 16 select calls of 500 ms. |
| [Server download state (DOWNLOAD_STATE)](net-download-state.md) | lifecycle | 2 | 5 | 11 | source | The server's buffer for the savegame that travels from the host through the server to the other clients. srv_LoadBuf fills it from the host's upload, srv_RecvGame parses it, the send loop of ServerMainThread reads it for each client and then frees it. |
