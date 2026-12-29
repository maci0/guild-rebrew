# Game and binary reference

VAs below refer to `server.dll`. Verify community claims against exact builds ([hashes](build.md#reference-inputs), [toolchains](general-knowledge.md)). Shared sources: `src/Develop/DieGildeAddOn/` (commands, game, persistence), `src/Develop/Units/` (engine/runtime); see [naming](naming_conventions.md) & [layout](source-layout.md).

## Server flow

`src/Develop/DieGildeAddOnServer/server.c` (`REBREW_SERVER`; EN exports `Init` `0x10009320`, `Exit` `0x10009350` in `rebrew-project.toml`; file holds `SERVERDE` anchors only): `Init` spawns `ServerMainThread` (`CreateThread` EN, `_beginthread` DE) for accepts, commands, queues, timeouts, and sim; `Exit` sets shutdown flag and waits (EN also terminates/closes handle; DE skips).

`lb_ExLobbyServerCommand` (`command/lobbycommands.c`) dispatches `*(int *)(msg + 0x10)` (logged `unsigned char`): `0` `lb_ExPlayerlist`, `1` `lb_ExPlayerReadyStatus`, `2` `lb_ExPlayerHasJoined`, `3` `lb_BroadcastStateChange`, `4` `lb_ExPlayerRecordBroadcast`, `5` `lb_HandleEntitySync`, `6` `cm_RouteCommand`. Command naming: [naming_conventions.md](naming_conventions.md#function-naming).

## Network and persistence

- `srv_CreateListenSocket(port)` (`server.c`, called by `srv_Init` with `srv_ListenPort`): nonblocking TCP (`FIONBIO` `0x8004667e`, backlog 5). UDP discovery: `0x6a`B packets to `255.255.255.255` (`SendBroadcastPacket`, `Units/net/broadcast.c`). Timers: `timeGetTime` (announcements), `GetTickCount` (sync). Loop sleep: EN 30 ms (`Sleep(0x1e)`, `SRV_LOOP_SLEEP_MS`), DE 15 ms (every 16th transfer pass). Host = first slot with flag `0x400`.
- Reads `game.ini` beside host EXE (`GetModuleFileNameA(0, module_path, 0x104)`): `Config/Port` (default `0x1d6b`), `General/GamePath`. Community `networkfix` partial-read/would-block fixes are plugin-only, never reconstruction.
- `ls_LoadHeader` (`SERVER 0x10012470`, `SERVERDE 0x100111a0`, `GOLD 0x0051cf10`, `GOLDDE 0x0051cee0`, `GOLDTL 0x00521eb0`, `GOLDDETL 0x0050b180`) calls `ls_memread` (`SERVER 0x10012440` + anchors) in `loadsave/loadsave.c`; server preview uses `"ls:tmp"`, clients convert to `ls_SavePreviewPixels`. Labels witness code, not unverified gameplay.

## Research links

Full review & pinned commits: [community-research.md](community-research.md) ([related maci0 repos](community-research.md#related-maci0-repositories)): [database](https://github.com/europa1400-community/europa1400-database), [wiki](https://europa1400-wiki.eulenet.io/s/wiki), [.NET tools](https://github.com/europa1400-community/Europa1400.Tools), [Python tools](https://github.com/europa1400-community/europa1400-tools), [ImHex](https://github.com/europa1400-community/europa1400-imhex), [networkfix](https://github.com/maci0/europa1400-networkfix), [Lua](https://github.com/maci0/europa1400-lua), [OpenMiles](https://github.com/maci0/openmiles).
