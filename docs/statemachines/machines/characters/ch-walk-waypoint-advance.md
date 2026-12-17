# Waypoint advance (ch_UpdateWalkOnPath)

Generated from [`data/characters/ch-walk-waypoint-advance.json`](../../data/characters/ch-walk-waypoint-advance.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md) / [Walk on path action (kind 45)](ch-walk-on-path.md)

Advances the waypoint index (+0xf8) of a walk entry when the animation reached the current waypoint, replans around other walkers first, and decides how the walk ends when the index reaches the waypoint count (+0xf0).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-walk-waypoint-advance)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Waypoint advance (ch_UpdateWalkOnPath)](../../svg/characters/ch-walk-waypoint-advance.svg)

```mermaid
stateDiagram-v2
    state "Waypoints left" as s0
    state "Buffer freed, aiming at exact end" as s1
    state "Path finished, entry removed" as s2
    state "Replan failed, entry removed" as s3
    [*] --> s0
    s0 --> s0: step [cooldown == 0 && walkers_near && replan == -1]
    s0 --> s3: step [cooldown == 0 && walkers_near && replan == -2]
    s0 --> s0: step [cooldown == 0 && walkers_near && replan ＞ 0]
    s0 --> s0: step [index != 0 && !anim_arrived]
    s0 --> s0: step [follow && index % 4 == 0 && target_moved && reb…]
    s0 --> s1: step [index + 1 ≥ count && exact_end && !near_end]
    s0 --> s2: step [index + 1 ≥ count]
    s0 --> s0: step
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waypoints left | `+0xf8 < +0xf0` | initial | The walk still has waypoints ahead. |  |
| Buffer freed, aiming at exact end |  | final | The waypoint list is used up and freed. The character aims at the exact end position; ch_WalkOnPath no longer calls this step because the buffer is gone. |  |
| Path finished, entry removed |  | final | The walk is complete and its action was removed. |  |
| Replan failed, entry removed |  | final | No way around a blocking character was found, so the walk was given up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waypoints left | step | `cooldown == 0 && walkers_near && replan == -1` | Waypoints left | Animation speed is set to 0.01 and +0x154 to ch_UpdateTime. | `ret = 0`<br>`blocked = 1` | `ch_FindNearbyWalkers` `ch_ReplanBlockedPath` | `ch_UpdateWalkOnPath.c:111` |
| 1 | Waypoints left | step | `cooldown == 0 && walkers_near && replan == -2` | Replan failed, entry removed | Other walkers block the way and the detour search found that the character already stands on the detour goal, so the walk ends here. | `ret = 0` | `ch_FinishAni` `m_FreeTracked` `ch_RemoveQueueEntry` | `ch_UpdateWalkOnPath.c:118` |
| 2 | Waypoints left | step | `cooldown == 0 && walkers_near && replan > 0` | Waypoints left | The replan stored a new buffer with index 0 and cooldown 4. The same call then advances to waypoint 1 and counts the cooldown down once. | `count = replan`<br>`index = 1`<br>`cooldown = 3`<br>`ret = 1`<br>`blocked = 0` | `ch_ReplanBlockedPath` | `ch_UpdateWalkOnPath.c:69` |
| 3 | Waypoints left | step | `index != 0 && !anim_arrived` | Waypoints left | Still moving to the current waypoint. | `ret = 1`<br>`blocked = 0` |  | `ch_UpdateWalkOnPath.c:131` |
| 4 | Waypoints left | step | `follow && index % 4 == 0 && target_moved && rebuild_ok && new_count > 1` | Waypoints left | The followed character moved, so the path to it is rebuilt: a new waypoint buffer, count from ch_DownsamplePath, index 0 then advanced to 1, and its position stored at +0x134..+0x13c. | `count = new_count`<br>`index = 1`<br>`cooldown = max(cooldown - 1, 0)`<br>`ret = 1`<br>`blocked = 0` | `CompareVector3WithinTolerance` `ch_BuildWalkPathBuffer` `d3_GridPointToWorld` `d3_ComputeYawToTarget` | `ch_UpdateWalkOnPath.c:135` |
| 5 | Waypoints left | step | `index + 1 >= count && exact_end && !near_end` | Buffer freed, aiming at exact end | The last waypoint is reached but the character is more than 5 units from the exact end position, so it walks straight at it. Yaw target (+0x108) is set to -1.0 and the animation speed to 5.0. In the city after more than 4 retargets flag 0x10 is cleared first, but this call still retargets; ch_WalkOnPath then never finishes the walk on its own (see ch-walk-on-path). | `exact_end = (in_city && retargets > 4) ? 0 : exact_end`<br>`index++`<br>`retargets++`<br>`ret = 0` | `m_FreeTracked` | `ch_UpdateWalkOnPath.c:162` |
| 6 | Waypoints left | step | `index + 1 >= count` | Path finished, entry removed | With flag 0x10 and the character near the end position it is snapped there. | `index++`<br>`ret = 0` | `m_FreeTracked` `d3_SetNodePosition` `ch_PlaceOnGround` `ch_FinishAni` `ch_RemoveQueueEntry` | `ch_UpdateWalkOnPath.c:199` |
| 7 | Waypoints left | step |  | Waypoints left | Loads the next waypoint into +0x124, the yaw into +0x108 and the segment length into +0x10c. | `index++`<br>`cooldown = max(cooldown - 1, 0)`<br>`ret = 1`<br>`blocked = 0` | `d3_GridPointToWorld` `d3_ComputeYawToTarget` | `ch_UpdateWalkOnPath.c:146` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | ch_UpdateWalkOnPath() | A walk frame checks whether the character reached its current waypoint. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `index` | internal | int | 0 | 0.. | Waypoint index (+0xf8). |
| `count` | input | int | 4 | 1.. | Waypoint count (+0xf0). |
| `cooldown` | internal | int | 0 | 0.. | Replan cooldown byte (+0x8e) of the character. ch_ReplanBlockedPath sets 4. |
| `walkers_near` | input | bool | 0 |  | Character has mask 1 of +4 set, its animation has not arrived, it is in the active scene or the city, and ch_FindNearbyWalkers found other walkers. |
| `replan` | input | int | 0 | 0 = nothing to do, 1 = new path (count), -2 = start cell equals goal, -1 = wait | Return value of ch_ReplanBlockedPath. |
| `anim_arrived` | input | bool | 1 |  | Bit 0x8 at +0x74 of the walk animation. |
| `exact_end` | input | bool | 0 |  | Flag 0x10 of +0x160: end on the exact world position (+0x144). |
| `near_end` | input | bool | 1 |  | Character is within 5 units of the exact end position. |
| `in_city` | input | bool | 0 |  | Character scene is d3_Universes (the city map). |
| `retargets` | internal | int | 0 |  | Retarget counter byte (+0x158). |
| `ret` | output | int | 1 |  | Return value: 1 lets ch_WalkOnPath continue with rotation and speed, 0 ends the call. |
| `blocked` | output | bool | 0 |  | The block time stamp (+0x154) was set. |
| `follow` | input | bool | 0 |  | Flag 0x8 of +0x160: the walk follows a named character (+0x110). |
| `target_moved` | input | bool | 0 |  | The followed character is more than 70 units from the position stored at +0x134. |
| `rebuild_ok` | input | bool | 1 |  | ch_BuildWalkPathBuffer found a path and returned 1. |
| `new_count` | input | int | 4 | 0.. | Waypoint count ch_BuildWalkPathBuffer writes to +0xf0 (ch_DownsamplePath result). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateWalkOnPath` | C source | RELOC | GOLDTL `0x00409c90` | [`ch_UpdateWalkOnPath.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateWalkOnPath.c) |
| `ch_DownsamplePath` | C source | RELOC | GOLDTL `0x00407760` | [`ch_walk_ground.c`](../../../../src/Develop/DieGildeAddOn/game/ch_walk_ground.c) |

## Sub-machines

- [Replan around blocking walkers](ch-replan-blocked-path.md): ch_ReplanBlockedPath checks the walkers near a walking character, records them in the blocker cache (+0x90), marks their cells in the shared path grid and searches a new path for the next 16 waypoints. The return value tells ch_UpdateWalkOnPath to continue, wait or give up. Read from the native body (SIZE_MISMATCH in every edition).

## Notes

- With flag 0x8 of +0x160 (follow a named character) the path is rebuilt every fourth waypoint when the followed character moved more than 70 units (ch_UpdateWalkOnPath.c:135). ch_BuildWalkPathBuffer is SIZE_MISMATCH; its native code (GOLDTL 0x004090d0..0x004092ce) was read: it returns 0 and changes nothing when either position does not project onto the supermap (0x00409113, 0x00409145) or FindPath returns -1 (0x0040921f); otherwise it replaces the buffer at +0xf4 (0x0040925e), writes the ch_DownsamplePath count to +0xf0 (0x0040927c), sets +0xf8 to 0 and +0xfc to -1 (0x00409288, 0x00409292) and stores the followed character's position at +0x134..+0x13c. This matches ch_BuildWalkPathBuffer.c:120..140. The caller then advances the index to 1. The model leaves out a rebuilt or replanned path of 1 waypoint, which ends the walk in the same step.
- When the cooldown byte reaches 0 the blocker cache (+0x90, 0x80 bytes) is cleared (ch_UpdateWalkOnPath.c:149).
- In the city (scene d3_Universes) more than 4 retargets clear flag 0x10 (ch_UpdateWalkOnPath.c:159).
- Target speed (+0x5c) per waypoint: 45 or 75 or 15 by walker class, and for the last waypoint 24 or 64 or g_662924; tripled when the scene has a floor object (+0xac).
- ch_DownsamplePath keeps every n-th grid point, n = 2 for cart pullers (flag 0x10 at +4), otherwise 12 / cell size rounded, and always appends the last point.
