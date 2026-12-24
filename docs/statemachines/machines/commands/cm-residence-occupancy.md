# Residence occupant counter (command 0x39)

Generated from [`data/commands/cm-residence-occupancy.json`](../../data/commands/cm-residence-occupancy.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x39 moves a character into a building as its Wohnsitz (residence). Buildings whose type class is 1 count their residents in byte +0x65 and refuse a move when the count has reached the type's limit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-residence-occupancy)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `*(unsigned char*) (building + 0x65)` |

Reviewed: a second reader compared every transition with the code.

![Residence occupant counter (command 0x39)](../../svg/commands/cm-residence-occupancy.svg)

```mermaid
stateDiagram-v2
    state "Below the limit" as s0
    state "At the limit" as s1
    [*] --> s0
    s0 --> s1: move-in [counted && occ + 1 ≥ cap]
    s0 --> s0: move-in [counted]
    s0 --> s0: move-in
    s1 --> s1: move-in [counted]
    s1 --> s0: move-out [occ ＞ 0]
    s0 --> s0: move-out [occ ＞ 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Below the limit |  | initial | The house can take another resident. |  |
| At the limit |  | normal | The house has as many residents as its type allows. Nobody else can move in. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Below the limit | move-in | `counted && occ + 1 >= cap` | At the limit | A character moves in and takes the last free place. | `occ++`<br>`ret = 0` |  | `cm_ExSetWohnsitz:43` |
| 1 | Below the limit | move-in | `counted` | Below the limit | A character moves in and places remain. | `occ++`<br>`ret = 0` |  | `cm_ExSetWohnsitz:43` |
| 2 | Below the limit | move-in |  | Below the limit | The building is not a counted residence type, so there is no limit to enforce. Buildings of another class are not counted. | `ret = 0` |  | `cm_ExSetWohnsitz:52` |
| 3 | At the limit | move-in | `counted` | At the limit | A character tries to move into a full house and is refused. Logs 'cm_ExSetWohnsitz(): Residence is full'. | `ret = 1` |  | `cm_ExSetWohnsitz:41` |
| 4 | At the limit | move-out | `occ > 0` | Below the limit | A resident moves to another home, which frees a place. | `occ--` |  | `cm_ExSetWohnsitz:49` |
| 5 | Below the limit | move-out | `occ > 0` | Below the limit | A resident moves to another home. | `occ--` |  | `cm_ExSetWohnsitz:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `move-in` | a character takes this residence | A character chooses this building as its home. |
| `move-out` | a resident takes another residence | A resident chooses a different home. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cap` | input | int | 2 | 0..255 | First limit from gm_GetBuildingSlotLimits for the building type. |
| `counted` | input | bool | 1 |  | Type class byte of the building type is 1. |
| `occ` | internal | int | 0 | 0..255 | Building byte +0x65. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSetWohnsitz` | C source | EXACT | SERVER `0x1000f480` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Before the count is touched the handler returns 1 without a change when the building id is unknown ('Could not find geb', cm_ExSetWohnsitz:10-17) or the resident id is unknown and not -1 ('Could not find player_id', cm_ExSetWohnsitz:21-28). These failures are not modelled as transitions.
- A character who moves into the residence he already has is counted in and then out again (cm_ExSetWohnsitz:43 and cm_ExSetWohnsitz:49), so the count does not change; when that house is full he is refused.
- The old residence loses one occupant only if it is also class 1 and its count is above 0 (cm_ExSetWohnsitz:46-49).
- The handler dereferences the resident record even when the id was -1 and no record was found (cm_ExSetWohnsitz:21 and cm_ExSetWohnsitz:46).
- Client handler: cm_ExAssignResidence in command.c (GOLDTL 0x004cb6f0), not a candidate of this slice.
