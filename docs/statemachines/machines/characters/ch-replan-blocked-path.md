# Replan around blocking walkers

Generated from [`data/characters/ch-replan-blocked-path.json`](../../data/characters/ch-replan-blocked-path.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md) / [Walk on path action (kind 45)](ch-walk-on-path.md) / [Waypoint advance (ch_UpdateWalkOnPath)](ch-walk-waypoint-advance.md)

ch_ReplanBlockedPath checks the walkers near a walking character, records them in the blocker cache (+0x90), marks their cells in the shared path grid and searches a new path for the next 16 waypoints. The return value tells ch_UpdateWalkOnPath to continue, wait or give up. Read from the native body (SIZE_MISMATCH in every edition).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-replan-blocked-path)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Replan around blocking walkers](../../svg/characters/ch-replan-blocked-path.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scan blockers" as s1
    state "Record blockers" as s2
    state "Mark blocker cells in the path grid" as s3
    state "Find a free goal cell" as s4
    state "Search the detour" as s5
    state "Splice detour and old tail" as s6
    [*] --> s0
    s0 --> s0: call [!head_is_walk]
    s0 --> s0: call [blocker_count ≤ 0]
    s0 --> s1: call
    s1 --> s0: next [scan_flags == 0]
    s1 --> s2: next
    s2 --> s0: next [(scan_flags & 1) == 0]
    s2 --> s3: next
    s3 --> s0: next [!own_cell_found]
    s3 --> s4: next
    s4 --> s0: next [!goal_found]
    s4 --> s5: next
    s5 --> s0: next [!path_found]
    s5 --> s6: next
    s6 --> s0: next [start_is_goal]
    s6 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | No detour search is running. |  |
| Scan blockers |  | normal | For each blocker the occupied cells from ch_CollectCharacterOccupiedCells are compared with the character's cell, its next waypoint cell and its cart cell. |  |
| Record blockers |  | normal | Cache +0x90 (0x20 dwords) is cleared and filled with one (blocker, flags) pair per blocker passed in; every pair gets the same final scan flag value (0x00408958 to 0x00408966). |  |
| Mark blocker cells in the path grid |  | normal | The cells occupied by the blocking characters are marked as walls in the path grid. |  |
| Find a free goal cell |  | normal | The search looks for a free cell further along the old path to aim at. |  |
| Search the detour |  | normal | The path finder searches a way from the character to the goal cell. |  |
| Splice detour and old tail |  | normal | The detour is joined with the untouched rest of the old path. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | call | `!head_is_walk` | Not running | The character's head action is not a walk, so there is nothing to replan. | `ret = -1` |  | `0x00408578` |
| 1 | Not running | call | `blocker_count <= 0` | Not running | No other walker is near, so the old path stays. | `ret = 0` |  | `0x00408672` |
| 2 | Not running | call |  | Scan blockers | Walkers are near, so the search collects the map area and the character's own cell. |  | `d3sm_GetObjectSuperMap` `ch_CopyMapBounds` `ch_ConvertGridPointToCharacterGrid` `ch_WorldToGridCoordinates` | `0x00408584` |
| 3 | Scan blockers | next | `scan_flags == 0` | Not running | None of the nearby walkers actually stands on the path ahead, so the old path stays. | `ret = 0` | `ch_CollectCharacterOccupiedCells` | `0x0040892d` |
| 4 | Scan blockers | next |  | Record blockers | Flags 2 also set the speed ramp (+0x1a4) to distance * 0.01 * 0.5, capped at 1.0. |  | `ch_CollectCharacterOccupiedCells` | `0x0040869c` |
| 5 | Record blockers | next | `(scan_flags & 1) == 0` | Not running | Slow down only: the cache is written and the walk continues. | `ret = 0` |  | `0x00408968` |
| 6 | Record blockers | next |  | Mark blocker cells in the path grid | The speed ramp is raised to at least 0.5. Two waypoints of every walking blocker are marked with value 1 (0xd for its last waypoint). |  | `ch_MarkGridDiamond` | `0x00408a51` |
| 7 | Mark blocker cells in the path grid | next | `!own_cell_found` | Not running | The character's own cell could not be found on the map grid, so the old path stays. This exit (0x00408c55 to 0x0040900b) skips ch_RestoreGridRegion, so the blocker cells already marked in the shared path grid stay marked until the next restore of that grid, and other walkers' path searches treat them as blocked. | `ret = 0` | `d3sm_3D2SuperMap` | `0x00408c4b` |
| 8 | Mark blocker cells in the path grid | next |  | Find a free goal cell | Walking blockers are marked with 0 and the search radius, standing ones with 0xd and a radius of at most 9, attached models with twice the radius. |  | `d3sm_3D2SuperMap` `ch_MarkGridDiamond` | `0x00408af2` |
| 9 | Find a free goal cell | next | `!goal_found` | Not running | No free goal cell exists behind the blockers, so the replan fails and the grid is restored. | `ret = -1` | `ch_FindWalkableCell` `ch_RestoreGridRegion` | `0x00408d42` |
| 10 | Find a free goal cell | next |  | Search the detour | When the start cell has type 0xd a free start cell is searched too (0x00408df9). |  | `ch_FindWalkableCell` | `0x00408d31` |
| 11 | Search the detour | next | `!path_found` | Not running | The path finder found no way around the blockers, so the replan fails and the grid is restored. | `ret = -1` | `FindPath` `ch_RestoreGridRegion` | `0x00408e56` |
| 12 | Search the detour | next |  | Splice detour and old tail | A detour was found and replaces the old waypoint buffer. |  | `FindPath` `m_FreeTracked` `m_alloc` `ch_DownsamplePath` | `0x00408e47` |
| 13 | Splice detour and old tail | next | `start_is_goal` | Not running | The character already stands on the last waypoint of the new path, so there is no detour to walk. The new buffer is installed anyway and a cooldown delays the next attempt. | `ret = -2`<br>`cooldown = 4` | `d3_GridPointToWorld` `ch_RestoreGridRegion` | `0x00408fd1` |
| 14 | Splice detour and old tail | next |  | Not running | The entry gets the new buffer, index 0, count = detour plus kept tail, and the last waypoint as world target. | `ret = new_count`<br>`cooldown = 4` | `d3_GridPointToWorld` `ch_RestoreGridRegion` | `0x00408fd1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ch_ReplanBlockedPath() | A walking character asks for a detour around other walkers near its path. |
| `next` | next step | The detour search moves on to its next step within the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `head_is_walk` | input | bool | 1 |  | Kind byte (+0x9) of the character's head action is 0x2d. |
| `blocker_count` | input | int | 1 | 0.. | Number of nearby walkers passed in. |
| `scan_flags` | input | int | 1 | 0 = nobody in the way, 1 = a blocker occupies my next cell, 2 = slow down only, 5 = blocker stands on my cell or is not walking | Result of the blocker scan. |
| `own_cell_found` | input | bool | 1 |  | d3sm_3D2SuperMap mapped the character position. |
| `goal_found` | input | bool | 1 |  | ch_FindWalkableCell found a free cell near the waypoint 16 steps ahead. |
| `path_found` | input | bool | 1 |  | FindPath did not return -1. |
| `start_is_goal` | input | bool | 0 |  | The start cell (after the optional free start search) equals the last waypoint of the new spliced path, which is the goal cell when no old tail was kept and the end of the old path otherwise (0x00408fd8 to 0x00408fea). |
| `new_count` | input | int | 3 | 1.. | Waypoint count returned by ch_DownsamplePath. |
| `ret` | output | int | 0 | 0 = continue, -2 = give up, -1 = wait | Return value. A positive value is the number of detour waypoints from ch_DownsamplePath (new path installed). |
| `cooldown` | output | int | 0 |  | Replan cooldown byte (+0x8e). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_ReplanBlockedPath` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00408540` | [`ch_ReplanBlockedPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ReplanBlockedPath.c) |
| `ch_ReplanBlockedPath` | native disassembly | SIZE_MISMATCH | GOLD `0x004079b0` | [`ch_ReplanBlockedPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ReplanBlockedPath.c) |
| `ch_ReplanBlockedPath` | native disassembly | SIZE_MISMATCH | GOLDDETL `0x004076e0` | [`ch_ReplanBlockedPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ReplanBlockedPath.c) |

## Notes

- Native evidence: GOLDTL 0x00408540, 2776 bytes, read from the decompiler output. The C body matches it on all return paths.
- Search radius: 50 / cell size + 0.5, capped at 10. The goal search uses radius * 5 in the city or with a current floor, radius * 2 otherwise.
- The scan stops looking at further blockers once flags bit 1 is set (0x0040869c).
- A blocker whose own cache lists this character with flag 2 counts as blocking (flags 1), which stops two walkers from both slowing down for each other.
- GOLD uses a scene stride of 0x3e0 instead of 0x3dc and its own grid globals.
- Unverified remainder: the per cell flag tests of the scan loop (0x004086d7 to 0x00408905) were read from the decompiler only and are summarized in the scan_flags input, not modeled cell by cell.
