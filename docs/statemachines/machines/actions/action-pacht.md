# Pacht (lease auction) announcement action

Generated from [`data/actions/action-pacht.json`](../../data/actions/action-pacht.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 103 (0x67). One day after creation it announces a building for Pacht (lease) to all player houses (text 0x11be with the minimum in f_b0), then at 13:30 of the next day collects up to eight candidate houses that can afford it and stages one packet (kind 0xa, code 0x22) that starts the bidding, and ends. Kind 0x67 is HE_PACHT (lease) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-pacht)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 9 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pacht (lease auction) announcement action](../../svg/actions/action-pacht.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Announce" as s1
    state "1 Collect bidders" as s2
    state "-1 Ended" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: start [!suspended]
    s1 --> s1: tick [suspended]
    s2 --> s2: tick [suspended]
    s1 --> s3: tick [!building_found]
    s1 --> s2: tick [building_found]
    s2 --> s3: tick
    s3 --> s4: tick
    s1 --> s3: cancel
    s2 --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The city has decided to put a building up for lease; the action has not been scheduled yet. |  |
| 0 Announce | `0` | normal | Due one day after creation at hour 9. |  |
| 1 Collect bidders | `1` | normal | Due the next day at 13:30 (f_52 + 1, f_56 = 0xd, f_58 = 0x1e). |  |
| -1 Ended | `-1` | normal | Only -1 is tested (0x00554ba3). State -2 matches no branch and the function returns. |  |
| Freed |  | final | The bidding was started or the lease was dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `!suspended` | 0 Announce | Due time = now + 0x18 hours, hour 9, minute 0, cm_SendSetHE(0). |  | `gm_AddTime` `cm_SendSetHE` | `he_StartAction0x67.c:19` |
| 1 | 0 Announce | tick | `suspended` | 0 Announce | The action is on hold (hold flag set), so nothing happens this tick. What sets the flag was not traced. |  |  | `0x00554bbb` |
| 2 | 1 Collect bidders | tick | `suspended` | 1 Collect bidders | The action is on hold (hold flag set), so nothing happens this tick. What sets the flag was not traced. |  |  | `0x00554bbb` |
| 3 | 0 Announce | tick | `!building_found` | -1 Ended | The building to be leased no longer exists, so there is no auction. cm_SendSetHE(-1). |  | `gm_StartFilteredEntitySearch` `cm_SendSetHE` | `0x00554e28` |
| 4 | 0 Announce | tick | `building_found` | 1 Collect bidders | All player houses learn that the building is up for lease and can bid the next day. cm_SendSetHE(1); the returned command id goes to +0x84. | `announced = 1` | `gm_StartFilteredEntitySearch` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `0x00554ea0` |
| 5 | 1 Collect bidders | tick |  | -1 Ended | Packet only when at least one bidder was found (0x00554d0e). Due time = now + 0x18 hours, cm_SendSetHE(-1). | `auction_staged = bidders > 0` | `gm_AccumulateTyped2` `gm_AddTime` `cm_EnqueueStagedPacket` `cm_SendSetHE` | `0x00554df5` |
| 6 | -1 Ended | tick |  | Freed | The ended action is cleaned up and its record is released. |  | `he_FreeAction` | `0x00554ba9` |
| 7 | 0 Announce | cancel |  | -1 Ended | The lease is called off before it is announced. Code outside this function writes -1; the writer was not traced. |  |  | `0x00554ba3` |
| 8 | 1 Collect bidders | cancel |  | -1 Ended | The lease is called off after the announcement but before the bidding. Code outside this function writes -1; the writer was not traced. |  |  | `0x00554ba3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartPacht(action) | The start handler registered for this action kind runs once when the record is created. |
| `tick` | he_RunPacht(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Mask 4 (bit 2) of the flags byte at +0x78 is set. The function returns without doing anything. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, f_ac) found the building. |
| `bidders` | input | int | 2 | 0..8 | Houses collected in state 1: player houses (kind 6 or 7, level > 0, not busy) whose gm_AccumulateTyped2 value reaches f_b0, then the richest AI houses (kind 3, 4 or 5), 8 at most. |
| `announced` | output | bool | 0 |  | Message 0x11be (icon 0x601) was posted to every player house with level > 0. |
| `auction_staged` | output | bool | 0 |  | cm_EnqueueStagedPacket sent the bidder list, f_b0, f_ac and a due time 30 minutes ahead. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunPacht` | native disassembly | NEAR_MATCHING | GOLDTL `0x00554b90` | [`he_RunPacht.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunPacht.c) |
| `he_StartPacht` | C source | RELOC | GOLDTL `0x00554b20` | [`he_StartAction0x67.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x67.c) |

## Notes

- cm_SendSetHE(n, action) queues client packet 0x1d with the new state, the three timestamps and the payload at +0xac. This machine shows the state as changed at once; in the game it changes when that queued command is applied (the applying code is outside these files).
- he_RunPacht is SIZE_MISMATCH in all three editions (826 bytes each); states, guards and state writes were read from GOLDTL 0x00554b90. The C body agrees with the native control flow.
- The function does not test pending_command_id, although it stores the command id of cm_SendSetHE there.
- The function writes -1 itself; the cancel event stands for an outside writer of -1. -2 is not handled.
- The staged packet's receiver (the lease bidding itself) is outside this file.
