# Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)

Generated from [`data/actions/action-daily-routine-worker-flags.json`](../../data/actions/action-daily-routine-worker-flags.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Daily staff routine (HE_SIM_PERSONAL), action 0x3a](action-daily-routine.md)

Two bits in the flag word +0x1c8 of each character record that keep the daily routine from moving a worker twice. 0x1000 is set when the morning pass has sent the worker to work, 0x800 when the evening pass has sent it home. Both are cleared at the start of the next turn. gm_SimulatePoliticians sets and clears bit 0x1000 for office holders through the same word. Kind 0x3a is HE_SIM_PERSONAL (simulation of the staff) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-daily-routine-worker-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 4 | 11 | `*(unsigned int*) (entity + 0x1c8) & 0x1800` |

Reviewed: a second reader compared every transition with the code.

![Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)](../../svg/actions/action-daily-routine-worker-flags.svg)

```mermaid
stateDiagram-v2
    state "0 Not handled today" as s0
    state "0x1000 Sent to work" as s1
    state "0x800 Sent home" as s2
    state "0x1800 Both set" as s3
    [*] --> s0
    s0 --> s1: morning [away_from_work]
    s0 --> s2: evening [away_from_home]
    s1 --> s2: evening [away_from_home]
    s1 --> s0: politician-clear
    s2 --> s3: morning [away_from_work]
    s3 --> s2: politician-clear
    s1 --> s0: new-turn
    s2 --> s0: new-turn
    s3 --> s0: new-turn
    s0 --> s1: politician-set
    s2 --> s3: politician-set
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not handled today | `0` | initial | The worker has not been moved by the daily routine yet today. |  |
| 0x1000 Sent to work | `0x1000` | normal | The worker was already sent to the workplace this morning and is skipped by further morning passes. |  |
| 0x800 Sent home | `0x800` | normal | The worker was already sent home (or to the tavern) this evening and is skipped by further evening passes. |  |
| 0x1800 Both set | `0x1800` | normal | Reached only if a morning pass handles a worker that already carries 0x800. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not handled today | morning | `away_from_work` | 0x1000 Sent to work | Local write only (or ch, 0x10); the morning pass sends no cm_RequestChangeBits. |  |  | `0x00567785` |
| 1 | 0 Not handled today | evening | `away_from_home` | 0x800 Sent home | Local or 0x800, then cm_RequestChangeBits(id, 0x1c8, 4, 0x800, 0x1000). |  | `cm_RequestChangeBits` | `0x00567b78` |
| 2 | 0x1000 Sent to work | evening | `away_from_home` | 0x800 Sent home | The working day is over and the worker leaves the workplace for home or a tavern. Sets 0x800 and clears 0x1000 through the change-bits command, so later evening passes skip this worker. |  | `cm_RequestChangeBits` | `0x00567d32` |
| 3 | 0x1000 Sent to work | politician-clear |  | 0 Not handled today | An office holder's politician job releases the mark; the conditions are not modelled. |  |  | `0x00559bb7` |
| 4 | 0x800 Sent home | morning | `away_from_work` | 0x1800 Both set | A worker already marked as sent home is sent to work again, which leaves both marks set. |  |  | `0x005677ce` |
| 5 | 0x1800 Both set | politician-clear |  | 0x800 Sent home | The politician job removes only the work mark, the sent-home mark stays. |  |  | `0x00559bb7` |
| 6 | 0x1000 Sent to work | new-turn |  | 0 Not handled today | A new turn starts and the daily marks are wiped so the routine can run again. |  |  | `0x00540f65` |
| 7 | 0x800 Sent home | new-turn |  | 0 Not handled today | A new turn starts and the daily marks are wiped so the routine can run again. |  |  | `0x00540f65` |
| 8 | 0x1800 Both set | new-turn |  | 0 Not handled today | A new turn starts and the daily marks are wiped so the routine can run again. |  |  | `0x00540f65` |
| 9 | 0 Not handled today | politician-set |  | 0x1000 Sent to work | The politician job marks an office holder with the same bit the morning pass uses, so the daily routine leaves that character alone in the morning. |  | `cm_RequestChangeBits` | `0x00559bf6` |
| 10 | 0x800 Sent home | politician-set |  | 0x1800 Both set | The politician job marks a character that was already sent home, which leaves both marks set. |  | `cm_RequestChangeBits` | `0x00559bf6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `morning` | State 0 pass reaches this worker | The morning pass of the daily routine examines this worker. |
| `evening` | State 1 pass reaches this worker | The evening pass of the daily routine examines this worker. |
| `politician-clear` | gm_SimulatePoliticians clears 0x1000 | cm_RequestChangeBits(id, 0x1c8, 4, 0, 0x1000) at 0x00559bb7. |
| `politician-set` | gm_SimulatePoliticians sets 0x1000 | cm_RequestChangeBits(id, 0x1c8, 4, 0x1000, 0) at 0x00559bf6. |
| `new-turn` | gm_BeginPlayerTurn | +0x1c8 &= 0xffffe7ff for every slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `away_from_work` | input | bool | 1 |  | he_GetEntityReturnTarget succeeded and its target differs from the current place of the character. The morning pass sets 0x1000 only on workers it actually moves: an early direct placement (0x005677ce), a walk (0x00567785) or the opening sweep (0x005678f6). A worker skipped by the walk conditions stays unflagged. |
| `away_from_home` | input | bool | 1 |  | he_GetEntityHomeTarget succeeded and its target differs from the current place of the character. The evening passes set 0x800 even when no movement starts (no tavern found, or the 0x40 limit of the player-workplace pass). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDailyRoutine` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00567590` | [`he_RunDailyRoutine.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDailyRoutine.c) |
| `gm_BeginPlayerTurn` | native disassembly | NEAR_MATCHING | GOLDTL `0x00540020` | [`gm_BeginPlayerTurn.c`](../../../../src/Develop/DieGildeAddOn/game/gm_BeginPlayerTurn.c) |
| `gm_SimulatePoliticians` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00559aa0` | [`gm_SimulatePoliticians.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SimulatePoliticians.c) |

## Notes

- cm_RequestChangeBits(id, 0x1c8, 4, a, b) sets mask a and clears mask b. cm_RequestChangeBits.c:11-15 (RELOC) puts a at +0x1c and b at +0x20 of a cmdt_CHANGE_BITS (0x19) packet, and the client executor at dispatch table entry 0x19, GOLDTL 0x004c8cb0 (cm_ExModifyEntityFieldBits, RELOC), first ANDs the field with ~b and then ORs in a (0x004c8d12 to 0x004c8d22 for size 4). The server's cm_ExChangeBits (command.c:5132) does the same. Clearing comes first, so a bit in both masks ends set.
- The local copy of the flag word keeps 0x1000 after the evening pass until the change-bits command is applied.
- Other bits of +0x1c8 belong to other features and are not modelled.
- gm_BeginPlayerTurn (NEAR_MATCHING) and gm_SimulatePoliticians (SIZE_MISMATCH) were checked in the GoldTL disassembly only at the instructions cited. The conditions under which gm_SimulatePoliticians sets or clears the bit are not modelled; the second call (set) has no counterpart at gm_SimulatePoliticians.c:108, which shows only the clear.
