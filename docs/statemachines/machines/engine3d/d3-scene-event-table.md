# Scene and object script event table

Generated from [`data/engine3d/d3-scene-event-table.json`](../../data/engine3d/d3-scene-event-table.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

A scene (+0x3c8) or a 3D object (+0x1d4) can carry a table of 7 script event slots of 0x84 bytes: a handler function and a script name of up to 0x7f characters. The table is allocated when the first slot is set and freed when the last slot is cleared. Scene files store the slots by event name; the game fires slot 4 and 5 on building visits and cutscene cleanup and slot 6 every 500 ticks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-scene-event-table)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 7 | `scene +0x3c8 / object +0x1d4 (table pointer)` |

Reviewed: a second reader compared every transition with the code.

![Scene and object script event table](../../svg/engine3d/d3-scene-event-table.svg)

```mermaid
stateDiagram-v2
    state "No table (pointer 0)" as s0
    state "Table allocated" as s1
    [*] --> s0
    s0 --> s1: set [idx != 0 && id != 0]
    s1 --> s1: set [idx != 0 && id != 0 && !slot_set]
    s1 --> s1: set [idx != 0 && id != 0]
    s1 --> s1: set [idx != 0 && id == 0 && slot_set && used ＞ 1]
    s1 --> s0: set [idx != 0 && id == 0 && slot_set && used == 1]
    s0 --> s0: set [idx == 0 || id == 0]
    s1 --> s0: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No table (pointer 0) |  | initial | The scene or object has no script events. |  |
| Table allocated |  | normal | A 0x39c byte table holds at least one slot with a handler; firing code calls the handler of a slot with (owner, slot, name, 0). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No table (pointer 0) | set | `idx != 0 && id != 0` | Table allocated | The first set allocates the table and stores the handler and the name, truncated to 0x7f characters. | `used = used + 1` | `m_alloc` | `d3e_RegisterSceneEvent:12` |
| 1 | Table allocated | set | `idx != 0 && id != 0 && !slot_set` | Table allocated | An empty slot of the existing table gets a handler and name. | `used = used + 1` |  | `d3e_RegisterSceneEvent:16` |
| 2 | Table allocated | set | `idx != 0 && id != 0` | Table allocated | A set slot is overwritten with the new handler and name. |  |  | `d3e_RegisterSceneEvent:16` |
| 3 | Table allocated | set | `idx != 0 && id == 0 && slot_set && used > 1` | Table allocated | Clearing a slot while other slots stay set only zeroes the handler; the name is kept. | `used = used - 1` |  | `d3e_RegisterSceneEvent:22` |
| 4 | Table allocated | set | `idx != 0 && id == 0 && slot_set && used == 1` | No table (pointer 0) | Clearing the last set slot frees the table. | `used = 0` | `m_FreeTracked` | `d3e_RegisterSceneEvent:29` |
| 5 | No table (pointer 0) | set | `idx == 0 \|\| id == 0` | No table (pointer 0) | Slot 0 and clears without a table are ignored; the function returns 1 (0 only for a null owner). |  |  | `d3e_RegisterSceneEvent:9` |
| 6 | Table allocated | free |  | No table (pointer 0) | Scene teardown frees the table whatever slots are set. | `used = 0` | `m_FreeTracked` | `d3_ClearSceneState:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d3e_RegisterSceneEvent / d3_SetObjectEvent | A slot is set or cleared, by the scene file loaders or by script commands. |
| `free` | scene or object teardown | d3_ClearSceneState, d3_ResetScene and d3_Shutdown free the scene table; d3_DisposeObject frees the object table. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `idx` | input | int | 0 | 0..6 | Event slot index, resolved from the event name by d3_FindSceneEventId. Index 0 is ignored by the setters. |
| `id` | input | int | 0 |  | Handler for the slot, returned by d3e_EventHandlerResolver (evt_GetLoadAndRunGfxScriptFunc) for the script name; 0 clears the slot. |
| `slot_set` | input | bool | 0 |  | The addressed slot already holds a nonzero handler. |
| `used` | internal | int | 0 | 0..6 | Number of slots with a nonzero handler. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3e_RegisterSceneEvent` | C source | RELOC | GOLDTL `0x0043b660` | [`d3_event.c`](../../../../src/Develop/Units/d3/d3_event.c) |
| `d3_SetObjectEvent` | C source | RELOC | GOLDTL `0x0043b580` | [`d3_event.c`](../../../../src/Develop/Units/d3/d3_event.c) |
| `d3e_ReadSceneEvents` | C source | RELOC | GOLDTL `0x0043b850` | [`d3_event.c`](../../../../src/Develop/Units/d3/d3_event.c) |
| `d3_ReadObjectEvents` | C source | RELOC | GOLDTL `0x0043b7b0` | [`d3_event.c`](../../../../src/Develop/Units/d3/d3_event.c) |
| `d3_WriteEventTable` | C source | RELOC | GOLDDETL `0x004344f0` | [`d3_event.c`](../../../../src/Develop/Units/d3/d3_event.c) |
| `d3_ClearSceneState` | C source | RELOC | GOLDTL `0x00442e30` | [`d3_ClearSceneState.c`](../../../../src/Develop/Units/d3/d3_ClearSceneState.c) |

## Notes

- d3_SetObjectEvent (+0x1d4) and d3e_RegisterSceneEvent (+0x3c8) have identical logic; the src lines refer to the scene version.
- The loaders d3e_ReadSceneEvents and d3_ReadObjectEvents read a count and then name/value string pairs; d3_WriteEventTable writes the count of set slots followed by d3_FindEventName(i) and the stored name for each.
- Slot 4 (+0x210) is fired on entering a building view in gm_RunGebaeudeVisit:85, slot 5 (+0x294) when the visit ends (gm_RunGebaeudeVisit:268) and in cut_CleanupCutscene:21, slot 6 (+0x318) every 500 ticks in d3_UpdateBuildingSceneScripts:39.
- d3e_EventHandlerResolver is set to evt_GetLoadAndRunGfxScriptFunc in main_OpenEngine.
- The object table is freed in d3_DisposeObject, see d3-object-dispose.
