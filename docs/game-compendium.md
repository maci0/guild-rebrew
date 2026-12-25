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

`Init` starts `ServerMainThread` (`CreateThread` EN; `_beginthread` DE), which accepts clients, processes commands, sends queues, handles timeouts, and advances simulation. `Exit` sets the shutdown flag and waits for clear before terminating/closing the thread handle (DE skips terminate/close). All three live in `src/Develop/DieGildeAddOnServer/server.c` under `REBREW_SERVER` (defined for both servers; English exports `Init` `0x10009320`, `Exit` `0x10009350` in `rebrew-project.toml`; file carries `SERVERDE` anchors only).

`lb_ExLobbyServerCommand` (`src/Develop/DieGildeAddOn/command/lobbycommands.c`) dispatches `*(int *)(msg + 0x10)` (logged as `unsigned char`):

| Value | Call |
| --- | --- |
| 0 | `lb_ExPlayerlist` |
| 1 | `lb_ExPlayerReadyStatus` |
| 2 | `lb_ExPlayerHasJoined` |
| 3 | `lb_BroadcastStateChange` |
| 4 | `lb_ExPlayerRecordBroadcast` |
| 5 | `lb_HandleEntitySync` |
| 6 | `cm_RouteCommand` |

See [command naming](naming_conventions.md#function-naming) for `cm_Chk*`/`cm_Ex*`.

## Network and persistence

Nonblocking TCP listen socket (`FIONBIO` `0x8004667e`, backlog 5) in `srv_CreateListenSocket(port)` (`server.c`, called by `srv_Init` with `srv_ListenPort`). UDP discovery broadcasts fixed `0x6a`-byte packets to `255.255.255.255` (`SendBroadcastPacket` in `src/Develop/Units/net/broadcast.c`). Announcements use `timeGetTime`; sync uses `GetTickCount`. Loop sleep: EN 30 ms (`Sleep(0x1e)`, `SRV_LOOP_SLEEP_MS`); DE 15 ms (every 16th pass in transfer loops). Host selection scans player slots in order for flag `0x400`.

Reads `Config/Port` (default `0x1d6b`) and `General/GamePath` from `game.ini` beside the host executable (`GetModuleFileNameA(0, module_path, 0x104)` in `ServerMainThread`). Community `networkfix` partial-delivery/would-block fixes belong to that plugin, never to faithful reconstruction.

`ls_LoadSavegameHeader` (`SERVERDE 0x100111a0`, `GOLDTL 0x00521eb0`, `GOLDDETL 0x0050b180`; no `SERVER` anchor) calls `ls_ReadVfsDataChecked` (`SERVER 0x10012440` + client/DE anchors) in `src/Develop/DieGildeAddOn/loadsave/loadsave.c`. Under `REBREW_SERVER`, preview buffer uses allocation label `"ls:tmp"`; clients convert it to `ls_SavePreviewPixels`. Logging/allocation labels are native witnesses; game-guide behavior needs separate confirmation.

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
