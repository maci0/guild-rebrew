# Game and binary reference

Addresses on this page refer to the reference `server.dll`. Verify community
findings against the exact game build before adopting names or types.
[Reference inputs](build.md#reference-inputs) · [Compiler evidence](general-knowledge.md)

## Subsystems

Shared sources under `src/Develop/DieGildeAddOn/` cover commands, game logic
and persistence. `src/Develop/Units/` contains engine and runtime interfaces.
The [naming guide](naming_conventions.md) owns module prefixes.
[Source layout](source-layout.md) owns placement.

## Server flow

`Init` starts `ServerMainThread` via `CreateThread` (the German server uses
`_beginthread`). The thread accepts clients, processes commands, sends queues,
handles timeouts and advances simulation. When a thread exists, `Exit` sets
the shutdown flag and waits for it to clear before terminating the thread and
closing its handle; the German server skips the terminate/close. All three are
in `src/Develop/DieGildeAddOnServer/server.c`, gated on `REBREW_SERVER` (which
the German target also defines). The English exports are `Init` at
`0x10009320` and `Exit` at `0x10009350` (`rebrew-project.toml`); the file
carries `SERVERDE` anchors for the German rows, not the English ones.

`lb_ExLobbyServerCommand` reads the integer at `msg + 0x10` (logging it as an
unsigned byte). See `src/Develop/DieGildeAddOn/command/lobbycommands.c`.

| Value | Call |
| --- | --- |
| 0 | `lb_ExPlayerlist` |
| 1 | `lb_ExPlayerReadyStatus` |
| 2 | `lb_ExPlayerHasJoined` |
| 3 | `lb_BroadcastStateChange` |
| 4 | `lb_ExPlayerRecordBroadcast` |
| 5 | `lb_HandleEntitySync` |
| 6 | `cm_RouteCommand` |

See [command naming](naming_conventions.md#function-naming) for the `cm_Chk*`
and `cm_Ex*` conventions.

## Network and persistence

The listen socket is nonblocking TCP. `FIONBIO` is `0x8004667e` and the listen
backlog is 5, both in `srv_CreateListenSocket(port)` in `server.c` (`srv_Init`
calls it with `srv_ListenPort`). UDP discovery is sent to `255.255.255.255`
(`htonl(0xFFFFFFFF)`) by `SendBroadcastPacket(port, buf)` in
`src/Develop/Units/net/broadcast.c`, fixed 0x6a-byte packets. Announcements
use `timeGetTime` and sync uses `GetTickCount`. The English lobby/transfer
loops sleep 30 ms (`Sleep(0x1e)` via `SRV_LOOP_SLEEP_MS`); the German server
sleeps 15 ms and, in the transfer loops, only every 16th pass. Host selection
scans player slots for flag `0x400`, in slot order.

The server reads `Config/Port` (default `0x1d6b`) and `General/GamePath` from
`game.ini` beside the host executable. `ServerMainThread` builds that path
with `GetModuleFileNameA(0, module_path, 0x104)`. Community networkfix settings
belong to that separate plugin. Its fixes for partial delivery and would-block
handling must not alter a faithful reconstruction.

`ls_LoadSavegameHeader` calls `ls_ReadVfsDataChecked` throughout. Both are in
`src/Develop/DieGildeAddOn/loadsave/loadsave.c` under stacked anchors:
`ls_ReadVfsDataChecked` is `SERVER 0x10012440` (also GOLDTL/GOLD/GOLDDETL/
SERVERDE rows on the same definition); `ls_LoadSavegameHeader` itself has no
`SERVER` anchor (only `SERVERDE 0x100111a0`, `GOLDTL 0x00521eb0`,
`GOLDDETL 0x0050b180`), and under `REBREW_SERVER` it allocates its preview
buffer with the literal `"ls:tmp"` label instead of the client label. The
client (non-server) build converts the buffer to `ls_SavePreviewPixels`.
Logging and allocation labels are native witnesses. Game-guide
behavior still needs separate confirmation.

## Assets and research links

The [community research index](community-research.md) records the public
edition fingerprints, asset and script references, patch test cases and
reviewed repository revisions. See its [related repositories](community-research.md#related-maci0-repositories)
for the standalone hook history, asset catalogue, GoldTL audio observations
and verified server and BGF anchors.

| Resource | Research use |
| --- | --- |
| [Edition database](https://github.com/europa1400-community/europa1400-database) | Build and version metadata |
| [Community wiki](https://europa1400-wiki.eulenet.io/s/wiki) | Release history, script syntax and historical Ghidra notes |
| [.NET tools](https://github.com/europa1400-community/Europa1400.Tools) | Asset structures and decoders |
| [Python tools](https://github.com/europa1400-community/europa1400-tools) | Asset conversion |
| [ImHex patterns](https://github.com/europa1400-community/europa1400-imhex) | Binary formats |
| [networkfix](https://github.com/maci0/europa1400-networkfix) | Separate runtime and network work |
| [Lua tools](https://github.com/maci0/europa1400-lua) | In-process analysis |
| [OpenMiles](https://github.com/maci0/openmiles) | Separate audio implementation |

The [archived write-up](goal-history.md#full-notebooks) under this filename
keeps older native paths, packet cases and surveys.
