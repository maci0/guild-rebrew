# Client lobby update dispatch (command 0x5f)

Generated from [`data/lobby/lb-client-lobby-update-dispatch.json`](../../data/lobby/lb-client-lobby-update-dispatch.json). Do not edit.

[Atlas](../../README.md) / [lobby](README.md) / [All systems of the game](../app/game-systems.md) / [Multiplayer lobby overview](lobby-overview.md)

Client handler of command 0x5f. Every answer or broadcast of the server's lobby handlers arrives here. The request number at +0x10 selects how the local player list or chat log is updated, and the lobby screen is marked for redraw.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/lb-client-lobby-update-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 10 | 18 | `*(int*) (rec + 0x10)` |

Reviewed: a second reader compared every transition with the code.

![Client lobby update dispatch (command 0x5f)](../../svg/lobby/lb-client-lobby-update-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0 player id table" as s1
    state "1 ready changed" as s2
    state "2 player joined" as s3
    state "3 player left" as s4
    state "4 player record changed" as s5
    state "5 player record answer" as s6
    state "6 chat line" as s7
    state "Entry not found or list full" as s8
    state "Unknown update type" as s9
    [*] --> s0
    s0 --> s1: update [sub == 0]
    s1 --> s0: return
    s0 --> s2: update [sub == 1 && entry_ok]
    s2 --> s0: return
    s0 --> s3: update [sub == 2 && entry_ok]
    s3 --> s0: return
    s0 --> s4: update [sub == 3 && entry_ok]
    s4 --> s0: return
    s0 --> s5: update [sub == 4 && entry_ok]
    s5 --> s0: return
    s0 --> s6: update [sub == 5 && entry_ok]
    s6 --> s0: return
    s0 --> s7: update [sub == 6]
    s7 --> s0: return
    s0 --> s8: update [sub ≥ 1 && sub ≤ 5 && !entry_ok]
    s0 --> s9: update [sub ＞ 6]
    s8 --> s0: return
    s9 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The client is not applying a lobby update. The lobby screen shows the last state. |  |
| 0 player id table | `0` | normal | The answer to a player list query. The client replaces its table of lobby player ids with the server's. |  |
| 1 ready changed | `1` | normal | A player's ready box changed. The matching list entry gets the new mark. |  |
| 2 player joined | `2` | normal | A new player entered the lobby. Its entry is put into the first free row of the list. |  |
| 3 player left | `3` | normal | A player left. Its row is cleared. If the leaver was the host, g_9baa08 is set; lb-leave-lobby records that no GOLDTL code reads that flag, so a host leaving has no further effect here. |  |
| 4 player record changed | `4` | normal | A player changed its entry (name, colour slot). The row is overwritten. |  |
| 5 player record answer | `5` | normal | The answer to an entry query. The row is overwritten with the server's copy. |  |
| 6 chat line | `6` | normal | A chat line arrived. It is appended to the lobby chat log the player sees. |  |
| Entry not found or list full | `2` | normal | The update names a player this client has no row for, or a new player does not fit into the list. Nothing changes and the request status stays 2 (failed). |  |
| Unknown update type |  | normal | A type this client does not know. It is ignored. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | update | `sub == 0` | 0 player id table | The answer to a player list query. The client replaces its table of lobby player ids with the server's. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:43` |
| 1 | 0 player id table | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 2 | Idle | update | `sub == 1 && entry_ok` | 1 ready changed | A player's ready box changed. The matching list entry gets the new mark. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:50` |
| 3 | 1 ready changed | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 4 | Idle | update | `sub == 2 && entry_ok` | 2 player joined | A new player entered the lobby. Its entry is put into the first free row of the list. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:58` |
| 5 | 2 player joined | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 6 | Idle | update | `sub == 3 && entry_ok` | 3 player left | A player left. Its row is cleared. If the leaver was the host, g_9baa08 is set; lb-leave-lobby records that no GOLDTL code reads that flag, so a host leaving has no further effect here. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:68` |
| 7 | 3 player left | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 8 | Idle | update | `sub == 4 && entry_ok` | 4 player record changed | A player changed its entry (name, colour slot). The row is overwritten. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:75` |
| 9 | 4 player record changed | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 10 | Idle | update | `sub == 5 && entry_ok` | 5 player record answer | The answer to an entry query. The row is overwritten with the server's copy. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:82` |
| 11 | 5 player record answer | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 12 | Idle | update | `sub == 6` | 6 chat line | A chat line arrived. It is appended to the lobby chat log the player sees. | `status = 1`<br>`dirty = 1` |  | `d3_ApplyLobbySceneUpdate.c:86` |
| 13 | 6 chat line | return |  | Idle | The update is applied and the lobby screen is marked for redraw. |  |  | `d3_ApplyLobbySceneUpdate.c:95` |
| 14 | Idle | update | `sub >= 1 && sub <= 5 && !entry_ok` | Entry not found or list full | The row lookup failed (returns -2), or for a join no free row exists (returns -1, d3_ApplyLobbySceneUpdate.c:56). | `status = 2` |  | `d3_ApplyLobbySceneUpdate.c:48` |
| 15 | Idle | update | `sub > 6` | Unknown update type | The handler returns 1 without touching the list. | `status = 2` |  | `d3_ApplyLobbySceneUpdate.c:89` |
| 16 | Entry not found or list full | return |  | Idle | The handler returns an error code. The screen is not redrawn. |  |  | `d3_ApplyLobbySceneUpdate.c:48` |
| 17 | Unknown update type | return |  | Idle | The handler returns 1. The screen is not redrawn. |  |  | `d3_ApplyLobbySceneUpdate.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | 0x5f packet executes on the client | cm_ExecCommand dispatches table slot 0x5f to lb_DispatchLobbyCommand, which forwards to d3_ApplyLobbySceneUpdate. |
| `return` | handler returns | Back to the command queue walker. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sub` | input | int | 1 | 0..255 | Request number at packet offset 0x10, the same numbering the server uses. |
| `entry_ok` | input | bool | 1 |  | The list row for the player id exists (types 1, 3, 4, 5) or a free row exists (type 2). |
| `status` | output | int | 2 |  | Status byte written to the request's result record: 1 applied, 2 failed. |
| `dirty` | output | bool | 0 |  | d3_LobbySceneDirty: the lobby screen must be redrawn. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ApplyLobbySceneUpdate` | C source | RELOC | GOLDTL `0x004ce430` | [`d3_ApplyLobbySceneUpdate.c`](../../../../src/Develop/Units/d3/d3_ApplyLobbySceneUpdate.c) |
| `lb_DispatchLobbyCommand` | C source | RELOC | GOLDTL `0x004cd980` | [`lb_DispatchLobbyCommand.c`](../../../../src/Develop/DieGildeAddOn/command/lb_DispatchLobbyCommand.c) |

## Notes

- lb_DispatchLobbyCommand only forwards its two arguments (lb_DispatchLobbyCommand.c:8).
- Types 4 and 5 run identical code (d3_ApplyLobbySceneUpdate.c:70-83).
- A refusal from the server arrives as packet type 2, not 0x5f, and is handled by the command table's reject slot, so this function never sees it.
- The function is listed for GOLD, GOLDTL and GOLDDETL with status RELOC. The file carries address comments for GOLDTL and GOLDDETL only.
