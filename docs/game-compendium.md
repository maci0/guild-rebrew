# Game and binary reference

VAs refer to `server.dll`. [Hashes](build.md#reference-inputs), [toolchains](general-knowledge.md). Shared: `src/Develop/DieGildeAddOn/` (commands, game, persistence), `src/Develop/Units/` (engine/runtime); [naming](naming_conventions.md), [layout](source-layout.md).

## Server flow

`src/Develop/DieGildeAddOnServer/server.c` (`REBREW_SERVER`, defined for both servers; EN exports `Init` `0x10009320`, `Exit` `0x10009350` in `rebrew-project.toml`; file holds `SERVERDE` anchors only): `Init` spawns `ServerMainThread` (`CreateThread` EN, `_beginthread` DE) (accepts, commands, queues, timeouts, sim); `Exit` sets shutdown flag, waits for clear (EN also terminates/closes handle; DE skips).

`lb_ExLobbyServerCommand` (`command/lobbycommands.c`) dispatches `*(int *)(msg + 0x10)` (logged `unsigned char`): `0` `lb_ExPlayerlist`, `1` `lb_ExPlayerReadyStatus`, `2` `lb_ExPlayerHasJoined`, `3` `lb_BroadcastStateChange`, `4` `lb_ExPlayerRecordBroadcast`, `5` `lb_HandleEntitySync`, `6` `cm_RouteCommand`. `cm_Chk*`/`cm_Ex*`: [naming](naming_conventions.md#function-naming).

## Network and persistence

- `srv_CreateListenSocket(port)` (`server.c`, called by `srv_Init` with `srv_ListenPort`): nonblocking TCP (`FIONBIO` `0x8004667e`, backlog 5). UDP: `SendBroadcastPacket` (`Units/net/broadcast.c`; [frames](network-protocol.md)). Timers: `timeGetTime` (announcements), `GetTickCount` (sync). Loop sleep: EN 30 ms (`Sleep(0x1e)`, `SRV_LOOP_SLEEP_MS`), DE 15 ms (every 16th transfer pass). Host: first slot with flag `0x400`.
- Reads `game.ini` beside host EXE (`GetModuleFileNameA(0, module_path, 0x104)`): `Config/Port`, `General/GamePath`. `networkfix` partial-delivery/would-block fixes never belong in reconstruction.
- `ls_LoadHeader` (`SERVER 0x10012470`, `SERVERDE 0x100111a0`, `GOLD 0x0051cf10`, `GOLDDE 0x0051cee0`, `GOLDTL 0x00521eb0`, `GOLDDETL 0x0050b180`) calls `ls_memread` (`SERVER 0x10012440` + client/DE anchors) in `loadsave/loadsave.c`; server labels the preview buffer `"ls:tmp"`, clients convert it to `ls_SavePreviewPixels`. Such labels are native evidence; game-guide behavior needs separate confirmation.

## Research links

[Community research](community-research.md) (verify claims against exact builds), [maci0 repos](community-research.md#related-maci0-repositories).
