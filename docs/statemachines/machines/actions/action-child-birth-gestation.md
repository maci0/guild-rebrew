# Pregnancy counter (+0xac in state 1)

Generated from [`data/actions/action-child-birth-gestation.json`](../../data/actions/action-child-birth-gestation.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Child birth cycle (kind 0x5d)](action-child-birth.md)

Counts the dispatches of the pregnant state of action kind 0x5d in the float at +0xac. Each dispatch below 3.0 adds 1.0; the dispatch that finds 3.0 or more requests the child and resets the value. Kind 0x5d is HE_NACHWUCHS (offspring) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-child-birth-gestation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 4 | `*(float*) (action + 0xac)` |

Reviewed: a second reader compared every transition with the code.

![Pregnancy counter (+0xac in state 1)](../../svg/actions/action-child-birth-gestation.svg)

```mermaid
stateDiagram-v2
    state "0.0" as s0
    state "1.0" as s1
    state "2.0" as s2
    state "3.0" as s3
    state "Child requested, value reset to 0" as s4
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0.0 | `0` | initial | The pregnancy has just begun. |  |
| 1.0 | `1` | normal | One step of the pregnancy has passed. |  |
| 2.0 | `2` | normal | Two steps of the pregnancy have passed. |  |
| 3.0 | `3` | normal | The pregnancy is complete. The next dispatch delivers the child. |  |
| Child requested, value reset to 0 |  | final | The child was requested from the game and the couple goes back to trying for the next one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0.0 | step |  | 1.0 | Time passes and the pregnancy advances by one step. |  |  | `0x00551559` |
| 1 | 1.0 | step |  | 2.0 | Time passes and the pregnancy advances by one step. |  |  | `0x00551559` |
| 2 | 2.0 | step |  | 3.0 | Time passes and the pregnancy advances by one step. |  |  | `0x00551559` |
| 3 | 3.0 | step |  | Child requested, value reset to 0 | The value is not below 3.0 (comparison at 0x00551452 against the double at 0x00662930): the child is requested, a birth packet is staged when the owner has entity state 6, and the parent machine returns to state 0 with the next try 1 to 8 days later. |  | `cm_EnqueueStagedPacket` `cm_RequestAllocSpieler` `gm_RandomMod` | `0x005514e6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | state 1 dispatch | One dispatch of he_RunChildBirth with action_state 1 and a living couple. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunChildBirth` | native disassembly | NEAR_MATCHING | GOLDTL `0x005513d0` | [`he_RunChildBirth.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunChildBirth.c) |

## Notes

- The same float holds the conception value in state 0. It is reset to 0 on both state changes.
