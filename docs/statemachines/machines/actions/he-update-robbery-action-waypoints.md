# Streife waypoint cursor

Generated from [`data/actions/he-update-robbery-action-waypoints.json`](../../data/actions/he-update-robbery-action-waypoints.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Streife (patrol) action, kind 0x43 (HE_STREIFE)](he-update-robbery-action.md)

Cursor +0xd8 into the four waypoint ids at +0xb4 of a Streife action. State 3 of the patrol reads the cursor, sends the members to that waypoint and advances it; when the cursor passes the last valid waypoint it is reset and the lap counter at +0xdc goes up. Kind 0x43 is HE_STREIFE (patrol) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-robbery-action-waypoints)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `((HE_ACTION_RECORD*) rec)->f_d8` |

Reviewed: a second reader compared every transition with the code.

![Streife waypoint cursor](../../svg/actions/he-update-robbery-action-waypoints.svg)

```mermaid
stateDiagram-v2
    state "Waypoints left" as s0
    state "Lap done" as s1
    [*] --> s0
    s0 --> s0: visit [wp ＜ waypoints]
    s0 --> s1: visit
    s1 --> s0: visit [wp ＜ waypoints]
    s1 --> s1: visit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waypoints left |  | initial | wp <= 3 and +0xb4[wp] is not -1. |  |
| Lap done |  | normal | Cursor reset to 0; the patrol goes back to state 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waypoints left | visit | `wp < waypoints` | Waypoints left | The patrol heads for the next building on its round. | `wp++` |  | `he_UpdateRobberyAction:192` |
| 1 | Waypoints left | visit |  | Lap done | All buildings of the round were visited. The patrol starts a new lap from its main target. | `wp = 0`<br>`laps++` |  | `he_UpdateRobberyAction:233` |
| 2 | Lap done | visit | `wp < waypoints` | Waypoints left | A new lap is under way and the patrol heads for the first building of the round again. | `wp++` |  | `he_UpdateRobberyAction:192` |
| 3 | Lap done | visit |  | Lap done | The round has no usable buildings, so each visit only counts another lap. | `wp = 0`<br>`laps++` |  | `he_UpdateRobberyAction:233` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | state 3 call | One call of he_UpdateRobberyAction in state 3 before the time limit. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `waypoints` | input | int | 4 | 0..4 | Number of valid waypoint ids at +0xb4 (a -1 entry ends the list). |
| `wp` | internal | int | 0 | 0..4 | Cursor at +0xd8. |
| `laps` | output | int | 0 |  | Byte at +0xdc. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateRobberyAction` | C source | RELOC | GOLDTL `0x0054da10` | [`he_UpdateRobberyAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateRobberyAction.c) |

## Notes

- The cursor also advances when the waypoint building no longer exists (he_UpdateRobberyAction:192 runs before the null test at he_UpdateRobberyAction:193).
