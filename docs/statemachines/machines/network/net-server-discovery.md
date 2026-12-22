# LAN server discovery

Generated from [`data/network/net-server-discovery.json`](../../data/network/net-server-discovery.json). Do not edit.

[Atlas](../../README.md) / [network](README.md) / [All systems of the game](../app/game-systems.md) / [Network overview](network-overview.md)

How a client finds servers on the local network. A server in its lobby broadcasts a 0x6a byte session record to UDP port 0x3039 every 3 seconds. The server browser listens on that port for 3000 ms, keeps one entry per sender address and stops early when its list of 8 is full.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/net-server-discovery)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 6 | 14 | `hostCount (local), timeGetTime() - startTick` |

Reviewed: a second reader compared every transition with the code.

![LAN server discovery](../../svg/network/net-server-discovery.svg)

```mermaid
stateDiagram-v2
    state "Not listening" as s0
    state "Open listen socket" as s1
    state "Listening" as s2
    state "List full?" as s3
    state "Scan finished" as s4
    state "Scan failed" as s5
    [*] --> s0
    s0 --> s5: call [max ≤ 0]
    s0 --> s1: call
    s1 --> s5: [!setup_ok]
    s1 --> s2
    s2 --> s2: poll [size ≥ 0 && size ＜ 6]
    s2 --> s2: poll [word4 != 0x6a]
    s2 --> s2: poll [word2 != 1 && word2 != 4]
    s2 --> s2: poll [word0 != 1]
    s2 --> s2: poll [known_sender]
    s2 --> s3: poll [word2 == 1]
    s2 --> s3: poll
    s3 --> s4: [hosts ≥ max]
    s3 --> s2
    s2 --> s4: timeout
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not listening |  | initial | The browser is not scanning. The player sees the list from the last scan. |  |
| Open listen socket |  | choice | The host list is cleared and a non blocking UDP socket is bound to the discovery port. |  |
| Listening |  | normal | The browser shows its scan message while announcements are collected. The loop polls without sleeping. |  |
| List full? |  | choice | The scan ends early when every list entry is used. |  |
| Scan finished |  | final | The socket is closed and the number of servers found is returned to the browser. |  |
| Scan failed |  | final | The scan could not start and the browser gets a negative count. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not listening | call | `max <= 0` | Scan failed | The caller gave no room for results. | `ret = -2` |  | `nt_ListenForServerAnnouncements.c:56` |
| 1 | Not listening | call |  | Open listen socket | A new scan starts with an empty list. | `hosts = 0` |  | `nt_ListenForServerAnnouncements.c:59` |
| 2 | Open listen socket | automatic | `!setup_ok` | Scan failed | The discovery port could not be opened, for example because another program on the machine holds it. | `ret = -1` | `WSACleanup` | `nt_ListenForServerAnnouncements.c:102` |
| 3 | Open listen socket | automatic |  | Listening | The client now hears server broadcasts. |  | `WSAStartup` `socket` `bind` `ioctlsocket` | `nt_ListenForServerAnnouncements.c:123` |
| 4 | Listening | poll | `size >= 0 && size < 6` | Listening | A datagram too short to hold the three header words is ignored. |  |  | `nt_ListenForServerAnnouncements.c:126` |
| 5 | Listening | poll | `word4 != 0x6a` | Listening | The record does not have the session record size, so it is not a server announcement. |  |  | `nt_ListenForServerAnnouncements.c:129` |
| 6 | Listening | poll | `word2 != 1 && word2 != 4` | Listening | Only record types 1 and 4 describe a joinable session. Type 3 is the leaderboard broadcast, for example. |  |  | `nt_ListenForServerAnnouncements.c:132` |
| 7 | Listening | poll | `word0 != 1` | Listening | The first word is not the expected marker 1. |  |  | `nt_ListenForServerAnnouncements.c:135` |
| 8 | Listening | poll | `known_sender` | Listening | This server is already listed. Each address appears once. |  |  | `nt_ListenForServerAnnouncements.c:138` |
| 9 | Listening | poll | `word2 == 1` | List full? | A server with a short record is added: its address text and the first 0x2a bytes of the record. | `hosts++`<br>`entry_size = 0x3f` |  | `nt_ListenForServerAnnouncements.c:144` |
| 10 | Listening | poll |  | List full? | A server with a long record is added: its address text and all 0x6a bytes of the record. | `hosts++`<br>`entry_size = 0x7f` |  | `nt_ListenForServerAnnouncements.c:149` |
| 11 | List full? | automatic | `hosts >= max` | Scan finished | The list is full, so the scan stops before the time is up. | `ret = hosts` | `closesocket` `WSACleanup` | `nt_ListenForServerAnnouncements.c:124` |
| 12 | List full? | automatic |  | Listening | There is room for more servers. |  |  | `nt_ListenForServerAnnouncements.c:124` |
| 13 | Listening | timeout |  | Scan finished | The scan time is over and the browser shows what was found. | `ret = hosts` | `closesocket` `WSACleanup` | `nt_ListenForServerAnnouncements.c:124` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | nt_ListenForServerAnnouncements(0x3039, 3000, hosts, 8) | The server browser refreshes its list (d2_ShowServerBrowser.c:189). |
| `poll` | recvfrom returns | One pass of the listen loop. |
| `timeout` | 3000 ms passed | timeGetTime() - startTick reached the timeout. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `max` | input | int | 8 | 0..8 | Size of the caller's host list. The browser passes 8. |
| `setup_ok` | input | bool | 1 |  | WSAStartup, socket, bind and ioctlsocket (FIONBIO) all succeeded. |
| `size` | input | int | 106 | -1..256 | Result of recvfrom. -1 means no datagram was waiting. |
| `word0` | input | int | 1 |  | Word at offset 0 of the buffer. Must be 1. |
| `word2` | input | int | 4 | 1 = short record, 4 = long record | Word at offset 2: the record type. |
| `word4` | input | int | 106 |  | Word at offset 4: the record size. Must be 0x6a. |
| `known_sender` | input | bool | 0 |  | The sender address is already in the list. |
| `hosts` | output | int | 0 |  | hostCount: servers found so far in this scan. |
| `entry_size` | output | int | 0 | 0 = none, 0x3f = short record, 0x7f = long record | The size field stored with the last entry. |
| `ret` | output | int | 0 | -2 = max is 0 or less, -1 = socket setup failed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `nt_ListenForServerAnnouncements` | C source | RELOC | GOLDTL `0x00402370` | [`nt_ListenForServerAnnouncements.c`](../../../../src/Develop/Units/net/nt_ListenForServerAnnouncements.c) |
| `ServerMainThread` | C source | EXACT | SERVER `0x100093a0` | [`server.c`](../../../../src/Develop/DieGildeAddOnServer/server.c) |
| `SendBroadcastPacket` | C source | EXACT | SERVER `0x10001130` | [`broadcast.c`](../../../../src/Develop/Units/net/broadcast.c) |

## Notes

- The length test casts the recvfrom result to unsigned (nt_ListenForServerAnnouncements.c:126). A result of -1 (no datagram on the non blocking socket) is therefore not below 6 and the buffer is examined again with its previous contents. Before the first datagram these are uninitialized stack bytes. After one, the duplicate address test stops a second entry.
- On the failure paths after socket() the socket is not closed, only WSACleanup runs (nt_ListenForServerAnnouncements.c:115).
- Server side: ServerMainThread writes the connected player count into byte 0x27 of the record and calls SendBroadcastPacket(0x3039, record) when more than 3000 ms passed (server.c:340). See server-lobby-announce-timer. The record is the one the host game passed to Init. Its type word 1 or 4 also selects where the server reads the player limit (server.c:287).
- The stored values 0x3f and 0x7f mark the kind of session, not a size: 0x3f for a record with type word 1 (a new game, 0x2a bytes kept) and 0x7f for type word 4 (a loaded network save, all 0x6a bytes kept). The host side uses the same values: d2_HostNetworkGame.c:59 and d2_StartLocalSessionSetup.c:53 publish 0x3f, ls_LoadNetworkSaveHeader.c:85 publishes 0x7f. The server browser d2_ShowServerBrowser (GOLDTL 0x00539930, SIZE_MISMATCH; native 0x00539ad1-0x00539af3) lists only 0x3f entries when a new game is joined and only 0x7f entries when a saved game is loaded, disables a 0x3f entry whose byte at +0x36 is not above the byte at +0x37 (0x00539c7f), and after choosing a 0x7f entry copies the text at +0x16 of the entry into d2_SelectedPlayerName (0x00539e2d).
- GOLD (0x00401ea0) and GOLDDETL (0x00401ce0) build the same body, status RELOC.
