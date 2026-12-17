# server: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

21 machines, 126 states, 234 transitions. 2 of 2 source files ruled on.

## Hierarchy

- [The game server from start to exit](game-server.md) (lifecycle, level 0, 7 states)
  - [Game server overview](server-overview.md) (dispatcher, level 1, 4 states)
    - [Server connection slot flag word](server-connection-slot.md) (lifecycle, level 2, 11 states)
      - [Server overflow connection slot](server-overflow-slot.md) (lifecycle, level 3, 2 states)
      - [Server packet receive framing](server-recv-framing.md) (fsm, level 3, 5 states)
      - [Server packet send framing](server-send-framing.md) (fsm, level 3, 6 states)
      - [srv_LoadBuf packet routing](server-packet-dispatch.md) (dispatcher, level 3, 3 states)
      - [Server connection idle deadline](server-connection-timeout.md) (fsm, level 4, 3 states)
      - [Server incoming command queue of a slot](server-incoming-queue.md) (fsm, level 4, 2 states)
      - [Server outgoing command queue of a slot](server-outgoing-queue.md) (fsm, level 4, 2 states)
    - [Server thread lifecycle (Init, Exit)](server-thread-lifecycle.md) (lifecycle, level 2, 6 states)
    - [ServerMainThread phases](server-main-thread-phases.md) (sequence, level 2, 16 states)
      - [Host selection](server-host-selection.md) (fsm, level 3, 5 states)
      - [Savegame relay to one client](server-save-relay.md) (protocol, level 3, 4 states)
        - [Transfer loop sleep throttle (German server)](server-transfer-sleep-throttle.md) (fsm, level 4, 2 states)
      - [Savegame upload from the host](server-save-upload.md) (protocol, level 3, 5 states)
      - [Server game loop pass (sync and clock)](server-game-loop-tick.md) (fsm, level 3, 8 states)
      - [Server lobby loop pass](server-lobby-loop.md) (fsm, level 3, 10 states)
        - [srv_AcceptConnections](server-accept-connection.md) (sequence, level 3, 7 states)
        - [Lobby announce timer](server-lobby-announce-timer.md) (fsm, level 4, 2 states)
      - [srv_Init and listen socket setup](server-startup-init.md) (sequence, level 3, 16 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Game server overview](server-overview.md) | dispatcher | 1 | 4 | 6 | source | The game server as it runs in its own thread: the start and stop of the thread, its phases and the state of each client connection. |
| [Host selection](server-host-selection.md) | fsm | 3 | 5 | 7 | source | Which connection is the host. Flag 0x400 is given to the connection accepted into slot index 0. If the host asks to leave during the lobby the server ends. After the lobby the first slot with 0x400 gets flag 8 and uploads the savegame. |
| [Lobby announce timer](server-lobby-announce-timer.md) | fsm | 4 | 2 | 4 | source | Decides when the lobby loop broadcasts the session record. A broadcast goes out when more than 3000 ms passed since the last one, and once more in the pass that completes the lobby. |
| [Savegame relay to one client](server-save-relay.md) | protocol | 3 | 4 | 8 | source | For each slot with flag 4 the server sends the uploaded savegame: one command 8 with the total size, then one command 9 with 0x80 bytes per loop pass. The slot's offset in srv_DownloadState.slots tracks the progress. Flag 4 is cleared when the offset reaches the total size. |
| [Savegame upload from the host](server-save-upload.md) | protocol | 3 | 5 | 11 | source | The host slot (flag 8) sends the savegame to the server. Command 8 announces the size, each command 9 carries 0x80 bytes. When the received count reaches the size, flag 8 is cleared and the receive loop of ServerMainThread ends. |
| [Server connection idle deadline](server-connection-timeout.md) | fsm | 4 | 3 | 7 | source | Each slot holds a tick deadline 300000 ms (0x493e0) in the future. Received body data and sent data move it forward. When a recv or send returns 0 after the deadline, the connection is closed. The sockets are non blocking, so a client that is merely idle gets WSAEWOULDBLOCK and is never closed here; recv returns 0 only after the client closed its side. |
| [Server connection slot flag word](server-connection-slot.md) | lifecycle | 2 | 11 | 23 | source | Life of one client connection slot on the server, expressed by the flag dword at the start of the slot. The server thread and the lobby and system message handlers set and clear the bits. Each phase of ServerMainThread waits on one of them. |
| [Server game loop pass (sync and clock)](server-game-loop-tick.md) | fsm | 3 | 8 | 19 | source | One pass of the server game loop. It forwards held sync commands once every connected slot has one, starts the clock when every slot reported ready, advances the game clock by one minute per tick interval, sends the clock to all clients, ends the round at hour 23 and then moves network data and executes queued commands. |
| [Server incoming command queue of a slot](server-incoming-queue.md) | fsm | 4 | 2 | 5 | source | Each slot owns 0x2000 incoming command nodes. srv_QueueCommandForProcessing appends a received command. cm_ProcessCommandQueue unlinks a node before it calls the handler and puts it back on the free list. |
| [Server lobby loop pass](server-lobby-loop.md) | fsm | 3 | 10 | 13 | source | One pass of the lobby loop in ServerMainThread. It counts connected slots, accepts a new connection, tests whether all players are ready, broadcasts the session record, moves network data and closes slots that asked to leave. The loop ends when the slot count equals srv_MaxPlayers and every connected slot has flag 0x800. |
| [Server outgoing command queue of a slot](server-outgoing-queue.md) | fsm | 4 | 2 | 6 | source | Each slot owns 0x2000 outgoing command nodes of 0x99 bytes. srv_PutConnSCommand takes a node from the free list and appends it to the queue. ProcessSendData copies the head into the send buffer when the buffer is idle and returns the node to the free list. |
| [Server overflow connection slot](server-overflow-slot.md) | lifecycle | 3 | 2 | 4 | source | The ninth slot takes a connection when all 8 player slots are used. Its first complete packet is answered with a type 2 command and the connection is closed. |
| [Server packet receive framing](server-recv-framing.md) | fsm | 3 | 5 | 15 | source | Reassembles one command packet per connection from a non blocking socket. The first 3 bytes (type byte and 16 bit total length) are read first, then the rest. A complete packet sets flag 0x80 and stops further reads until srv_LoadBuf has handled it. |
| [Server packet send framing](server-send-framing.md) | fsm | 3 | 6 | 12 | source | Sends one outgoing command at a time from the slot's send buffer. ProcessSendData first continues a partly sent packet, then moves queued commands into the buffer while the buffer is idle (flag 0x100). |
| [Server thread lifecycle (Init, Exit)](server-thread-lifecycle.md) | lifecycle | 2 | 6 | 8 | source | Creation and shutdown of the server thread in server.dll. Init starts ServerMainThread and keeps the handle. Exit raises srv_ShutdownRequested, waits until the thread clears it, then terminates the thread and closes the handle. |
| [ServerMainThread phases](server-main-thread-phases.md) | sequence | 2 | 16 | 27 | source | The phases of the dedicated server thread: read configuration, open the listen socket, run the lobby, pick the host, receive the host's savegame, relay it to every connected client, the host included, wait for player allocation, then run the game loop. Each phase is a polling loop that ends when its slot flag condition holds. |
| [srv_AcceptConnections](server-accept-connection.md) | sequence | 3 | 7 | 10 | source | Accepts at most one pending TCP connection per call and prepares a connection slot. The first slot with a zero flag word is used. When all 8 are taken the ninth (overflow) slot is used if it is free. |
| [srv_Init and listen socket setup](server-startup-init.md) | sequence | 3 | 16 | 22 | source | Server start up: thread priority, log and allocator, game files, world reset, then the non blocking TCP listen socket. Each step either continues or jumps to a failure exit. |
| [srv_LoadBuf packet routing](server-packet-dispatch.md) | dispatcher | 3 | 3 | 13 | source | Routes each complete packet of a slot by the slot's flag bits. The bits are tested in a fixed order: hello expected, lobby mode, upload, needs savegame, awaits allocation, then the default arm that queues the command for the game. |
| [The game server from start to exit](game-server.md) | lifecycle | 0 | 7 | 8 | source | What the server does in a network game: it opens its port, collects players in the lobby, takes the savegame from the host, hands it to the other players and then runs the shared world until it is stopped. |
| [Transfer loop sleep throttle (German server)](server-transfer-sleep-throttle.md) | fsm | 4 | 2 | 6 | source | In server_de.dll the receive, send and allocation loops call Sleep(15) only when a pass counter is a multiple of 16. The English server.dll sleeps 30 ms on every pass and has no counter. |
