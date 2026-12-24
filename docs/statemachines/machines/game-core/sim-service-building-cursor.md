# Fallback public building cursor

Generated from [`data/game-core/sim-service-building-cursor.json`](../../data/game-core/sim-service-building-cursor.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Gebaeude (building) record lifecycle](gm-gebaeude-lifecycle.md)

Picks a building for a character to visit. A character with a home building gets that building. Otherwise a global cursor walks the 0x100 building records round robin and returns the next building of prototype category 3, 0x16 or 0xf.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/sim-service-building-cursor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `gm_HeadIconAllocCursor` |

Reviewed: a second reader compared every transition with the code.

![Fallback public building cursor](../../svg/game-core/sim-service-building-cursor.svg)

```mermaid
stateDiagram-v2
    state "Between calls" as s0
    state "Scanning records" as s1
    [*] --> s0
    s0 --> s0: request [has_home]
    s0 --> s1: request
    s1 --> s0: probe [hit]
    s1 --> s0: probe [tries ≤ 1]
    s1 --> s1: probe
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between calls |  | initial | No scan is running. The cursor remembers where the last scan stopped so visitors spread over the town's public buildings. |  |
| Scanning records |  | normal | The game looks through the buildings for the next public one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between calls | request | `has_home` | Between calls | The character has a home and is sent there. Returns the home building. *sub is the id of the building's main object from sim_StartEntityQueryByType, or -1. | `ret = 1` | `sim_StartEntityQueryByType` | `gm_FindFallbackPublicBuilding:9` |
| 1 | Between calls | request |  | Scanning records | A homeless character is sent to a public building, so the scan starts after the last one handed out. | `idx = cursor & 0xff`<br>`tries = 0xff` |  | `gm_FindFallbackPublicBuilding:20` |
| 2 | Scanning records | probe | `hit` | Between calls | A public building is found and the character is sent there. *sub = -1, *id = building id. | `cursor = idx + 1`<br>`ret = 1` |  | `gm_FindFallbackPublicBuilding:26` |
| 3 | Scanning records | probe | `tries <= 1` | Between calls | 255 probes without a hit. The stored cursor is unchanged. | `ret = 0` |  | `gm_FindFallbackPublicBuilding:33` |
| 4 | Scanning records | probe |  | Scanning records | This record is empty or not a public building, try the next one. | `idx = (idx + 1) % 256`<br>`tries--` |  | `gm_FindFallbackPublicBuilding:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | gm_FindFallbackPublicBuilding(entity, &id, &sub) | A character needs a place to go. Callers are he_HandleEntlassen (after a dismissal), he_RunWorkerQuitAction, he_UpdateGebAbreissen (building torn down) and he_GetEntityHomeTarget. |
| `probe` | test one record | The scan looks at one building record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_home` | input | bool | 0 |  | Character field +0x170 is set. |
| `hit` | input | bool | 0 |  | The record at the cursor is used and has category 3, 0x16 or 0xf. |
| `cursor` | internal | int | 0 | 0..256 | Stored cursor (gm_HeadIconAllocCursor on the clients). |
| `idx` | internal | int | 0 | 0..255 | Building record the scan is looking at. |
| `tries` | internal | int | 0 | 0..255 | Remaining probes. |
| `ret` | output | bool | 0 |  | 1 when a building is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_FindFallbackPublicBuilding` | C source | RELOC | GOLDTL `0x00500480` | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |
| `sim_NextServiceBuilding` | C source | UNKNOWN |  | [`sim.c`](../../../../src/Develop/DieGildeAddOn/game/sim.c) |

## Notes

- The stored cursor is idx + 1 without a wrap, so it can be 0x100. The next call then reads record 0x100, one past the table, before the index wraps. The model masks the start index instead.
- The symbol gm_HeadIconAllocCursor is a shared name for this cursor on the clients (GoldTL 0x00773d64, read at 0x005004d1). sim_NextServiceBuilding (sim_NextServiceBuilding:1) is a reconstruction-only twin that the source marks as discarded; it keeps the cursor in the last dword of g_gap_10035410. Neither server.dll nor the German server.dll contains the function: the opening sequence mov ebx, 0xff; mov eax, [esi+0x170] (GoldTL 0x00500487) occurs only in the client.
- sim_StartEntityQueryByType maps the building category to the main object: 1 to 0x12, 2 to 0x13, 0x1d to 0xfd, 0x16 to 0x120 (sim_StartEntityQueryByType:32).
