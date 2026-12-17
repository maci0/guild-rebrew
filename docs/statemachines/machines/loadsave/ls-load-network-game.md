# ls_LoadNetworkGame: client continues a saved network game

Generated from [`data/loadsave/ls-load-network-game.json`](../../data/loadsave/ls-load-network-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

How a client resumes a saved network game. The host uploads the server part of the save (.SRV) so that the server has the world. Every client then loads its own local copy (.SAV) instead of downloading, waits for the go command and syncs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-load-network-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 10 | `position in ls_LoadNetworkGame; nt_NetSyncFlags` |

Reviewed: a second reader compared every transition with the code.

![ls_LoadNetworkGame: client continues a saved network game](../../svg/loadsave/ls-load-network-game.svg)

```mermaid
stateDiagram-v2
    state "Wait for role" as s0
    state "Upload server save" as s1
    state "Wait for go" as s2
    state "Load local save" as s3
    state "Sync and local data" as s4
    state "Game continued" as s5
    state "Upload failed" as s6
    [*] --> s0
    s0 --> s0: step [sync_flags == 0]
    s0 --> s1: step [sync_flags & 1]
    s0 --> s2: step
    s1 --> s6: step [!send_ok]
    s1 --> s2: step
    s2 --> s2: step [(sync_flags & 4) == 0]
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s4: step [!synced]
    s4 --> s5: step
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Wait for role |  | initial | nt_NetSyncFlags is cleared, then the loading screen shows text 7352 "Waiting for the other players to connect..." while the client waits for the server's start command. |  |
| Upload server save |  | normal | Host only. Status text 7348 "Sending town data...". The file Gamedata/network/<name>.SRV is sent to the server. |  |
| Wait for go |  | normal | The client waits for mask 4. The server skips the relay and the player allocation for a saved network game, so the go command follows the upload directly. |  |
| Load local save |  | normal | The client loads Gamedata/network/<name>.SAV from its own disk with ls_LoadSavegame. The result is not checked. |  |
| Sync and local data |  | normal | All clients meet at a sync point. Then status text 7351 "Initialising local data..." is shown and the local data is built. |  |
| Game continued |  | final | The overlay is shown again and play resumes. |  |
| Upload failed |  | final | The .SRV file could not be sent and the game does not start. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Wait for role | step | `sync_flags == 0` | Wait for role | The server has not sent the start command yet. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_LoadNetworkGame.c:37` |
| 1 | Wait for role | step | `sync_flags & 1` | Upload server save | This client is the host and provides the server's part of the save. |  | `d2_ShowNetworkLoadStatus` | `ls_LoadNetworkGame.c:41` |
| 2 | Wait for role | step |  | Wait for go | A joining client has nothing to upload. |  |  | `ls_LoadNetworkGame.c:52` |
| 3 | Upload server save | step | `!send_ok` | Upload failed | The .SRV file is missing or unreadable. | `ret = 1` | `ls_SendGame` | `ls_LoadNetworkGame.c:44` |
| 4 | Upload server save | step |  | Wait for go | The upload is done and the host tells everyone the player count (system message 6). |  | `ls_SendGame` `cm_RequestSysMessage` | `ls_LoadNetworkGame.c:47` |
| 5 | Wait for go | step | `(sync_flags & 4) == 0` | Wait for go | The server has not released the start yet. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_LoadNetworkGame.c:52` |
| 6 | Wait for go | step |  | Load local save | The server holds the world and lets the clients load. |  |  | `ls_LoadNetworkGame.c:56` |
| 7 | Load local save | step |  | Sync and local data | The local save is read into the client. |  | `ls_LoadSavegame` | `ls_LoadNetworkGame.c:56` |
| 8 | Sync and local data | step | `!synced` | Sync and local data | Not every client finished loading. |  | `sv_WaitForNetworkSync` | `ls_LoadNetworkGame.c:57` |
| 9 | Sync and local data | step |  | Game continued | All clients loaded the same save and build their local data. | `ret = 0` | `d2_ShowNetworkLoadStatus` `init_LocalData` | `ls_LoadNetworkGame.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Loop pass or next call | One pass of the current wait loop or the next statement group. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sync_flags` | input | int | 0 | 0..31 | nt_NetSyncFlags. Mask 1: host. Mask 4: go. |
| `send_ok` | input | bool | 1 |  | ls_SendGame returned non zero. |
| `synced` | input | bool | 1 |  | The sync system message was answered. |
| `ret` | output | int | 0 | 0 = continued, 1 = upload failed | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadNetworkGame` | C source | RELOC | GOLDTL `0x00514a20` | [`ls_LoadNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkGame.c) |

## Notes

- The .SRV and .SAV files are written as a pair by ls_SaveNetworkGame with flags 6 and 5 (ls-save-network-game). Flag 4 in the uploaded header is what makes the server skip the relay (server.c:490).
- GOLD 0x00511300 and GOLDDETL 0x004ff4c0 build the same body, status RELOC.
