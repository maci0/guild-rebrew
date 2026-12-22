# Lobby scene table updates

Generated from [`data/engine3d/d3-lobby-scene-update.json`](../../data/engine3d/d3-lobby-scene-update.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md)

Despite the d3 prefix this is multiplayer lobby state: d3_ApplyLobbySceneUpdate applies one network record to the lobby tables (player id table, 0x5b byte scene entries, chat log) and marks them dirty for redraw. d3_InitSceneState clears the tables.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-lobby-scene-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 10 | `d3_LobbySceneDirty` |

Reviewed: a second reader compared every transition with the code.

![Lobby scene table updates](../../svg/engine3d/d3-lobby-scene-update.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Tables unchanged" as s0
    state "Tables changed" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: init
    s1 --> s1: init
    any_state --> s1: update [type == 0]
    any_state --> s1: update [type == 1 && found]
    any_state --> s1: update [type == 2 && has_free]
    any_state --> s1: update [type == 3 && found]
    any_state --> s1: update [(type == 4 || type == 5) && found]
    any_state --> s1: update [type == 6]
    s0 --> s0: update
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Tables unchanged | `0` | initial | Nothing was applied since the lobby screen last consumed the dirty flag. |  |
| Tables changed | `1` | normal | At least one record was applied; the lobby screen should rebuild its lists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Tables unchanged | init |  | Tables unchanged | A lobby session starts: the player id table and all scene entries are zeroed, d3_LobbySceneState becomes 1 and the local client id and session parameter are stored. | `removed_flag = 0` |  | `d3_InitSceneState.c:21` |
| 1 | Tables changed | init |  | Tables changed | Same reset. The init function does not clear the dirty flag. | `removed_flag = 0` |  | `d3_InitSceneState.c:21` |
| 2 | any state | update | `type == 0` | Tables changed | The host sent a new player id table (0x24 bytes), which replaces the local copy. | `ret = 0`<br>`ack = 1` |  | `d3_ApplyLobbySceneUpdate.c:44` |
| 3 | any state | update | `type == 1 && found` | Tables changed | The first two fields of an existing entry are overwritten (its id and the value at +0x18). | `ret = 0`<br>`ack = 1` |  | `d3_ApplyLobbySceneUpdate.c:51` |
| 4 | any state | update | `type == 2 && has_free` | Tables changed | A new entry (a player or game joining the list) is copied into the first free slot. | `ret = 0`<br>`ack = 1` |  | `d3_ApplyLobbySceneUpdate.c:59` |
| 5 | any state | update | `type == 3 && found` | Tables changed | An entry leaves the list and its slot is zeroed. When the record's second field is 1, g_9baa08 is set; its reader was not found. | `ret = 0`<br>`ack = 1`<br>`removed_flag = kick_flag ? 1 : removed_flag` |  | `d3_ApplyLobbySceneUpdate.c:69` |
| 6 | any state | update | `(type == 4 \|\| type == 5) && found` | Tables changed | An existing entry is replaced as a whole. Types 4 and 5 do the same thing here. | `ret = 0`<br>`ack = 1` |  | `d3_ApplyLobbySceneUpdate.c:76` |
| 7 | any state | update | `type == 6` | Tables changed | A chat line (two ints and 0x40 bytes of text) is appended to the lobby chat log. | `ret = 0`<br>`ack = 1` | `lb_AppendChatLog` | `d3_ApplyLobbySceneUpdate.c:87` |
| 8 | Tables unchanged | update |  | Tables unchanged | The record could not be applied: unknown type (1), no free slot (-1) or unknown entry id (-2). The result byte stays 2. | `ack = 2`<br>`ret = type > 6 \|\| type < 0 ? 1 : (type == 2 ? -1 : -2)` |  | `d3_ApplyLobbySceneUpdate.c:49` |
| 9 | Tables changed | update |  | Tables changed | Same failure results; an earlier change stays pending. | `ack = 2`<br>`ret = type > 6 \|\| type < 0 ? 1 : (type == 2 ? -1 : -2)` |  | `d3_ApplyLobbySceneUpdate.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d3_InitSceneState(clientId, sessionParam) | The player enters a multiplayer lobby and the local tables are reset. |
| `update` | d3_ApplyLobbySceneUpdate(rec, out) | A lobby update record arrived from the network. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 0 | 0 = replace player id table, 1 = set two fields of an entry, 2 = add entry, 3 = remove entry, 4 = replace entry, 5 = replace entry, 6 = chat line | Record type at +0x10. |
| `found` | input | bool | 1 |  | d3_LookupSceneEntry found the entry named by the id at +0x14. |
| `has_free` | input | bool | 1 |  | d3_FindFreeSceneEntry found an empty entry. |
| `kick_flag` | input | bool | 0 |  | Field +0x18 of a type 3 record is 1. |
| `ret` | output | int | 0 | 0 = applied, 1 = unknown type, -1 = no free entry, -2 = entry not found | Return value. |
| `ack` | output | int | 0 | 1 = applied, 2 = not applied | Byte written to the caller's result pointer. |
| `removed_flag` | output | bool | 0 |  | g_9baa08, set when an entry is removed with its second field equal to 1. Its reader is unknown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ApplyLobbySceneUpdate` | C source | RELOC | GOLDTL `0x004ce430` | [`d3_ApplyLobbySceneUpdate.c`](../../../../src/Develop/Units/d3/d3_ApplyLobbySceneUpdate.c) |
| `d3_InitSceneState` | C source | RELOC | GOLDTL `0x004ce100` | [`d3_InitSceneState.c`](../../../../src/Develop/Units/d3/d3_InitSceneState.c) |

## Notes

- The reader that clears d3_LobbySceneDirty is not covered by this machine; d3_LobbySceneDirty and g_9baa08 are written only in these two files among the C sources searched.
- The entry field meanings (21 ints, a short and a byte) are not named in the source.
- GOLDTL d3_ResetSceneState (0x004ce150, RELOC, d3_ResetSceneState.c:41) also clears the tables: it zeroes the player id table (0x9baa20, 36 bytes) and the 0x2b8 bytes of scene entries, sets d3_LobbySceneState (0x9baa00) and lb_LocalClientId to 0 and clears 0x9badd4. It leaves d3_LobbySceneDirty and g_9baa08 unchanged, so it does not change the state of this machine.
